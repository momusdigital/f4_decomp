// Functions of bspathfinding/MovementMessagePlayIdle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/Factory.h"
#include "shared/MovementMessage.h"
#include "types/MovementCorrection.h"
#include "BSFixedString.h"
#include "shared/IMovementPlayIdleResult.h"
#include "enums/BSCRC32.h"

// @f4 0x142537e30  bspathfinding/MovementMessagePlayIdle.cpp:31
namespace ns_MovementMessagePlayIdle_ctor {


struct MovementMessagePlayIdle
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	MovementCorrection Correction;
	BSFixedString DynamicAnimationFilename;
	volatile unsigned __int64 ua8;
};
extern void* MovementMessagePlayIdle_vftable[];
void MovementCorrection_ctor(void* apThis);
void BSFixedString_ctor(void* apThis);

MovementMessagePlayIdle* MovementMessagePlayIdle_ctor(MovementMessagePlayIdle* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = MovementMessagePlayIdle_vftable;
	MovementCorrection_ctor(&apThis->Correction);
	BSFixedString_ctor(&apThis->DynamicAnimationFilename);
	apThis->ua8 = 0;
	return apThis;
}
}   // namespace ns_MovementMessagePlayIdle_ctor

// @f4 0x142537e80  bspathfinding/MovementMessagePlayIdle.cpp:46
namespace ns_MovementMessagePlayIdle_ctor_uint {
// src: symbol map (??0BSFixedString@@QEAA@AEBV0@@Z)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();

    const char* data;
};

class IMovementPlayIdleResult
{
public:
    virtual void v0();
    virtual void OnPlayIdleResult();
    virtual void AddRef();
};

struct RefPtr_142537e80
{
    IMovementPlayIdleResult* ptr;

    RefPtr_142537e80(const RefPtr_142537e80& other) throw()
    {
        ptr = other.ptr;
        IMovementPlayIdleResult* p = other.ptr;
        if (p)
            p->AddRef();
    }
};

class MovementCorrection
{
public:
    MovementCorrection(void* arg) throw();

    char pad[0x90];
};

struct MessageHeader_142537e80
{
    MessageHeader_142537e80() throw() : unk08(0) {}

    uint32_t unk08;             // 0x08
    uint32_t pad0c;
};

// src: RTTI (class name)
class MovementMessagePlayIdle : public MessageHeader_142537e80
{
public:
    MovementMessagePlayIdle(uint32_t id, const BSFixedString& name, void* owner, const RefPtr_142537e80& target) throw();
    virtual ~MovementMessagePlayIdle();

    MovementCorrection member;    // 0x10
    BSFixedString name;             // 0xa0
    RefPtr_142537e80 target;        // 0xa8
    uint32_t id;                    // 0xb0
};

MovementMessagePlayIdle::MovementMessagePlayIdle(uint32_t aIdleFormIDC, const BSFixedString& arDynamicAnimationFilenameC, void* arCorrectionC, const RefPtr_142537e80& aspRequesterC) throw()
    : member(arCorrectionC), name(arDynamicAnimationFilenameC), target(aspRequesterC), id(aIdleFormIDC)
{
}
}   // namespace ns_MovementMessagePlayIdle_ctor_uint

// @f4 0x142537f00  bspathfinding/MovementMessagePlayIdle.cpp:52
namespace ns_MovementMessagePlayIdle_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MovementCorrection_dtor(void* self);
extern "C" void MovementMessage_dtor(void* self);
extern "C" void* MovementMessagePlayIdle_vftable;

struct MovementMessagePlayIdle {
    void* vtable;
    uint8_t unk08[0x98];
    uint8_t unk_a0[0x8];
    IMovementPlayIdleResult* spRequester;
};

extern "C" void MovementMessagePlayIdle_dtor(MovementMessagePlayIdle* self)
{
    void* rdi = self->spRequester;
    self->vtable = &MovementMessagePlayIdle_vftable;
    if (rdi != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rdi);
        if (reinterpret_cast<int(*)(void*)>(vtbl[3])(rdi) == 0) {
            delete reinterpret_cast<IMovementPlayIdleResult*>(rdi);
        }
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0xa0);
    MovementCorrection_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    MovementMessage_dtor(self);
}
}   // namespace ns_MovementMessagePlayIdle_dtor

// @f4 0x142537f70  bspathfinding/MovementMessagePlayIdle.cpp:59
extern int icrc_MovementMessagePlayIdle;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessagePlayIdle_GetType()
{
    if (icrc_MovementMessagePlayIdle == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessagePlayIdle, "MovementMessagePlayIdle", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_MovementMessagePlayIdle;
}

// @f4 0x142537fb0  bspathfinding/MovementMessagePlayIdle.cpp:67
extern int icrc_MovementMessagePlayIdle;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessagePlayIdle_GetClassType()
{
    if (icrc_MovementMessagePlayIdle == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessagePlayIdle, "MovementMessagePlayIdle", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_MovementMessagePlayIdle;
}

// @f4 0x142538050  bspathfinding/MovementMessagePlayIdle.cpp:89
namespace ns_MovementMessagePlayIdle_Read {
// src: reasoned (a serialisation stream)
class BSPathingStreamRead
{
public:
    virtual void ReadPointer(void* value); // slot 0
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void ReadUInt32(uint32_t* value); // slot 12
    virtual void DoReadPathingRequest();
    virtual void DoReadPathingSolution();
    virtual void ReadFloat(float* value);     // slot 15
};

void MovementCorrection_Read(void* message, BSPathingStreamRead* stream); // loads the base message

// src: RTTI
class MovementMessagePlayIdle
{
public:
    virtual void Unk00();
    virtual void GetMessageType();
    virtual void GetType();
    virtual void Write();
    virtual void Load(BSPathingStreamRead* stream); // slot 4

    uint64_t unk08;
    uint8_t  base[0x90];  // 0x10
    void*    idle;        // 0xA0
    float    unkA8;       // 0xA8
    uint32_t unkAC;
    uint32_t IdleFormID;       // 0xB0
};

// Virtual slot 4: reads the message from the stream.
void MovementMessagePlayIdle::Load(BSPathingStreamRead* arStream)
{
    IdleFormID = 0;
    arStream->ReadUInt32(&IdleFormID);
    MovementCorrection_Read(base, arStream);
    arStream->ReadFloat(&unkA8);
    arStream->ReadPointer(&idle);
}
}   // namespace ns_MovementMessagePlayIdle_Read

// @f4 0x1425380b0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementMessagePlayIdle {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessagePlayIdle;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementMessagePlayIdle, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessagePlayIdle, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementMessagePlayIdle

// @f4 0x142538100  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementMessagePlayIdle {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessagePlayIdle;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementMessagePlayIdle

// @f4 0x142538150  bspathfinding/bstpathingfactory.h:116
namespace ns_AutoRegisterPathing_ctor_MovementMessagePlayIdle {
extern const uint8_t AutoRegisterFactory_vftable_MovementMessagePlayIdle;
extern const uint8_t AutoRegisterPathing_vftable_MovementMessagePlayIdle;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_MovementMessage();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_MovementMessage(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor_MovementMessagePlayIdle(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_MovementMessagePlayIdle;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_MovementMessagePlayIdle;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_MovementMessagePlayIdle

// @f4 0x142538260
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessagePlayIdle {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementMessagePlayIdle(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterCreator_scalar_deleting_dtor_MovementMessagePlayIdle(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessagePlayIdle

// @f4 0x1425382b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessagePlayIdle {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementMessagePlayIdle(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_dtor_MovementMessagePlayIdle(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessagePlayIdle

// @f4 0x142538300
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessagePlayIdle {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterPathing_scalar_deleting_dtor_MovementMessagePlayIdle(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_dtor_MovementMessagePlayIdle(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessagePlayIdle

// @f4 0x142538350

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
//   BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessagePlayIdle_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1425383a0
namespace ns_MovementMessagePlayIdle_scalar_deleting_dtor {
struct MovementMessagePlayIdle;
struct IMovementPlayIdleResult;

struct MovementMessagePlayIdle
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x8f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    IMovementPlayIdleResult* spRequester; // +0xa8
};

struct IMovementPlayIdleResult
{
    virtual void* vf0(int);
    virtual void OnPlayIdleResult();
    virtual void SelectIdleResultIncRef();
    virtual int SelectIdleResultDecRef(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MovementMessagePlayIdle_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, MovementMessagePlayIdle*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* MovementCorrection_dtor(void*);
void* MovementMessage_dtor(MovementMessagePlayIdle*);

MovementMessagePlayIdle* MovementMessagePlayIdle_scalar_deleting_dtor(MovementMessagePlayIdle* apArg1, int apArg2)
{
    IMovementPlayIdleResult* value = apArg1->spRequester;
    apArg1->m0 = MovementMessagePlayIdle_vftable;
    if (value != 0)
    {
        int result = value->SelectIdleResultDecRef(apArg2);
        if (result == 0)
        {
            value->vf0(1);
        }
    }
    BSFixedString_dtor(&apArg1->ma0);
    MovementCorrection_dtor(&apArg1->m10);
    MovementMessage_dtor(apArg1);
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
}   // namespace ns_MovementMessagePlayIdle_scalar_deleting_dtor

// @f4 0x142538450  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementMessagePlayIdle_MovementMessage_Create {
struct Result1;

struct Member10_Result1
{
	char data[0x90];
};

struct Membera0_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Result1 k10;
	Membera0_Result1 ka0;
	unsigned __int64 ua8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* MovementMessagePlayIdle_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void MovementCorrection_ctor(void*);
void BSFixedString_ctor(void*);

Result1* BSTDerivedCreator_MovementMessagePlayIdle_MovementMessage_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0xb8, 0, false));
	if (r1)
	{
	r1->u8 = 0;
	r1->pVtable = MovementMessagePlayIdle_vftable;
	MovementCorrection_ctor(&r1->k10);
	BSFixedString_ctor(&r1->ka0);
	r1->ua8 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_MovementMessagePlayIdle_MovementMessage_Create

// @f4 0x1425384e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementMessagePlayIdle_MovementMessage_Destroy(void*, MovementMessage* product)
{
    delete product;
}
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142b3c6b0  bspathfinding/MovementMessagePlayIdle.cpp:25
namespace ns_init_autoRegisterMovementMessagePlayIdle {
// Registration record for one movement message type.
struct MessageRegistration
{
    uint64_t data;
};

extern uint32_t icrc_MovementMessagePlayIdle;
extern MessageRegistration autoRegisterMovementMessagePlayIdle;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* crc, const char* text, uint32_t length, uint32_t flags);
void AutoRegisterPathing_ctor_MovementMessagePlayIdle(MessageRegistration* registration, uint32_t typeId);
int atexit_atonexit(void (*function)());
void atexit_autoRegisterMovementMessagePlayIdle();

// Static initialiser: hashes the message name once, registers the message type and schedules its teardown.
void init_autoRegisterMovementMessagePlayIdle()
{
    if (!icrc_MovementMessagePlayIdle)
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessagePlayIdle, "MovementMessagePlayIdle", BSCRC32::FORCE_CASE_NONE, 0);
    AutoRegisterPathing_ctor_MovementMessagePlayIdle(&autoRegisterMovementMessagePlayIdle, icrc_MovementMessagePlayIdle);
    atexit_atonexit(atexit_autoRegisterMovementMessagePlayIdle);
}
}   // namespace ns_init_autoRegisterMovementMessagePlayIdle

// @f4 0x142c031e0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessagePlayIdle;

void atexit_autoRegisterMovementMessagePlayIdle()
{
    autoRegisterMovementMessagePlayIdle = &IBSTCreator_MovementMessage_vftable;
}

// @f4 0x142537ff0  bspathfinding/MovementMessagePlayIdle.cpp:78
extern "C" void MovementCorrection_Write(void* self, void* arg);

struct Cls_142537ff0 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x90];
    uint32_t unkA0;
    uint32_t unkA4;
    uint32_t unkA8;
    uint8_t unkAC[0x4];
    uint32_t unkB0;
};

extern "C" void MovementMessagePlayIdle_Write(Cls_142537ff0* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn58)(void*, uint32_t);
    reinterpret_cast<Fn58>(vtable[0x58 / 8])(obj, self->unkB0);
    MovementCorrection_Write(self->unk10, obj);
    vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn70)(void*, uint32_t*);
    reinterpret_cast<Fn70>(vtable[0x70 / 8])(obj, &self->unkA8);
    vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn0)(void*, uint32_t*);
    reinterpret_cast<Fn0>(vtable[0])(obj, &self->unkA0);
}
