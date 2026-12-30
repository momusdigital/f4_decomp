// Functions of bsanimation/BShkVisibilityController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "shared/BShkNonTransformController.h"
#include "BSFixedString.h"

// @f4 0x14171c1b0  bsanimation/BShkVisibilityController.cpp:76
// Does nothing (an empty override or callback).
void BShkVisibilityControllerForceRef()
{
}

// @f4 0x14171c1c0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BShkVisibilityController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BShkVisibilityController;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(BSFixedString& key, IBSTCreator<BShkNonTransformController>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BShkNonTransformController();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > > : public BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<BShkNonTransformController>* creator = this;
        BSTSingletonImplicit_QInstance_BShkNonTransformController()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BShkVisibilityController

// @f4 0x14171c210  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BShkVisibilityController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BShkNonTransformController;
class BShkVisibilityController;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(BSFixedString& key, IBSTCreator<BShkNonTransformController>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BShkNonTransformController();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BShkNonTransformController>* creator = this;
    BSTSingletonImplicit_QInstance_BShkNonTransformController()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BShkVisibilityController

// @f4 0x14171c2f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BShkVisibilityController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class BShkNonTransformController;

class BShkVisibilityController;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBShkVisibilityController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBShkVisibilityController@@VBShkNonTransformController@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBShkVisibilityController@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
struct AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BShkVisibilityController

// @f4 0x14171c340
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BShkVisibilityController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class BShkNonTransformController;

class BShkVisibilityController;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBShkVisibilityController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBShkVisibilityController@@VBShkNonTransformController@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BShkVisibilityController

// @f4 0x14171c390
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BShkVisibilityController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BShkNonTransformController;

class BShkVisibilityController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBShkVisibilityController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BShkVisibilityController

// @f4 0x14171c3e0
namespace ns_BShkVisibilityController_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct BShkVisibilityController
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* spTarget;
};
extern void* BShkNonTransformController_vftable[];

BShkVisibilityController* BShkVisibilityController_scalar_deleting_dtor(BShkVisibilityController* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BShkNonTransformController_vftable;
	if (NiRefObject* p10 = apThis->spTarget)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BShkVisibilityController_scalar_deleting_dtor

// @f4 0x14171c450  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BShkVisibilityController {
// src: RTTI. BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, virtual slot 1: creates a new
// visibility controller (MemoryManager-allocated, fields cleared).

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

// src: RTTI (BShkNonTransformController)
class NiRefObject;
class __declspec(novtable) BShkNonTransformController
{
public:
    BShkNonTransformController() : uiSource(0), spTarget_m_pObject(0) {}
    virtual ~BShkNonTransformController();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    uint32_t uiSource;   // 08
    NiRefObject* spTarget_m_pObject;      // 10
};

// src: RTTI (BShkVisibilityController)
class BShkVisibilityController : public BShkNonTransformController
{
public:
    virtual ~BShkVisibilityController();
};

class BShkNonTransformControllerCreator
{
public:
    virtual ~BShkNonTransformControllerCreator();
    virtual BShkNonTransformController* Create() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public BShkNonTransformControllerCreator
{
public:
    virtual Base* Create();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::Create()
{
    return new Derived;
}

template class BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>;
}   // namespace ns_BSTDerivedCreator_Create_BShkVisibilityController

// @f4 0x14171c4b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BShkNonTransformController_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BShkNonTransformController_DESTRUCTOR_DECLARED
#define BShkNonTransformController_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BShkVisibilityController(void*, BShkNonTransformController* product)
{
    delete product;
}
#pragma pop_macro("BShkNonTransformController_DESTRUCTOR_DECLARED")

// @f4 0x14171c4d0  bsanimation/BShkVisibilityController.cpp:42
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BShkVisibilityController_QAVObjectTarget(UnkObject* self) {
    return self->unk10;
}

// @f4 0x142ae1290  bsanimation/BShkVisibilityController.cpp:48
namespace ns_init_registerVisController {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern unsigned char AutoRegisterFactory_vftable_BShkVisibilityController[];
extern unsigned char AutoRegisterCreator_vftable_BShkVisibilityController[];
extern void* registerVisController;
Object* BSTSingletonImplicit_QInstance_BShkNonTransformController();
void* BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(void*, void*, void*);
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_dtor(void*);
void atexit_atonexit(uint32_t* key);
void atexit_registerVisController();

void init_registerVisController()
{
    {
        __int64 tmp;
        void* tmp2;
        void* result = BSFixedString_ctor_char(&tmp, "hkVis");
        registerVisController = AutoRegisterFactory_vftable_BShkVisibilityController;
        tmp2 = &registerVisController;
        Object* result2 = BSTSingletonImplicit_QInstance_BShkNonTransformController();
        BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(&result2->m8, result, &tmp2);
        registerVisController = AutoRegisterCreator_vftable_BShkVisibilityController;
        BSFixedString_dtor(&tmp);
    }
    atexit_atonexit(reinterpret_cast<uint32_t*>(&atexit_registerVisController));
}
}   // namespace ns_init_registerVisController

// @f4 0x142bfc9c0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BShkNonTransformController_vftable;
extern void* registerVisController;

void atexit_registerVisController()
{
    registerVisController = &IBSTCreator_BShkNonTransformController_vftable;
}
