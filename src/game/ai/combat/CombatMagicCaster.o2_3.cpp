// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimer.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include "shared/CopiedObject.h"
#include "shared/FunctorObject.h"
#include "shared/HeldObject.h"
#include "shared/MagicItemTraversalFunctor.h"
#include "shared/OwnedObject.h"
#include "shared/RefCountedObject.h"
#include "shared/RefOwner.h"
#include "shared/RefPtr.h"
#include "shared/WordPair.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatInventoryItemMagicT.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/IBSTCreator.h"
#include "BSTArray_inst.h"
#include "types/CombatBlackboard.h"
#include "types/CombatController.h"
#include "types/EffectItem.h"
#include "shared/Condition.h"
#include "shared/FixedString.h"
#include "shared/CombatRange.h"
#include "TESForm.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSEquipSlot.h"

// @f4 0x141071b40
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterRestore_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterRestore_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterRestore_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterRestore_CombatObjectBase

// @f4 0x141071b90
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterScript_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterScript_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterScript_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterScript_CombatObjectBase

// @f4 0x141071be0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterStagger_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterStagger_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterStagger_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterStagger_CombatObjectBase

// @f4 0x141071c30
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterSummon_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterSummon_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterSummon_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterSummon_CombatObjectBase

// @f4 0x141071c80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterTargetEffect_CombatObjectBase {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


// Creator interface for one product type.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Factory that registers the CombatMagicCasterTargetEffect creator.
class CombatMagicCasterTargetEffectFactory : public IBSTCreator<CombatObjectBase>
{
public:
    CombatMagicCasterTargetEffectFactory* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterTargetEffect_CombatObjectBase(uint32_t flags);
};

// Deleting destructor: destroys the factory and frees it when asked to.
CombatMagicCasterTargetEffectFactory* CombatMagicCasterTargetEffectFactory::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterTargetEffect_CombatObjectBase(uint32_t flags)
{
    this->CombatMagicCasterTargetEffectFactory::~CombatMagicCasterTargetEffectFactory();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterTargetEffect_CombatObjectBase

// @f4 0x141071cd0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterWard_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterWard_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterWard_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterWard_CombatObjectBase

// @f4 0x141071d20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterArmor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterArmor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x141071d70
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem {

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
//   BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterBoundItem_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x141071dc0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon {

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
//   BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterChameleon_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x141071e10
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak {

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
//   BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterCloak_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x141071e60
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm {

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
//   BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterDisarm_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x141071eb0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility {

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
//   BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterInvisibility_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x141071f00
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight {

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
//   BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterLight_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x141071f50
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive {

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
//   BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterOffensive_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x141071fa0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze {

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
//   BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterParalyze_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x141071ff0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterReanimate(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterReanimate(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x141072040
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore {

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
//   BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterRestore_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x141072090
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript {
// Deleting destructor of the derived creator that builds the script caster's
// magic inventory item.  The vtable slot is the class's virtual destructor.
// src: RTTI (?$BSTDerivedCreator@...@VCombatObjectBase@@, virtual function slot 0)


// src: RTTI (??_7?$IBSTCreator@VCombatObjectBase@@@@6B@)
template <class U>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
    virtual U* Create() = 0;
};

class CombatInventoryItemMagic;
class CombatMagicCasterScript;


// The generic creator pair for a combat object and the item type it builds.
template <class T, class TBase>
class BSTDerivedCreator : public IBSTCreator<TBase> {
public:
    void* BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterScript(uint32_t flags);
};

// The manager's lock state word sits beside the manager object itself.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* manager, uint32_t* lockState);
void MemoryManager_Deallocate(void* manager, void* object, uint32_t flags);

typedef CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript> ScriptItemMagic;

void* BSTDerivedCreator<ScriptItemMagic, CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterScript(uint32_t flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x1410720e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger {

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
//   BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterStagger_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x141072130
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon {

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
//   BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterSummon_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x141072180
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {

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
//   BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterTargetEffect_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x1410721d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x141072220
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x141072270
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x1410722c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x141072310
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x141072360
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x1410723b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x141072400
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x141072450
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x1410724a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x1410724f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x141072540
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x141072590
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x1410725e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x141072630
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x141072680
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x1410726d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x141072720
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x141072770
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x1410727c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x141072810
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x141072860
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x1410728b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x141072900
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x141072950
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x1410729a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x1410729f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x141072a40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x141072a90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x141072ae0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x141072b30
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x141072b80
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x141072bd0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x141072c20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x141072c70
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x141072cc0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x141072d10
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x141072d60
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x141072db0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x141072e00
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x141072e50
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x141072ea0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x141072ef0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x141072f40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x141072f90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x141072fe0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x141073030
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x141073080
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x1410730d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x141073120
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterArmor_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterArmor@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterArmor_CombatObjectBase

// @f4 0x141073170
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterBoundItem_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterBoundItem@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterBoundItem_CombatObjectBase

// @f4 0x1410731c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterChameleon_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterChameleon@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterChameleon_CombatObjectBase

// @f4 0x141073210
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterCloak_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterCloak@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterCloak_CombatObjectBase

// @f4 0x141073260
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterDisarm_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterDisarm@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterDisarm_CombatObjectBase

// @f4 0x1410732b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterInvisibility_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterInvisibility@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterInvisibility_CombatObjectBase

// @f4 0x141073300
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterLight_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterLight@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterLight_CombatObjectBase

// @f4 0x141073350
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterOffensive_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterOffensive@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterOffensive_CombatObjectBase

// @f4 0x1410733a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterParalyze_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterParalyze@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterParalyze_CombatObjectBase

// @f4 0x1410733f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterReanimate_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterReanimate@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterReanimate_CombatObjectBase

// @f4 0x141073440
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterRestore_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterRestore@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterRestore_CombatObjectBase

// @f4 0x141073490
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterScript_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterScript@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterScript_CombatObjectBase

// @f4 0x1410734e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterStagger_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterStagger@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterStagger_CombatObjectBase

// @f4 0x141073530
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterSummon_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterSummon@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterSummon_CombatObjectBase

// @f4 0x141073580
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterTargetEffect_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterTargetEffect@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterTargetEffect_CombatObjectBase

// @f4 0x1410735d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterWard_CombatObjectBase {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterWard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMagicCasterWard_CombatObjectBase

// @f4 0x141073620
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatMagicEffectData {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_CombatMagicEffectData(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatMagicEffectData

// @f4 0x141073670
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x1410736f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x141073770
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x1410737f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x141073870
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x1410738f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x141073970
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x1410739f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x141073a70
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x141073af0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x141073b70
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x141073bf0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript {
struct TBO_InstanceData
{
    void** vtable;
    long   uiRefCount;
};

struct ManagedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TBO_InstanceData* ref;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*, OwnedObject*, int);
void CombatObjectBase_dtor(ManagedObject*);

ManagedObject* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript(ManagedObject* object, uint32_t flags)
{
    TBO_InstanceData* ref = object->ref;
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->uiRefCount) == 0)
            ((void (*)(TBO_InstanceData*, int))ref->vtable[0])(ref, 1);
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x141073c70
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x141073cf0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x141073d70
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
struct TBO_InstanceData
{
    virtual ~TBO_InstanceData();
    volatile long referenceCount;
};

struct Object : TBO_InstanceData
{
    uint64_t objectState;
    TBO_InstanceData* retainedObject;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatObjectBase_dtor(TBO_InstanceData* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

Object* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(Object* object, uint32_t flags)
{
    TBO_InstanceData* retained = object->retainedObject;
    if (retained && !_InterlockedDecrement(&retained->referenceCount))
        delete retained;

    CombatObjectBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x141073df0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x141073e70
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x141073ef0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x141073f70
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x141073ff0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak {
struct TBO_InstanceData {
  virtual ~TBO_InstanceData();
  long uiRefCount;
};

class CombatInventoryItemPotion;
class CombatMagicCasterCloak;

template <class Item, class Caster> struct CombatInventoryItemMagicT {
  void *vtable;
  uint64_t unk08;
  uint64_t unk10;
  TBO_InstanceData *caster;
};

typedef CombatInventoryItemMagicT<CombatInventoryItemPotion,
                                  CombatMagicCasterCloak>
    TargetItem;

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(TargetItem *item);
void MemoryManager_UpdateInitState(char *manager, int *counter);
void MemoryManager_Deallocate(char *manager, void *memory, unsigned int flags);

// src: RTTI class and reasoned name for scalar deleting destruction.
void *DestroyCombatInventoryItemMagicT(TargetItem *item, unsigned int flags) {
  TBO_InstanceData *caster = item->caster;
  if (caster) {
    if (_InterlockedDecrement(&caster->uiRefCount) == 0) {
      delete caster;
    }
  }
  CombatObjectBase_dtor(item);
  if (flags & 1) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, item, 0);
  }
  return item;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x141074070
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x1410740f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x141074170
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x1410741f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x141074270
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void CombatObjectBase_dtor(__int64);                 // CombatObjectBase::~CombatObjectBase
void MemoryManager_Deallocate(__int64, __int64, int);    // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(__int64, __int64);         // MemoryManager::UpdateInitState

struct TBO_InstanceData  // src: PDB 1.10.155
{
    virtual ~TBO_InstanceData();  // vtable slot 0: dtr_TBO_InstanceData
    long refCount;                // BSIntrusiveRefCounted, offset 0x08 // src: PDB 1.10.155
};

struct CombatInventoryItemFields  // src: PDB 1.10.155
{
    unsigned char beforeItem[0x18];
    TBO_InstanceData* itemInstance;  // Item.spInstanceData.pPtr, offset 0x18 // src: PDB 1.10.155
};

// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterParalyze>::`scalar deleting destructor' // src: PDB 1.10.155
CombatInventoryItemFields* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze(CombatInventoryItemFields* self, int flags)
{
    TBO_InstanceData* instance = self->itemInstance;
    if (instance != nullptr && _InterlockedDecrement(&instance->refCount) == 0)
        delete instance;

    CombatObjectBase_dtor((__int64)self);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)&MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, (__int64)self, 0);
    }
    return self;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x1410742f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x141074370
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x1410743f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x141074470
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x1410744f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon {
extern uint8_t  MemoryManager_Instance_cbuffer; // src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence; // src: reasoned

void MemoryManager_UpdateInitState( void* heap, uint32_t* state );                       // src: reasoned
void MemoryManager_Deallocate( void* heap, void* block, uint32_t zeroFlag );        // src: reasoned
void CombatObjectBase_dtor( void* item );                                        // src: reasoned

struct NiRefObject // src: RTTI
{
    virtual ~NiRefObject() {} // src: RTTI
    volatile long refCount;   // src: reasoned
};

struct CombatInventoryItemMagicPotionSummon // src: RTTI
{
    uint64_t     baseFields[3]; // src: reasoned
    NiRefObject* caster;        // src: reasoned

    void* ScalarDeletingDestructor( uint32_t flags ); // src: RTTI
};

void* CombatInventoryItemMagicPotionSummon::ScalarDeletingDestructor( uint32_t flags ) // src: RTTI
{
    NiRefObject* ptr = caster;
    if ( ptr != nullptr && _InterlockedDecrement( &ptr->refCount ) == 0 )
    {
        delete ptr;
    }
    CombatObjectBase_dtor( this );
    if ( ( flags & 1 ) != 0 )
    {
        if ( MemoryManager_Instance_uiinitFence != 2 )
        {
            MemoryManager_UpdateInitState( &MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence );
        }
        MemoryManager_Deallocate( &MemoryManager_Instance_cbuffer, this, 0 );
    }
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x141074570
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x1410745f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x141074670
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor {
// Lock-ceremony globals (claim 115/133 family).
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void CombatObjectBase_dtor(void*);
extern void MemoryManager_Deallocate(void*, void*, int);

// Refcounted base embedded by pointer: vptr at +0, refc at +8, Slot0 at vtable+0.
class TBO_InstanceData {
public:
    virtual void Slot0(int);

    long uiRefCount;              // +0x08 (lock dec target)
};

// Holder: base pointer at +0x18.
struct Cls {
    char pad1[0x18];        // Q4 debt
    TBO_InstanceData* f18;           // +0x18

    Cls* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor(int flags);
};

Cls* Cls::CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor(int flags)
{
    TBO_InstanceData* b = f18;
    if (b && _InterlockedDecrement(&b->uiRefCount) == 0) {
        b->Slot0(1);
    }
    CombatObjectBase_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x1410746f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x141074770
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

struct NiRefObject
{
    virtual ~NiRefObject();
    long referenceCount;
};

struct ReferenceOwner
{
    NiRefObject base;
    void* resourceContext;
    NiRefObject* resource;
};

void CombatObjectBase_dtor(NiRefObject* base);

ReferenceOwner* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon(ReferenceOwner* owner, uint32_t deleteFlags)
{
    NiRefObject* resource = owner->resource;
    if (resource && !_InterlockedDecrement(&resource->referenceCount))
        delete resource;

    CombatObjectBase_dtor(&owner->base);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, 0);
    }
    return owner;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x1410747f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak {
class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// An object shared by reference count; the last release deletes it.
struct TBO_InstanceData
{
    virtual ~TBO_InstanceData();

    long uiRefCount;
};

// Stands in for CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak> (src: RTTI); slot 0 is
// its deleting destructor.
struct CombatInventoryItemScrollCloak
{
    virtual ~CombatInventoryItemScrollCloak();
    CombatInventoryItemScrollCloak* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak(uint32_t flags);

    uint64_t unk08;
    uint64_t unk10;
    TBO_InstanceData* caster;
};

void CombatObjectBase_dtor(CombatInventoryItemScrollCloak* item);

// Releases the caster, runs the base destructor and frees the object when bit 0 of flags is set.
CombatInventoryItemScrollCloak* CombatInventoryItemScrollCloak::CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak(uint32_t flags)
{
    TBO_InstanceData* shared = caster;
    if (shared && _InterlockedDecrement(&shared->uiRefCount) == 0)
        delete shared;
    CombatObjectBase_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x141074870
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x1410748f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x141074970
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight {
struct MemoryManager;
struct ResourceOwnerBase;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatObjectBase_dtor(ResourceOwnerBase* owner) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TBO_InstanceData
{
    virtual ~TBO_InstanceData() throw();
    long uiRefCount;
};

struct ResourceReference
{
    TBO_InstanceData* resource;

    ~ResourceReference() throw()
    {
        TBO_InstanceData* held = resource;
        if (held && _InterlockedDecrement(&held->uiRefCount) == 0)
            delete held;
    }
};

struct ResourceOwnerBase
{
    const void* dispatch;
    uint32_t references;
    void* resourceContext;

    ~ResourceOwnerBase() throw() { CombatObjectBase_dtor(this); }
};

struct ResourceOwner : ResourceOwnerBase
{
    ResourceReference resource;

    __forceinline ~ResourceOwner() throw() {}
    ResourceOwner* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight(uint32_t flags);
};

ResourceOwner* ResourceOwner::CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight(uint32_t flags)
{
    this->ResourceOwner::~ResourceOwner();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x1410749f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x141074a70
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x141074af0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x141074b70
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Base of reference-counted engine objects (NiRefObject).
class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;  // 0x08
};

// CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>.
struct ScrollRestoreInventoryItem
{
    uint8_t base[0x18];
    NiRefObject* target;  // 0x18

    ScrollRestoreInventoryItem* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore(uint32_t flags);
};

void CombatObjectBase_dtor(ScrollRestoreInventoryItem* functor);

// Deleting destructor: drops the target reference, destroys the base, and frees the object when asked to.
ScrollRestoreInventoryItem* ScrollRestoreInventoryItem::CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore(uint32_t flags)
{
    NiRefObject* object = target;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
    CombatObjectBase_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x141074bf0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x141074c70
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x141074cf0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x141074d70
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Reference-counted object destroyed with delete when the last reference goes.
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;  // 0x08
};

// Combat inventory item that casts a scroll at a target, holding a counted reference at 0x18.
class CombatInventoryItemScroll
{
public:
    CombatInventoryItemScroll* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(uint32_t flags);

    void* vtable;            // 0x00
    uint64_t data[2];        // 0x08
    TBO_InstanceData* caster;   // 0x18
};

void CombatObjectBase_dtor(CombatInventoryItemScroll* item);

// Deleting destructor: drops the caster reference, runs the base destructor and frees the object when asked to.
CombatInventoryItemScroll* CombatInventoryItemScroll::CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(uint32_t flags)
{
    TBO_InstanceData* oldCaster = caster;
    if (oldCaster && _InterlockedDecrement(&oldCaster->uiRefCount) == 0)
        delete oldCaster;
    CombatObjectBase_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x141074df0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x141074e70
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x141074ef0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x141074f70
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x141074ff0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x141075070
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x1410750f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x141075170
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x1410751f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x141075270
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x1410752f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x141075370
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void CombatObjectBase_dtor(__int64);                 // CombatObjectBase::~CombatObjectBase
void MemoryManager_Deallocate(__int64, __int64, int);    // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(__int64, __int64);         // MemoryManager::UpdateInitState

struct TBO_InstanceData  // src: PDB 1.10.155
{
    virtual ~TBO_InstanceData();  // vtable slot 0: dtr_TBO_InstanceData
    long refCount;                // BSIntrusiveRefCounted, offset 0x08 // src: PDB 1.10.155
};

struct CombatInventoryItemFields  // src: PDB 1.10.155
{
    unsigned char beforeItem[0x18];
    TBO_InstanceData* itemInstance;  // Item.spInstanceData.pPtr, offset 0x18 // src: PDB 1.10.155
};

// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterRestore>::`scalar deleting destructor' // src: PDB 1.10.155
CombatInventoryItemFields* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore(CombatInventoryItemFields* self, int flags)
{
    TBO_InstanceData* instance = self->itemInstance;
    if (instance != nullptr && _InterlockedDecrement(&instance->refCount) == 0)
        delete instance;

    CombatObjectBase_dtor((__int64)self);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)&MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, (__int64)self, 0);
    }
    return self;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x1410753f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x141075470
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x1410754f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x141075570
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
// Reference-counted caster held by the item (reasoned from the template argument); slot 0 is its deleting destructor.
struct CombatMagicCasterTargetEffect
{
    virtual ~CombatMagicCasterTargetEffect();
    long refCount;
};

class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>  // src: RTTI
struct CombatInventoryItemMagicStaff
{
    void* vtable;
    void* unk08;
    void* unk10;
    CombatMagicCasterTargetEffect* effect;

    void CombatObjectBase_dtor();
    CombatInventoryItemMagicStaff* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(uint32_t flags);
};

// Deleting destructor: releases the effect, runs the base destructor, then frees the block when asked.
CombatInventoryItemMagicStaff* CombatInventoryItemMagicStaff::CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(uint32_t flags)
{
    CombatMagicCasterTargetEffect* held = effect;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        delete held;
    CombatObjectBase_dtor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x1410755f0
namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x141075670
namespace ns_CombatInventoryItemPotion_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemPotion_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemPotion_scalar_deleting_dtor

// @f4 0x1410756f0
namespace ns_CombatInventoryItemScroll_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemScroll_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemScroll_scalar_deleting_dtor

// @f4 0x141075770
namespace ns_CombatInventoryItemStaff_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemStaff_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemStaff_scalar_deleting_dtor

// @f4 0x1410757f0
namespace ns_CombatMagicCaster_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatInventoryItemMagic {
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatInventoryItemMagic* member10;  // 10
};

// src: RTTI (slot 0 of CombatMagicCaster's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCaster* object, unsigned int flags)
{
    object->CombatMagicCaster::~CombatMagicCaster();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicCaster_scalar_deleting_dtor

// @f4 0x141075870
namespace ns_CombatMagicCasterArmor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatInventoryItemMagic {
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatInventoryItemMagic* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterArmor@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterArmor : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterArmor() {}
};

// src: RTTI (slot 0 of CombatMagicCasterArmor's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterArmor* object, unsigned int flags)
{
    object->CombatMagicCasterArmor::~CombatMagicCasterArmor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicCasterArmor_scalar_deleting_dtor

// @f4 0x1410758f0
namespace ns_CombatMagicCasterBoundItem_scalar_deleting_dtor {
extern "C" long _InterlockedDecrement(long volatile* value);

extern "C" void CombatObjectBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, void* c);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

// src: RTTI. A reference-counted effect handle whose second virtual slot frees it.
class CombatInventoryItemMagic {
public:
    virtual void slot00();
    virtual void release();
    volatile long refCount; // +8
};

// src: RTTI (CombatMagicCaster vftable written by this function).
struct CombatMagicCaster {
    CombatMagicCaster() {}
    virtual void slot00();
    char pad08[8];
    CombatInventoryItemMagic* effect; // +0x10
};

void* CombatMagicCasterBoundItem_scalar_deleting_dtor(CombatMagicCaster* self, int flags) {
    self->CombatMagicCaster::CombatMagicCaster();

    CombatInventoryItemMagic* effect = self->effect;
    if (effect && _InterlockedDecrement(&effect->refCount) == 0)
        effect->release();

    CombatObjectBase_dtor(self);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_CombatMagicCasterBoundItem_scalar_deleting_dtor

// @f4 0x141075970
namespace ns_CombatMagicCasterChameleon_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatInventoryItemMagic {
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatInventoryItemMagic* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterChameleon@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterChameleon : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterChameleon() {}
};

// src: RTTI (slot 0 of CombatMagicCasterChameleon's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterChameleon* object, unsigned int flags)
{
    object->CombatMagicCasterChameleon::~CombatMagicCasterChameleon();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicCasterChameleon_scalar_deleting_dtor

// @f4 0x1410759f0
namespace ns_CombatMagicCasterCloak_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatInventoryItemMagic {
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatInventoryItemMagic* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterCloak@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterCloak : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterCloak() {}
};

// src: RTTI (slot 0 of CombatMagicCasterCloak's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterCloak* object, unsigned int flags)
{
    object->CombatMagicCasterCloak::~CombatMagicCasterCloak();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicCasterCloak_scalar_deleting_dtor

// @f4 0x141075a70
namespace ns_CombatMagicCasterDisarm_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatInventoryItemMagic {
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatInventoryItemMagic* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterDisarm@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterDisarm : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterDisarm() {}
};

// src: RTTI (slot 0 of CombatMagicCasterDisarm's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterDisarm* object, unsigned int flags)
{
    object->CombatMagicCasterDisarm::~CombatMagicCasterDisarm();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicCasterDisarm_scalar_deleting_dtor

// @f4 0x141075af0
namespace ns_CombatMagicCasterInvisibility_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatInventoryItemMagic {
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatInventoryItemMagic* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterInvisibility@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterInvisibility : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterInvisibility() {}
};

// src: RTTI (slot 0 of CombatMagicCasterInvisibility's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterInvisibility* object, unsigned int flags)
{
    object->CombatMagicCasterInvisibility::~CombatMagicCasterInvisibility();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicCasterInvisibility_scalar_deleting_dtor

// @f4 0x141075b70
namespace ns_CombatMagicCasterLight_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatInventoryItemMagic {
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatInventoryItemMagic* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterLight@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterLight : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterLight() {}
};

// src: RTTI (slot 0 of CombatMagicCasterLight's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterLight* object, unsigned int flags)
{
    object->CombatMagicCasterLight::~CombatMagicCasterLight();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicCasterLight_scalar_deleting_dtor

// @f4 0x141075bf0
namespace ns_CombatMagicCasterOffensive_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatInventoryItemMagic {
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatInventoryItemMagic* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterOffensive@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterOffensive : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterOffensive() {}
};

// src: RTTI (slot 0 of CombatMagicCasterOffensive's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterOffensive* object, unsigned int flags)
{
    object->CombatMagicCasterOffensive::~CombatMagicCasterOffensive();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicCasterOffensive_scalar_deleting_dtor

// @f4 0x141075c70
namespace ns_CombatMagicCasterParalyze_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatInventoryItemMagic {
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatInventoryItemMagic* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterParalyze@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterParalyze : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterParalyze() {}
};

// src: RTTI (slot 0 of CombatMagicCasterParalyze's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterParalyze* object, unsigned int flags)
{
    object->CombatMagicCasterParalyze::~CombatMagicCasterParalyze();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicCasterParalyze_scalar_deleting_dtor

// @f4 0x141075cf0
namespace ns_CombatMagicCasterReanimate_scalar_deleting_dtor {
struct CombatMagicCasterReanimate;
struct CombatProjectileAimController;
struct CombatInventoryItemMagic;

struct CombatMagicCasterReanimate
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    CombatInventoryItemMagic* spMagicItem; // +0x10
    uint8_t pad18[0x8];
    CombatProjectileAimController* spAimController; // +0x20
};

struct CombatProjectileAimController
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatInventoryItemMagic
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char CombatMagicCaster_vftable[];
extern unsigned char CombatMagicCasterReanimate_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* CombatObjectBase_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* CombatMagicCasterReanimate_scalar_deleting_dtor(CombatMagicCasterReanimate* apArg1, int apArg2)
{
    apArg1->m0 = CombatMagicCasterReanimate_vftable;
    if (apArg1->spAimController != 0)
    {
        CombatProjectileAimController* value = apArg1->spAimController;
        long count0 = _InterlockedDecrement((long*)&apArg1->spAimController->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    CombatInventoryItemMagic* value3 = apArg1->spMagicItem;
    apArg1->m0 = CombatMagicCaster_vftable;
    if (value3 != 0)
    {
        if (_InterlockedDecrement((long*)&value3->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    CombatObjectBase_dtor(apArg1);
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
}   // namespace ns_CombatMagicCasterReanimate_scalar_deleting_dtor

// @f4 0x141075da0
namespace ns_CombatMagicCasterRestore_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatInventoryItemMagic {
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatInventoryItemMagic* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterRestore@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterRestore : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterRestore() {}
};

// src: RTTI (slot 0 of CombatMagicCasterRestore's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterRestore* object, unsigned int flags)
{
    object->CombatMagicCasterRestore::~CombatMagicCasterRestore();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicCasterRestore_scalar_deleting_dtor

// @f4 0x141075e20
namespace ns_CombatMagicCasterScript_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void CombatObjectBase_dtor(void* object) throw();   // NiRefObject destructor body



// src: RTTI (CombatObject, CombatMagicCaster, CombatMagicCasterScript).
class __declspec(novtable) CombatObject : public NiRefObject
{
public:
    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

class CombatMagicCaster : public CombatObject
{
public:
    virtual ~CombatMagicCaster() throw() {}

    NiPointer<NiRefObject> magicItem;  // 10
};

class CombatMagicCasterScript : public CombatMagicCaster
{
public:
    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI. CombatMagicCasterScript, virtual slot 0 (scalar deleting destructor).
void* CombatMagicCasterScript::ScalarDeletingDestructor(unsigned int flags)
{
    this->CombatMagicCasterScript::~CombatMagicCasterScript();
    if (flags & 1)
        CombatObject::operator delete(this);
    return this;
}
}   // namespace ns_CombatMagicCasterScript_scalar_deleting_dtor

// @f4 0x141075ea0
namespace ns_CombatMagicCasterStagger_scalar_deleting_dtor {
struct MemoryManager;
struct CombatMagicCaster;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const CombatMagicCaster_vftable[];
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void CombatObjectBase_dtor(CombatMagicCaster* caster);

struct CombatInventoryItemMagic
{
    virtual void Reset();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CombatMagicCaster
{
    const void* dispatch;
    uint64_t casterState;
    CombatInventoryItemMagic* cast;

    CombatMagicCaster* CombatMagicCasterStagger_scalar_deleting_dtor(uint32_t deletionFlags);
};

CombatMagicCaster* CombatMagicCaster::CombatMagicCasterStagger_scalar_deleting_dtor(uint32_t deletionFlags)
{
    dispatch = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* state = cast;
    if (state && !_InterlockedDecrement(&state->m_uiRefCount))
        state->DeleteThis();

    CombatObjectBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatMagicCasterStagger_scalar_deleting_dtor

// @f4 0x141075f20
namespace ns_CombatMagicCasterSummon_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatInventoryItemMagic {
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatInventoryItemMagic* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterSummon@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterSummon : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterSummon() {}
};

// src: RTTI (slot 0 of CombatMagicCasterSummon's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterSummon* object, unsigned int flags)
{
    object->CombatMagicCasterSummon::~CombatMagicCasterSummon();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicCasterSummon_scalar_deleting_dtor

// @f4 0x141075fa0
namespace ns_CombatMagicCasterTargetEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatInventoryItemMagic {
public:
    virtual ~CombatInventoryItemMagic();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatInventoryItemMagic* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterTargetEffect@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterTargetEffect : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterTargetEffect() {}
};

// src: RTTI (slot 0 of CombatMagicCasterTargetEffect's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterTargetEffect* object, unsigned int flags)
{
    object->CombatMagicCasterTargetEffect::~CombatMagicCasterTargetEffect();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicCasterTargetEffect_scalar_deleting_dtor

// @f4 0x141076020
namespace ns_CombatMagicCasterWard_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Reference-counted engine object (NiRefObject layout): slot 1 deletes the object.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// Base of the combat AI objects.
class CombatObject
{
public:
    virtual void Slot00();

    uint64_t unk08;
};

void CombatObjectBase_dtor(CombatObject* object);

// Casts one magic item in combat.  src: RTTI
class CombatMagicCaster : public CombatObject
{
public:
    // Releases the held magic item reference, then runs the CombatObject teardown (CombatObjectBase_dtor).
    virtual ~CombatMagicCaster()
    {
        NiRefObject* object = item;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
        CombatObjectBase_dtor(this);
    }

    NiRefObject* item;  // 0x10
};

// Casts a ward in combat.  src: RTTI
class CombatMagicCasterWard : public CombatMagicCaster
{
public:
    CombatMagicCasterWard* CombatMagicCasterWard_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor.
CombatMagicCasterWard* CombatMagicCasterWard::CombatMagicCasterWard_scalar_deleting_dtor(uint32_t flags)
{
    this->CombatMagicCasterWard::~CombatMagicCasterWard();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_CombatMagicCasterWard_scalar_deleting_dtor

// @f4 0x1410760a0
namespace ns_CombatMagicItemData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicItemData;

void CombatMagicItemData_dtor(CombatMagicItemData* object);  // CombatMagicItemData's destructor

// src: RTTI (slot 0 of CombatMagicItemData's vtable, .?AVCombatMagicItemData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicItemData* object, unsigned int flags)
{
    CombatMagicItemData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMagicItemData_scalar_deleting_dtor

// @f4 0x141076100
namespace ns_CombatMagicItemSkillChecker_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVCombatMagicItemSkillChecker@@)
class CombatMagicItemSkillChecker : public MagicItemTraversalFunctor {
public:
    virtual ~CombatMagicItemSkillChecker() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of CombatMagicItemSkillChecker's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* CombatMagicItemSkillChecker::ScalarDeletingDestructor(unsigned int flags)
{
    this->CombatMagicItemSkillChecker::~CombatMagicItemSkillChecker();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_CombatMagicItemSkillChecker_scalar_deleting_dtor

// @f4 0x141076160  game/ai/combat/CombatMagicCaster.h:78
namespace ns_CombatMagicEffectDataManager_AddEffectData {
struct CombatMagicEffectData;
struct Entry;


struct Table
{
    uint32_t pad00;
    uint32_t capacity;              // 0x04
    uint32_t free;                  // 0x08
    uint32_t pad0c;
    Entry* sentinel;      // 0x10
    uint64_t pad18;
    Entry* entries;       // 0x20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* crc, uint64_t value, uint32_t seed) throw();
bool BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_NoOpPreviousValueFunctor(Table* table, Entry* entries, uint32_t hash, const uint64_t* key,
                   CombatMagicEffectData* const* value, NoOpPreviousValueFunctor* functor) throw();
void BSTScatterTableBase_Rehash_CombatMagicEffectData(Table* table) throw();

static inline uint32_t HashKey(uint64_t key)
{
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, key, 0);
    return h;
}

class CombatMagicEffectDataManager
{
public:
    void AddEffectData(uint64_t auiKey, CombatMagicEffectData* apEffectData);

    char pad00[0x10];
    Table EffectDataMap;  // 0x10
};

// src: PC_PDB_2019 0x141076160
void CombatMagicEffectDataManager::AddEffectData(uint64_t auiKey, CombatMagicEffectData* apEffectData)
{
    Table* table = &EffectDataMap;
    uint32_t hash = HashKey(auiKey);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_NoOpPreviousValueFunctor(table, table->entries, hash, &auiKey, &apEffectData, &functor))
        BSTScatterTableBase_Rehash_CombatMagicEffectData(table);
}
}   // namespace ns_CombatMagicEffectDataManager_AddEffectData

// @f4 0x1410761f0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatMagicEffectData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatMagicEffectData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatMagicEffectData

// @f4 0x141076240  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterArmor {
bool CombatInventoryItemMagic_CheckShouldEquip(void* source, void* target);
bool CombatMagicCasterArmor_CheckShouldEquip(void* source, void* target);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterArmor(void* source, void* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(source, apCombatController))
    {
        if (CombatMagicCasterArmor_CheckShouldEquip(apCombatController, source))
            return true;
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x141076290  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterBoundItem_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterBoundItem(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterBoundItem_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x1410762e0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterChameleon {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterChameleon_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterChameleon(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterChameleon_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x141076330  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterCloak {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterCloak_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterCloak(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterCloak_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x141076380  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterDisarm {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterDisarm_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterDisarm(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterDisarm_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x1410763d0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterInvisibility_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterInvisibility(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterInvisibility_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x141076420  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterLight {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterLight_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterLight(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterLight_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x141076470  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterOffensive {
class CheckSubject;
bool CombatInventoryItemMagic_CheckShouldEquip(void* owner, CheckSubject* subject);   // the first check
bool CombatController_IsFleeing(CheckSubject* subject);                // the check that must fail

// src: the function's name is not known. True when CombatInventoryItemMagic_CheckShouldEquip passes and CombatController_IsFleeing fails for the subject.
bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterOffensive(void* owner, CheckSubject* apCombatController)
{
    return CombatInventoryItemMagic_CheckShouldEquip(owner, apCombatController) && !CombatController_IsFleeing(apCombatController);
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x1410764a0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterParalyze {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterParalyze_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterParalyze(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterParalyze_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x1410764f0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterReanimate {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterReanimate_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterReanimate(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterReanimate_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x141076540  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterRestore {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterRestore_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterRestore(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterRestore_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x141076590  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterScript {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterScript_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterScript(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterScript_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x1410765e0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterStagger {
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterStagger>::CheckShouldEquip  // src: PDB 1.10.155
// Returns whether this stagger item should be equipped for the given controller.

struct CombatInventoryItemMagicT; // src: PDB 1.10.155



extern unsigned char MagicStaggerRestrictionTimerKey[]; // MagicStaggerRestrictionTimerKey  // src: PDB 1.10.155
extern float AITimer_fTimer;           // AITimer::fTimer  // src: PDB 1.10.155

extern bool CombatInventoryItemMagic_CheckShouldEquip(CombatInventoryItemMagicT* apItem, CombatController* apController);
extern bool CombatController_IsFleeing(CombatController* apController);
extern AITimer* CombatBlackboard_GetValue_AITimer(CombatBlackboard* apBlackboard, AITimer* apTimer, const unsigned char* apKey);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterStagger(CombatInventoryItemMagicT* apItem, CombatController* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(apItem, apCombatController) && !CombatController_IsFleeing(apCombatController))
    {
        AITimer timerScratch;
        AITimer* pTimer = CombatBlackboard_GetValue_AITimer(apCombatController->pCombatBlackboard, &timerScratch, MagicStaggerRestrictionTimerKey);
        if (AITimer_fTimer - pTimer->fStartTime >= pTimer->fTargetTime)
            return true;
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x141076640  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterSummon {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterSummon_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterSummon(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterSummon_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x141076690  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterTargetEffect_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterTargetEffect_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x1410766e0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterWard {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterWard_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterWard(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterWard_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x141076730  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterArmor {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterArmor_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterArmor(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterArmor_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x141076780  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterBoundItem_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterBoundItem(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterBoundItem_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x1410767d0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterChameleon {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterChameleon_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterChameleon(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterChameleon_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x141076820  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterCloak {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterCloak_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterCloak(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterCloak_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x141076870  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterDisarm {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterDisarm_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterDisarm(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterDisarm_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x1410768c0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterInvisibility_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterInvisibility(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterInvisibility_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x141076910  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterLight {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterLight_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterLight(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterLight_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x141076960  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterOffensive {
class CheckSubject;
bool CombatInventoryItemMagic_CheckShouldEquip(void* owner, CheckSubject* subject);   // the first check
bool CombatController_IsFleeing(CheckSubject* subject);                // the check that must fail

// src: the function's name is not known. True when CombatInventoryItemMagic_CheckShouldEquip passes and CombatController_IsFleeing fails for the subject.
bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterOffensive(void* owner, CheckSubject* apCombatController)
{
    return CombatInventoryItemMagic_CheckShouldEquip(owner, apCombatController) && !CombatController_IsFleeing(apCombatController);
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x141076990  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterParalyze {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterParalyze_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterParalyze(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterParalyze_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x1410769e0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterReanimate {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterReanimate_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterReanimate(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterReanimate_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x141076a30  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterRestore {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterRestore_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterRestore(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterRestore_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x141076a80  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterScript {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterScript_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterScript(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterScript_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x141076ad0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterStagger {
// CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterStagger: a check on an actor: true when CombatInventoryItemMagic_CheckShouldEquip accepts it, CombatController_IsFleeing does not, and the timer
// CombatBlackboard_GetValue_AITimer finds for it (under the key in MagicStaggerRestrictionTimerKey) has run its length by the time in AITimer_fTimer. The
// check, the actor, its timer holder and the timer are private stand-ins in own words.

struct TimerSpan
{
    float start;
    float length;
};

struct TimerKey;
struct TimerHolder;

extern float AITimer_fTimer;        // the current time
extern TimerKey MagicStaggerRestrictionTimerKey;     // the timer's key

struct CombatController
{
    uint8_t unknown000[0x58];
    TimerHolder* pCombatBlackboard;
};

bool CombatController_IsFleeing(CombatController* actor);
const TimerSpan* CombatBlackboard_GetValue_AITimer(TimerHolder* holder, TimerSpan* scratch, const TimerKey* key);

struct ActorCheck
{
    bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterStagger(CombatController* actor);
    bool CombatInventoryItemMagic_CheckShouldEquip(CombatController* actor);
};

bool ActorCheck::CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterStagger(CombatController* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(apCombatController) && !CombatController_IsFleeing(apCombatController))
    {
        TimerSpan scratch;
        const TimerSpan* timer = CombatBlackboard_GetValue_AITimer(apCombatController->pCombatBlackboard, &scratch, &MagicStaggerRestrictionTimerKey);
        if (AITimer_fTimer - timer->start >= timer->length)
            return true;
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x141076b30  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterSummon {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterSummon_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterSummon(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterSummon_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x141076b80  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
// CombatInventoryItemMagic::CheckShouldEquip  // src: PDB 1.10.155
bool CombatInventoryItemMagic_CheckShouldEquip(void* aThis, void* apCombatController);

// CombatMagicCasterTargetEffect::CheckShouldEquip  // src: PDB 1.10.155
bool CombatMagicCasterTargetEffect_CheckShouldEquip(void* apCombatController, void* aThis);

// CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>::CheckShouldEquip  // src: PDB 1.10.155
bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(void* thisPtr, void* apCombatController)
{
	return CombatInventoryItemMagic_CheckShouldEquip(thisPtr, apCombatController) != 0
	    && CombatMagicCasterTargetEffect_CheckShouldEquip(apCombatController, thisPtr) != 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x141076bd0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterWard {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterWard_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterWard(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterWard_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x141076c20  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterArmor {
struct CombatItemUser;
struct CombatInventoryItem;

bool CombatInventoryItemMagic_CheckShouldEquip(CombatInventoryItem* item, CombatItemUser* user);
bool CombatMagicCasterArmor_CheckShouldEquip(CombatItemUser* user, CombatInventoryItem* item);

// The item can be used when the item-side check passes and the user accepts it.
bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterArmor(CombatInventoryItem* item, CombatItemUser* apCombatController)
{
    return CombatInventoryItemMagic_CheckShouldEquip(item, apCombatController) && CombatMagicCasterArmor_CheckShouldEquip(apCombatController, item);
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x141076c70  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterBoundItem_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterBoundItem(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterBoundItem_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x141076cc0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterChameleon {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterChameleon_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterChameleon(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterChameleon_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x141076d10  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterCloak {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterCloak_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterCloak(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterCloak_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x141076d60  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterDisarm {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterDisarm_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterDisarm(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterDisarm_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x141076db0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterInvisibility_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterInvisibility(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterInvisibility_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x141076e00  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterLight {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterLight_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterLight(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterLight_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x141076e50  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterOffensive {
class CheckSubject;
bool CombatInventoryItemMagic_CheckShouldEquip(void* owner, CheckSubject* subject);   // the first check
bool CombatController_IsFleeing(CheckSubject* subject);                // the check that must fail

// src: the function's name is not known. True when CombatInventoryItemMagic_CheckShouldEquip passes and CombatController_IsFleeing fails for the subject.
bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterOffensive(void* owner, CheckSubject* apCombatController)
{
    return CombatInventoryItemMagic_CheckShouldEquip(owner, apCombatController) && !CombatController_IsFleeing(apCombatController);
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x141076e80  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterParalyze {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterParalyze_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterParalyze(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterParalyze_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x141076ed0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterReanimate {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterReanimate_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterReanimate(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterReanimate_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x141076f20  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterRestore {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterRestore_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterRestore(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterRestore_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x141076f70  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterScript {
// Combat scroll item, virtual slot 12: the item qualifies only when the base magic item check passes and the
// script caster accepts it for this controller.

class CombatController;

class CombatInventoryItemScroll
{
public:
	bool CombatInventoryItemMagic_CheckShouldEquip(CombatController* a_controller);

	uint64_t unk00;  // 00
};

class CombatMagicCasterScript
{
public:
	static bool CombatMagicCasterScript_CheckShouldEquip(CombatController* a_controller, CombatInventoryItemScroll* a_item);
};

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
	bool CheckShouldEquip(CombatController* a_controller);
};

// src: RTTI (CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, slot 12)
template <>
bool CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>::CheckShouldEquip(
	CombatController* apCombatController)
{
	return CombatInventoryItemScroll::CombatInventoryItemMagic_CheckShouldEquip(apCombatController) &&
		CombatMagicCasterScript::CombatMagicCasterScript_CheckShouldEquip(apCombatController, this);
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x141076fc0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterStagger {
struct TimerMap;

struct UpdateTimer
{
    float lastUpdate;
    float interval;
};

struct CombatController
{
    unsigned char contextState[0x58];
    TimerMap* pCombatBlackboard;
};

extern FixedString MagicStaggerRestrictionTimerKey;
extern float AITimer_fTimer;

bool CombatInventoryItemMagic_CheckShouldEquip(Condition* condition, CombatController* context);
bool CombatController_IsFleeing(CombatController* context);
UpdateTimer* CombatBlackboard_GetValue_AITimer(TimerMap* timers, UpdateTimer* result, const FixedString* key);

inline bool TimerElapsed(TimerMap* timers)
{
    UpdateTimer result;
    const UpdateTimer* timer = CombatBlackboard_GetValue_AITimer(timers, &result, &MagicStaggerRestrictionTimerKey);
    return AITimer_fTimer - timer->lastUpdate >= timer->interval;
}

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterStagger(Condition* condition, CombatController* apCombatController)
{
    return CombatInventoryItemMagic_CheckShouldEquip(condition, apCombatController) && !CombatController_IsFleeing(apCombatController) && TimerElapsed(apCombatController->pCombatBlackboard);
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x141077020  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterSummon {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterSummon_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterSummon(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterSummon_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x141077070  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterTargetEffect_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterTargetEffect_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x1410770c0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterWard {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterWard_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterWard(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterWard_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x141077110  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterArmor {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterArmor_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterArmor(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterArmor_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x141077160  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterBoundItem_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterBoundItem(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterBoundItem_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x1410771b0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterChameleon {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterChameleon_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterChameleon(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterChameleon_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x141077200  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterCloak {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterCloak_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterCloak(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterCloak_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x141077250  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterDisarm {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterDisarm_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterDisarm(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterDisarm_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x1410772a0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterInvisibility_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterInvisibility(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterInvisibility_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x1410772f0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterLight {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterLight_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterLight(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterLight_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x141077340  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterOffensive {
class CheckSubject;
bool CombatInventoryItemMagic_CheckShouldEquip(void* owner, CheckSubject* subject);   // the first check
bool CombatController_IsFleeing(CheckSubject* subject);                // the check that must fail

// src: the function's name is not known. True when CombatInventoryItemMagic_CheckShouldEquip passes and CombatController_IsFleeing fails for the subject.
bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterOffensive(void* owner, CheckSubject* apCombatController)
{
    return CombatInventoryItemMagic_CheckShouldEquip(owner, apCombatController) && !CombatController_IsFleeing(apCombatController);
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x141077370  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterParalyze {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterParalyze_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterParalyze(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterParalyze_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x1410773c0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterReanimate {
struct CombatActor;

// Staff item that casts a reanimate spell in combat.
struct CombatReanimateStaffItem
{
    bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterReanimate(CombatActor* actor);
};

bool CombatInventoryItemMagic_CheckShouldEquip(CombatReanimateStaffItem* item, CombatActor* actor);
bool CombatMagicCasterReanimate_CheckShouldEquip(CombatActor* actor, CombatReanimateStaffItem* item);

// The item is usable when the base staff checks pass and the reanimate caster accepts the actor.
bool CombatReanimateStaffItem::CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterReanimate(CombatActor* apCombatController)
{
    return CombatInventoryItemMagic_CheckShouldEquip(this, apCombatController) && CombatMagicCasterReanimate_CheckShouldEquip(apCombatController, this);
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x141077410  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterRestore {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterRestore_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterRestore(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterRestore_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x141077460  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterScript {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterScript_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterScript(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterScript_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x1410774b0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterStagger {
// CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterStagger: a check on an actor: true when CombatInventoryItemMagic_CheckShouldEquip accepts it, CombatController_IsFleeing does not, and the timer
// CombatBlackboard_GetValue_AITimer finds for it (under the key in MagicStaggerRestrictionTimerKey) has run its length by the time in AITimer_fTimer. The
// check, the actor, its timer holder and the timer are private stand-ins in own words.

struct TimerSpan
{
    float start;
    float length;
};

struct TimerKey;
struct TimerHolder;

extern float AITimer_fTimer;        // the current time
extern TimerKey MagicStaggerRestrictionTimerKey;     // the timer's key

struct CombatController
{
    uint8_t unknown000[0x58];
    TimerHolder* pCombatBlackboard;
};

bool CombatController_IsFleeing(CombatController* actor);
const TimerSpan* CombatBlackboard_GetValue_AITimer(TimerHolder* holder, TimerSpan* scratch, const TimerKey* key);

struct ActorCheck
{
    bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterStagger(CombatController* actor);
    bool CombatInventoryItemMagic_CheckShouldEquip(CombatController* actor);
};

bool ActorCheck::CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterStagger(CombatController* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(apCombatController) && !CombatController_IsFleeing(apCombatController))
    {
        TimerSpan scratch;
        const TimerSpan* timer = CombatBlackboard_GetValue_AITimer(apCombatController->pCombatBlackboard, &scratch, &MagicStaggerRestrictionTimerKey);
        if (AITimer_fTimer - timer->start >= timer->length)
            return true;
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x141077510  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterSummon {
struct UnkFilterTarget;

bool CombatInventoryItemMagic_CheckShouldEquip(UnkFilterTarget* first, UnkFilterTarget* second);
bool CombatMagicCasterSummon_CheckShouldEquip(UnkFilterTarget* second, UnkFilterTarget* first);

// Whether the target passes both of the checks the caller asks about.
bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterSummon(UnkFilterTarget* first, UnkFilterTarget* apCombatController)
{
    return CombatInventoryItemMagic_CheckShouldEquip(first, apCombatController) && CombatMagicCasterSummon_CheckShouldEquip(apCombatController, first);
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x141077560  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterTargetEffect_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterTargetEffect_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x1410775b0  game/ai/combat/CombatInventoryItem.h:446
namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterWard {
struct TESForm;
struct BGSListForm;

bool CombatInventoryItemMagic_CheckShouldEquip(TESForm* form, BGSListForm* list);
bool CombatMagicCasterWard_CheckShouldEquip(BGSListForm* list, TESForm* form);

bool CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterWard(TESForm* form, BGSListForm* apCombatController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(form, apCombatController)) {
        if (CombatMagicCasterWard_CheckShouldEquip(apCombatController, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatInventoryItemMagicT_CheckShouldEquip_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x141077600  game/ai/combat/CombatMagicCaster.h:110
namespace ns_CombatMagicCaster_CheckShouldEquip {
unsigned char CombatController_IsFleeing();

bool CombatMagicCaster_CheckShouldEquip()
{
    unsigned char result = CombatController_IsFleeing();
    return result == 0;
}
}   // namespace ns_CombatMagicCaster_CheckShouldEquip

// @f4 0x141077620  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterArmor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatInventoryItem (src: RTTI); its copy constructor is CombatInventoryItem_ctor.
class CombatInventoryItem_ctor_
{
public:
    CombatInventoryItem_ctor_(const CombatInventoryItem_ctor_& other) throw();
    virtual ~CombatInventoryItem_ctor_();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x38 - 0x8];
};


// src: RTTI (vtable ??_7CombatInventoryItemMagic@@6B@)
class CombatInventoryItemMagic : public CombatInventoryItem_ctor_
{
public:
    virtual ~CombatInventoryItemMagic();

    EffectItem* spell;                    // 0x38
    uint32_t value40;               // 0x40
    uint32_t value44;               // 0x44
    uint32_t value48;               // 0x48
    CombatRange pair; // 0x4C
};

class CombatMagicCasterArmor;

// src: RTTI (vtable ??_7?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@6B@)
template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) throw() : Item(other) {}
    virtual ~CombatInventoryItemMagicT();

    CombatInventoryItem_ctor_* Clone() const;
};

// Clone (virtual slot 10): a copy of this armor-caster magic item.
template <>
CombatInventoryItem_ctor_* CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>::Clone() const
{
    return new CombatInventoryItemMagicT(*this);
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x1410776d0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterBoundItem(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterBoundItem;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x141077780  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterChameleon {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void*, void*);
extern void* MemoryManager_Allocate(void*, long, long, long);
extern void CombatInventoryItem_ctor(void*, const void*);

class CombatInventoryItemMagic;
class CombatMagicCasterChameleon;


// The base item this clone copies into a fresh allocation (Q5 flagged until include/ has it); src: RTTI.
class CombatInventoryItemMagic {
public:
    __forceinline CombatInventoryItemMagic(const CombatInventoryItemMagic* src) throw() {
        f38 = src->f38;
        f40 = src->f40;
        f44 = src->f44;
        f48 = src->f48;
        f4c = src->f4c;
    }
    virtual void Placeholder();

    void* unk08;
    TESForm* Item_pObject;
    TBO_InstanceData* Item_spInstanceData_pPtr;
    void* unk20;
    BGSEquipSlot* Slot_pEquipSlot;
    void* unk30;
    uint64_t f38;
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    CombatRange f4c;
};

// The concrete template specialization of this item (Q5 flagged until include/ has it); src: RTTI.
template <class A, class B>
class CombatInventoryItemMagicT : public CombatInventoryItemMagic {
public:
    __forceinline CombatInventoryItemMagicT(const CombatInventoryItemMagicT* src) throw()
        : CombatInventoryItemMagic(src) {}
};

typedef CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon> Item;

// Clones this item into a freshly allocated instance, or 0 when the allocator returns none.
Item* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterChameleon(Item* self)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Item* p = (Item*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, 0);
    if (p) {
        CombatInventoryItem_ctor(p, self);
        new (p) Item(self);
        return p;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x141077830  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterCloak {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterCloak;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterCloak(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterCloak;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x1410778e0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterDisarm {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterDisarm;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterDisarm(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterDisarm;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x141077990  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterInvisibility;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterInvisibility(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterInvisibility;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x141077a40  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterLight {
// MemoryManager_Instance_uiinitFence is the one-time-init state of the global allocator (0 uninit, 1 busy, 2 ready);
// MemoryManager_Instance_cbuffer is the allocator itself.  The two vtable names come from the executable's RTTI.
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* allocator, void* state);
void* MemoryManager_Allocate(void* allocator, uint32_t size, uint32_t arg3, uint32_t arg4);
void CombatInventoryItem_ctor(void* dest, const void* src);
}

class CombatMagicCasterLight {
public:
    virtual void lightVirtual();
};

class CombatInventoryItemMagic {
public:
    virtual void magicVirtual();
    uint64_t unk08;
    uint64_t Item_pObject;
    uint64_t Item_spInstanceData_pPtr;
    uint64_t unk20;
    uint64_t Slot_pEquipSlot;
    uint64_t unk30;
    EffectItem* pEffect;
    uint32_t fDuration;
    uint32_t fMagnitude;
    uint32_t fCost;
    uint32_t f4cLo;
    uint32_t f4cHi;
};

template <class Item, class Caster>
class CombatInventoryItemMagicT {
public:
    virtual void templatedVirtual();
};

// Virtual clone (slot 10) of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>.
// src: RTTI (owner of virtual slot 10) and the allocator/helper symbols in the executable.
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterLight(CombatInventoryItemMagic* self)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, 0);
    if (mem) {
        CombatInventoryItem_ctor(mem, self);

        CombatInventoryItemMagic* mid = new (mem) CombatInventoryItemMagic;
        mid->pEffect = self->pEffect;
        mid->fDuration = self->fDuration;
        mid->fMagnitude = self->fMagnitude;
        mid->fCost = self->fCost;
        *(uint64_t*)&mid->f4cLo = *(uint64_t*)&self->f4cLo;

        return new (mem) CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x141077af0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterOffensive {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterOffensive;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterOffensive(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterOffensive;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x141077ba0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterParalyze {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterParalyze;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterParalyze(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterParalyze;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x141077c50  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterReanimate {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* object, void* guard);
    void* MemoryManager_Allocate(void* pool, uint32_t size, uint32_t a3, uint32_t a4);
    void CombatInventoryItem_ctor(void* dest, const void* source);
}

// src: RTTI
class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;
class CombatInventoryItemMagic {
public:
    virtual void itemVirtual();
    void* itemField08;
    TESForm* itemField10;
    TBO_InstanceData* itemField18;
    void* itemField20;
    BGSEquipSlot* itemField28;
    void* itemField30;
};

// src: RTTI
class CombatMagicCasterReanimate {
public:
    void* casterTarget;
    uint32_t casterCount;
    uint32_t casterFlags;
    uint32_t casterIndex;
    uint32_t casterLow;
    uint32_t casterHigh;
};

// src: RTTI
template<class T, class U>
class CombatInventoryItemMagicT {
public:
    virtual void itemVirtual();
    void* itemField08;
    void* itemField10;
    void* itemField18;
    void* itemField20;
    void* itemField28;
    void* itemField30;
    U caster;
};

inline void* operator new(size_t, void* address) { return address; }

// src: RTTI (virtual function slot 10 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>)
void* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterReanimate(CombatInventoryItemMagic* self) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* allocation = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, 0);
    if (allocation) {
        CombatInventoryItem_ctor(allocation, self);
        new (allocation) CombatInventoryItemMagic();

        CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>* dst =
            reinterpret_cast<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>*>(allocation);
        const CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>* src =
            reinterpret_cast<const CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>*>(self);
        dst->caster.casterTarget = src->caster.casterTarget;
        dst->caster.casterCount = src->caster.casterCount;
        dst->caster.casterFlags = src->caster.casterFlags;
        dst->caster.casterIndex = src->caster.casterIndex;
        *reinterpret_cast<uint64_t*>(&dst->caster.casterLow) =
            *reinterpret_cast<const uint64_t*>(&src->caster.casterLow);

        new (allocation) CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>();
        return allocation;
    }
    return nullptr;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x141077d00  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterRestore {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterRestore;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterRestore(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterRestore;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x141077db0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterScript {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterScript;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterScript(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterScript;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x141077e60  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterStagger {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterStagger;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterStagger(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterStagger;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x141077f10  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterSummon {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterSummon;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterSummon(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterSummon;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x141077fc0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x141078070  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterWard {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterWard;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterWard(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemMagic_CombatMagicCasterWard;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x141078120  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterArmor {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterArmor;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterArmor(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterArmor;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x1410781d0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterBoundItem;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterBoundItem(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterBoundItem;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x141078280  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterChameleon {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterChameleon;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterChameleon(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterChameleon;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x141078330  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterCloak {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterCloak;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterCloak(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterCloak;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x1410783e0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterDisarm {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterDisarm;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterDisarm(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterDisarm;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x141078490  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterInvisibility;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterInvisibility(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterInvisibility;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x141078540  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterLight {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterLight(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterLight;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x1410785f0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterOffensive {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterOffensive(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterOffensive;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x1410786a0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterParalyze {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterParalyze(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterParalyze;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x141078750  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterReanimate {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterReanimate;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterReanimate(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterReanimate;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x141078800  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterRestore {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterRestore;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterRestore(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterRestore;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x1410788b0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterScript {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterScript;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterScript(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterScript;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x141078960  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterStagger {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterStagger;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterStagger(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterStagger;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x141078a10  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterSummon {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterSummon;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterSummon(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterSummon;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x141078ac0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x141078b70  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterWard {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterWard;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterWard(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemPotion_CombatMagicCasterWard;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x141078c20  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterArmor {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterArmor;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterArmor(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterArmor;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x141078cd0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterBoundItem;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterBoundItem(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterBoundItem;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x141078d80  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterChameleon {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterChameleon;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterChameleon(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterChameleon;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x141078e30  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterCloak {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterCloak;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterCloak(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterCloak;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x141078ee0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterDisarm {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterDisarm;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterDisarm(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterDisarm;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x141078f90  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterInvisibility;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterInvisibility(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterInvisibility;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x141079040  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterLight {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterLight;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterLight(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterLight;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x1410790f0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterOffensive {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterOffensive;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterOffensive(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterOffensive;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x1410791a0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterParalyze {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterParalyze;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterParalyze(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterParalyze;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x141079250  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterReanimate {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterReanimate;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterReanimate(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterReanimate;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x141079300  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterRestore {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterRestore;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterRestore(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterRestore;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x1410793b0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterScript {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterScript;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterScript(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterScript;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x141079460  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterStagger {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterStagger;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterStagger(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterStagger;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x141079510  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterSummon {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterSummon;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterSummon(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterSummon;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x1410795c0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
// CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>
// virtual slot 10: duplicates the item into thread scrap storage.
// src: RTTI owner from pack.json; allocator state and vtables from the shared symbol map.

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;   // ??_7CombatInventoryItemMagic@@6B@
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;   // ??_7?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterTargetEffect@@@@6B@
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
void CombatInventoryItem_ctor(void* dst, const void* src);
}


struct CombatMagicItem {
    void* vtable;               // +0x00
    uint64_t unk08;             // +0x08
    uint64_t unk10;             // +0x10
    uint64_t unk18;             // +0x18
    uint64_t unk20;             // +0x20
    uint64_t unk28;             // +0x28
    uint64_t unk30;             // +0x30
    void*    field38;           // +0x38
    uint32_t field40;           // +0x40
    uint32_t field44;           // +0x44
    uint32_t field48;           // +0x48
    CombatRange field4c;       // +0x4c
};

void* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(CombatMagicItem* item)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CombatMagicItem* copy = (CombatMagicItem*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CombatMagicItem), 0, false);
    if (copy) {
        CombatInventoryItem_ctor(copy, item);
        copy->vtable = &CombatInventoryItemMagic_vftable;
        copy->field38 = item->field38;
        copy->field40 = item->field40;
        copy->field44 = item->field44;
        copy->field48 = item->field48;
        copy->field4c = item->field4c;
        copy->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;
        return copy;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x141079670  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterWard {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterWard;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterWard(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterWard;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x141079720  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterArmor {
struct InventoryRecord;
struct InventoryExtraData;
struct MagicItem;
struct MemoryManager;

struct CombatInventoryItem {
    const void* dispatch;
    int32_t references;
    InventoryRecord* item;
    InventoryExtraData* extraData;
    uint32_t count;
    float score;
    BGSEquipSlot* selectedTarget;
    uint32_t state;
};


struct ArmorStaffItem {
    CombatInventoryItem base;
    MagicItem* effect;
    uint32_t category;
    uint32_t castingState;
    uint32_t effectState;
    CombatRange use;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* CombatInventoryItemMagic_vftable[];
extern const void* CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterArmor[];

void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
CombatInventoryItem* CombatInventoryItem_ctor(CombatInventoryItem*, const CombatInventoryItem*);

ArmorStaffItem* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterArmor(const ArmorStaffItem* source)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ArmorStaffItem* item = static_cast<ArmorStaffItem*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ArmorStaffItem), 0, false));
    if (item) {
        CombatInventoryItem_ctor(&item->base, &source->base);
        item->base.dispatch = CombatInventoryItemMagic_vftable;
        item->effect = source->effect;
        item->category = source->category;
        item->castingState = source->castingState;
        item->effectState = source->effectState;
        item->use = source->use;
        item->base.dispatch = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterArmor;
        return item;
    }
    return nullptr;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x1410797d0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterBoundItem;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterBoundItem(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterBoundItem;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x141079880  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterChameleon {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterChameleon;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterChameleon(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterChameleon;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x141079930  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterCloak {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterCloak;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterCloak(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterCloak;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x1410799e0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterDisarm {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterDisarm;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterDisarm(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterDisarm;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x141079a90  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterInvisibility;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterInvisibility(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterInvisibility;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x141079b40  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterLight {
// A combat inventory magic item specialized to a staff and a light caster; only the
// fields the copy constructor touches.  src: RTTI (class key, virtual slot 10)
struct CombatInventoryItemMagicT_StaffLight
{
    void* vtable;                     // 0x00
    unsigned char subobject08[0x30];  // 0x08
    void* field38;                    // 0x38
    uint32_t field40;                 // 0x40
    uint32_t field44;                 // 0x44
    uint32_t field48;                 // 0x48
    uint32_t tail[2];                 // 0x4c

    CombatInventoryItemMagicT_StaffLight* Clone() const;
};

extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" unsigned char CombatInventoryItemMagic_vftable[];  // src: RTTI - CombatInventoryItemMagic vtable
extern "C" unsigned char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterLight[];  // src: RTTI - the derived vtable
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);
extern "C" void CombatInventoryItem_ctor(void* object, const void* source);

// Allocates a block from the engine heap (the debug check reports an unexpected
// heap state first).  src: reasoned name
inline void* AllocBlock(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

// Copy-constructs a new item in a heap block and returns it.
// src: RTTI (class key, virtual slot 10)
CombatInventoryItemMagicT_StaffLight* CombatInventoryItemMagicT_StaffLight::Clone() const
{
    CombatInventoryItemMagicT_StaffLight* copy =
        (CombatInventoryItemMagicT_StaffLight*)AllocBlock(sizeof(*this));
    if (copy)
    {
        CombatInventoryItem_ctor(copy, this);
        copy->vtable = CombatInventoryItemMagic_vftable;
        copy->field38 = this->field38;
        copy->field40 = this->field40;
        copy->field44 = this->field44;
        copy->field48 = this->field48;
        memcpy(copy->tail, this->tail, sizeof(copy->tail));
        copy->vtable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterLight;
        return copy;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x141079bf0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterOffensive {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterOffensive(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x141079ca0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterParalyze {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterParalyze(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x141079d50  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterReanimate {
extern char CombatInventoryItemMagic_vftable[];
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterReanimate[];
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(void* state, uint32_t* flag);
extern void* MemoryManager_Allocate(void* state, uint32_t size, uint32_t align, uint32_t flags);
extern void CombatInventoryItem_ctor(void* self, const void* source);


struct CombatInventoryItemMagic {
    void* vtable;
    uint8_t reserved08[0x30];
    uint64_t pEffect;
    uint32_t fDuration;
    uint32_t fMagnitude;
    uint32_t fCost;
    CombatRange field4C;
};

// Returns a copy of this object in a freshly allocated block of the same size.
CombatInventoryItemMagic* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterReanimate(CombatInventoryItemMagic* self) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    CombatInventoryItemMagic* copy =
        static_cast<CombatInventoryItemMagic*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x58, 0, 0));
    if (copy != nullptr) {
        CombatInventoryItem_ctor(copy, self);
        copy->vtable = CombatInventoryItemMagic_vftable;
        copy->pEffect = self->pEffect;
        copy->fDuration = self->fDuration;
        copy->fMagnitude = self->fMagnitude;
        copy->fCost = self->fCost;
        copy->field4C = self->field4C;
        copy->vtable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterReanimate;
        return copy;
    }
    return copy;
}
}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x141079e00  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterRestore {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterRestore;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterRestore(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterRestore;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x141079eb0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterScript {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterScript;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterScript(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterScript;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x141079f60  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterStagger {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterStagger;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterStagger(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterStagger;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x14107a010  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterSummon {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterSummon;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterSummon(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterSummon;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x14107a0c0  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterTargetEffect;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterTargetEffect;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x14107a170  game/ai/combat/CombatInventoryItem.h:444
namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterWard {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagic_vftable;
extern char CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterWard;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void CombatInventoryItem_ctor(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterWard(const CopiedObject* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CopiedObject* object = static_cast<CopiedObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (object) {
        CombatInventoryItem_ctor(object, source);
        object->vtable = &CombatInventoryItemMagic_vftable;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterWard;
        return object;
    }
    return 0;
}

}   // namespace ns_CombatInventoryItemMagicT_Clone_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x14107a240  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterArmor {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterArmor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x14107a290  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterBoundItem {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterBoundItem(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x14107a2e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterChameleon {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterChameleon(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x14107a330  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterCloak {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterCloak(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x14107a380  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterDisarm {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterDisarm(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x14107a3d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterInvisibility {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterInvisibility(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x14107a420  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterLight {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterLight(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterLight(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x14107a470  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterOffensive {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterOffensive(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x14107a4c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterParalyze {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterParalyze(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x14107a510  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterReanimate {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterReanimate(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x14107a560  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterRestore {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterRestore(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x14107a5b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterScript {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterScript(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterScript(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x14107a600  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterStagger {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterStagger(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x14107a650  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterSummon {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterSummon(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x14107a6a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatMagicCaster_2(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatMagicCaster_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x14107a6f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterWard {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterWard(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemMagic_CombatMagicCasterWard(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x14107a740  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterArmor {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor_CombatMagicCaster_2(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterArmor_CombatMagicCaster_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x14107a790  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterBoundItem {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterBoundItem(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x14107a7e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterChameleon {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterChameleon(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x14107a830  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterCloak {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterCloak(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x14107a880  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterDisarm {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterDisarm(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x14107a8d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterInvisibility {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterInvisibility(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x14107a920  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterLight {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterLight(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterLight(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x14107a970  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterOffensive {
struct MemoryManager;
struct OffensivePotionItem;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
OffensivePotionItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive(void* storage);

inline void* AllocateCombatItem(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

OffensivePotionItem* BSTDerivedCreator_Create_CombatInventoryItemPotion()
{
    const size_t itemSize = 0x58;
    void* storage = AllocateCombatItem(itemSize);
    return storage ? CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterOffensive(storage) : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x14107a9c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterParalyze {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterParalyze(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x14107aa10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterReanimate {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterReanimate(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x14107aa60  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterRestore {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterRestore(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x14107aab0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterScript {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterScript(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterScript(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x14107ab00  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterStagger {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterStagger(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x14107ab50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterSummon {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterSummon(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x14107aba0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x14107abf0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterWard {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterWard(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemPotion_CombatMagicCasterWard(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x14107ac40  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterArmor {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterArmor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x14107ac90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterBoundItem {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterBoundItem(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x14107ace0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterChameleon {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterChameleon(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x14107ad30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterCloak {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterCloak(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x14107ad80  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterDisarm {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterDisarm(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x14107add0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterInvisibility {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterInvisibility(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x14107ae20  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterLight {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterLight(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterLight(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x14107ae70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterOffensive {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x14107aec0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterParalyze {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x14107af10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterReanimate {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x14107af60  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterRestore {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x14107afb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterScript {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterScript(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterScript(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x14107b000  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterStagger {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x14107b050  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterSummon {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x14107b0a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x14107b0f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterWard {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterWard_CombatMagicCaster_2(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterWard_CombatMagicCaster_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x14107b140  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterArmor {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x14107b190  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterBoundItem {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x14107b1e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterChameleon {
struct MemoryManager;
struct MenuInstance;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
MenuInstance* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon(void* storage);

MenuInstance* BSTDerivedCreator_Create_CombatInventoryItemStaff()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    return storage ? CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon(storage) : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x14107b230  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterCloak {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x14107b280  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterDisarm {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x14107b2d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterInvisibility {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x14107b320  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterLight {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterLight(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterLight(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x14107b370  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterOffensive {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x14107b3c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterParalyze {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x14107b410  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterReanimate {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x14107b460  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterRestore {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore_CombatMagicCaster_2(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore_CombatMagicCaster_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x14107b4b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterScript {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterScript(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterScript(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x14107b500  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterStagger {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x14107b550  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterSummon {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x14107b5a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x14107b5f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterWard {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterWard;




void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterWard(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
    if (memory) {
        return CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterWard(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x14107b640  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterArmor_CombatObjectBase_Create {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCasterArmor_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        script = NULL;
        vftable = CombatMagicCasterArmor_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_CombatMagicCasterArmor_CombatObjectBase_Create();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript* Creator::BSTDerivedCreator_CombatMagicCasterArmor_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterArmor_CombatObjectBase_Create

// @f4 0x14107b6b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterBoundItem_CombatObjectBase_Create {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCasterBoundItem_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        script = NULL;
        vftable = CombatMagicCasterBoundItem_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_CombatMagicCasterBoundItem_CombatObjectBase_Create();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript* Creator::BSTDerivedCreator_CombatMagicCasterBoundItem_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterBoundItem_CombatObjectBase_Create

// @f4 0x14107b720  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterChameleon_CombatObjectBase_Create {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCasterChameleon_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        script = NULL;
        vftable = CombatMagicCasterChameleon_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_CombatMagicCasterChameleon_CombatObjectBase_Create();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript* Creator::BSTDerivedCreator_CombatMagicCasterChameleon_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterChameleon_CombatObjectBase_Create

// @f4 0x14107b790  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterCloak_CombatObjectBase_Create {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCasterCloak_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        script = NULL;
        vftable = CombatMagicCasterCloak_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_CombatMagicCasterCloak_CombatObjectBase_Create();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript* Creator::BSTDerivedCreator_CombatMagicCasterCloak_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterCloak_CombatObjectBase_Create

// @f4 0x14107b800  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterDisarm_CombatObjectBase_Create {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCasterDisarm_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        script = NULL;
        vftable = CombatMagicCasterDisarm_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_CombatMagicCasterDisarm_CombatObjectBase_Create();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript* Creator::BSTDerivedCreator_CombatMagicCasterDisarm_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterDisarm_CombatObjectBase_Create

// @f4 0x14107b870  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterInvisibility_CombatObjectBase_Create {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCasterInvisibility_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        script = NULL;
        vftable = CombatMagicCasterInvisibility_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_CombatMagicCasterInvisibility_CombatObjectBase_Create();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript* Creator::BSTDerivedCreator_CombatMagicCasterInvisibility_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterInvisibility_CombatObjectBase_Create

// @f4 0x14107b8e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterLight_CombatObjectBase_Create {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCasterLight_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        script = NULL;
        vftable = CombatMagicCasterLight_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_CombatMagicCasterLight_CombatObjectBase_Create();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript* Creator::BSTDerivedCreator_CombatMagicCasterLight_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterLight_CombatObjectBase_Create

// @f4 0x14107b950  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterOffensive_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatFormObject : public CombatObjectBase {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatInventoryItemMagic;
class MagicItem;
class CombatMagicCaster : public CombatFormObject {
    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
public:
    CombatMagicCaster() {}
};

struct AITimer {
    float fStartTime, fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};
class CombatMagicCasterOffensive : public CombatMagicCaster {
    AITimer CastTimer, WaitTimer;
public:
    virtual ~CombatMagicCasterOffensive();
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x14107b950
CombatObjectBase* BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CombatMagicCasterOffensive), 0, false);
    return new (storage) CombatMagicCasterOffensive;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterOffensive_CombatObjectBase_Create

// @f4 0x14107b9e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterParalyze_CombatObjectBase_Create {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCasterParalyze_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        script = NULL;
        vftable = CombatMagicCasterParalyze_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_CombatMagicCasterParalyze_CombatObjectBase_Create();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript* Creator::BSTDerivedCreator_CombatMagicCasterParalyze_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterParalyze_CombatObjectBase_Create

// @f4 0x14107ba50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterReanimate_CombatObjectBase_Create {
// src: RTTI. BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>, virtual slot 1: creates a new
// reanimate caster (MemoryManager-allocated NiRefObject, counted in the live-object total, fields cleared).

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
extern volatile long NiRefObject_ms_uiObjects;     // NiRefObject live object count
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    uint32_t m_uiRefCount;   // 08
};

// src: RTTI (CombatObjectBase)
class __declspec(novtable) CombatObjectBase : public NiRefObject
{
public:
};

// src: RTTI (CombatMagicCaster)
class CombatInventoryItemMagic;
class MagicItem;
class __declspec(novtable) CombatMagicCaster : public CombatObjectBase
{
public:
    CombatMagicCaster() : spMagicItem_m_pObject(0) {}

    CombatInventoryItemMagic* spMagicItem_m_pObject;    // 10
    MagicItem* pMagic;    // 18
};

// src: RTTI (CombatMagicCasterReanimate)
class CombatMagicCasterReanimate : public CombatMagicCaster
{
public:
    CombatMagicCasterReanimate() {}
    virtual ~CombatMagicCasterReanimate();

    struct Ptr { Ptr() : p(0) {} void* p; } unk20;          // 20
    struct Count { Count() : n(0) {} uint32_t n; } unk28;   // 28
};

class CombatObjectCreator
{
public:
    virtual ~CombatObjectCreator();
    virtual CombatObjectBase* CreateObject() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public CombatObjectCreator
{
public:
    virtual Base* CreateObject();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::CreateObject()
{
    return new Derived;
}

template class BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>;
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterReanimate_CombatObjectBase_Create

// @f4 0x14107bad0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterRestore_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};


// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct AITimeStamp {
    AITimeStamp() : value(-3.402823466e+38f) {}

    float value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatInventoryItemMagic;
class CombatMagicCaster : public CombatObjectBase {
public:
    CombatMagicCaster() : item(0) {}
    virtual ~CombatMagicCaster();

    CombatInventoryItemMagic* item;
};

// A combat magic caster that restores health.  src: RTTI (vtable name); layout src: reasoned
class CombatMagicCasterRestore : public CombatMagicCaster {
public:
    CombatMagicCasterRestore()
    {
    }
    ~CombatMagicCasterRestore();

    uint64_t pMagic;
    AITimeStamp lastCastTime;
    uint8_t unknown24[0xc];
};

// Allocates and constructs a new CombatMagicCasterRestore.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x30, 0, false);  // sizeof(CombatMagicCasterRestore)
    return memory ? new (memory) CombatMagicCasterRestore : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterRestore_CombatObjectBase_Create

// @f4 0x14107bb50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterScript_CombatObjectBase_Create {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCasterScript_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        script = NULL;
        vftable = CombatMagicCasterScript_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_CombatMagicCasterScript_CombatObjectBase_Create();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript* Creator::BSTDerivedCreator_CombatMagicCasterScript_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterScript_CombatObjectBase_Create

// @f4 0x14107bbc0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterStagger_CombatObjectBase_Create {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCasterStagger_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        script = NULL;
        vftable = CombatMagicCasterStagger_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_CombatMagicCasterStagger_CombatObjectBase_Create();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript* Creator::BSTDerivedCreator_CombatMagicCasterStagger_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterStagger_CombatObjectBase_Create

// @f4 0x14107bc30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterSummon_CombatObjectBase_Create {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCasterSummon_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        script = NULL;
        vftable = CombatMagicCasterSummon_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_CombatMagicCasterSummon_CombatObjectBase_Create();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript* Creator::BSTDerivedCreator_CombatMagicCasterSummon_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterSummon_CombatObjectBase_Create

// @f4 0x14107bca0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterTargetEffect_CombatObjectBase_Create {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCasterTargetEffect_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        script = NULL;
        vftable = CombatMagicCasterTargetEffect_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_CombatMagicCasterTargetEffect_CombatObjectBase_Create();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript* Creator::BSTDerivedCreator_CombatMagicCasterTargetEffect_CombatObjectBase_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterTargetEffect_CombatObjectBase_Create

// @f4 0x14107bd10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMagicCasterWard_CombatObjectBase_Create {
void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;

struct AITimer {
    AITimer()
    {
        fStartTime = -3.402823466e+38f;
        fTargetTime = -3.402823466e+38f;
    }

    float fStartTime;
    float fTargetTime;
};

class NiRefObject {
public:
    NiRefObject()
    {
        refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual void Slot0();

    uint32_t refCount;
};

struct CasterTarget {
    CasterTarget()
    {
        value = 0;
    }

    void* value;
};

class CombatMagicCaster : public NiRefObject {
public:
    CombatMagicCaster()
    {
    }

    virtual void DeleteThis();

    CasterTarget target;
};

class CombatMagicCasterWard : public CombatMagicCaster {
public:
    CombatMagicCasterWard()
    {
    }

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, 0);
    }

    virtual void GetObjectType();

    char unknown18[8];
    AITimer range;
};

// Creates a magic caster ward from the pool, or returns null when the allocation fails.
CombatMagicCasterWard* BSTDerivedCreator_CombatMagicCasterWard_CombatObjectBase_Create()
{
    return new CombatMagicCasterWard;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterWard_CombatObjectBase_Create

// @f4 0x14107bd90  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterArmor {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterArmor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterArmor(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterArmor_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x14107be40  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterBoundItem_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterBoundItem(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterBoundItem_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x14107bef0  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterChameleon {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterChameleon_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterChameleon(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterChameleon_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x14107bfa0  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterCloak {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterCloak_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterCloak(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterCloak_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x14107c050  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterDisarm {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterDisarm_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterDisarm(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterDisarm_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x14107c100  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterInvisibility_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterInvisibility(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterInvisibility_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x14107c1b0  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterLight {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterLight_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterLight(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterLight_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x14107c260  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterOffensive {
struct NodePool;

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void* MemoryManager_Allocate(NodePool* pool, int size, int flags, int reserved);
void CombatMagicCasterOffensive_ctor(void* slot, void* object);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterOffensive(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* slot = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, 0);
    if (slot != NULL)
        CombatMagicCasterOffensive_ctor(slot, object);
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x14107c2c0  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterParalyze {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterParalyze_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterParalyze(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterParalyze_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x14107c370  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterReanimate {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct Object;

Object* CombatMagicCasterReanimate_ctor(void* memory, void* source);

// Allocates and constructs a new object from the source; nothing when out of memory.
Object* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterReanimate(void* source)
{
    void* memory = MemoryManager_Allocate(GetMemoryManager(), 0x30, 0, false);
    if (memory)
        return CombatMagicCasterReanimate_ctor(memory, source);
    return nullptr;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x14107c3d0  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterRestore {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterRestore_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterRestore(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterRestore_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x14107c430  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterScript {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterScript_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterScript(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterScript_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x14107c4e0  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterStagger {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterStagger_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterStagger(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterStagger_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x14107c590  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterSummon {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterSummon_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterSummon(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterSummon_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x14107c640  game/ai/combat/CombatInventoryItem.h:443
// The allocator state and the allocator instance used by this factory.
extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char NiRefObject_vftable;   // NiRefObject vftable
extern char CombatMagicCaster_vftable;   // CombatMagicCaster vftable
extern char CombatMagicCasterTargetEffect_vftable;   // CombatMagicCasterTargetEffect vftable
extern long NiRefObject_ms_uiObjects;
void MemoryManager_UpdateInitState(void* a, void* b);
void* MemoryManager_Allocate(void* allocator, unsigned int size, unsigned int flags, unsigned int extra);
}

// The owning inventory item. Its first slot pair is a reference count; the
// virtual at slot 22 yields the caster's magic effect source.
struct MagicItemOwner {
    long refCount;             // 0x08
    int unk0c;                 // 0x0c
    virtual void* slot0() = 0;
    virtual void* slot1() = 0;
    virtual void* slot2() = 0;
    virtual void* slot3() = 0;
    virtual void* slot4() = 0;
    virtual void* slot5() = 0;
    virtual void* slot6() = 0;
    virtual void* slot7() = 0;
    virtual void* slot8() = 0;
    virtual void* slot9() = 0;
    virtual void* slot10() = 0;
    virtual void* slot11() = 0;
    virtual void* slot12() = 0;
    virtual void* slot13() = 0;
    virtual void* slot14() = 0;
    virtual void* slot15() = 0;
    virtual void* slot16() = 0;
    virtual void* slot17() = 0;
    virtual void* slot18() = 0;
    virtual void* slot19() = 0;
    virtual void* slot20() = 0;
    virtual void* slot21() = 0;
    virtual void* GetMagicEffect() = 0;   // vtable slot 22 (0xb0)
};

// CombatMagicCasterTargetEffect instance layout.
struct TargetCaster {
    void* vftable;             // 0x00
    long refCount;             // 0x08
    int unk0c;                 // 0x0c
    MagicItemOwner* volatile owner;  // 0x10
    void* effect;              // 0x18
};

TargetCaster* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(MagicItemOwner* owner) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    TargetCaster* caster = (TargetCaster*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20u, 0u, 0u);
    if (caster) {
        caster->vftable = &NiRefObject_vftable;
        caster->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        caster->vftable = &CombatMagicCaster_vftable;
        caster->owner = owner;
        if (owner)
            _InterlockedIncrement(&owner->refCount);
        caster->effect = caster->owner->GetMagicEffect();
        caster->vftable = &CombatMagicCasterTargetEffect_vftable;
        return caster;
    }
    return 0;
}

// @f4 0x14107c6f0  game/ai/combat/CombatInventoryItem.h:443
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterWard {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void CombatMagicCasterWard_ctor(void* slot, void* object);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterWard(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* slot = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
    if (slot != NULL)
        CombatMagicCasterWard_ctor(slot, object);
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemMagic_CombatMagicCasterWard
