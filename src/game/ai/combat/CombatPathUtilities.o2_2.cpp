// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <type_traits>
#include "BSScrapArray.h"
#include <stdint.h>
#include "shared/BSPathingSolution.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathRefObject.h"
#include "shared/CombatPathRequestMultiGoal.h"
#include "shared/CombatSharedPathT.h"
#include "shared/InstancePool.h"
#include "shared/PoolState.h"
#include "shared/CombatObjectBase.h"
#include "shared/BSPathingRequest.h"
#include "shared/MovementMessage.h"
#include "shared/Point3.h"
#include "NiPoint3.h"
#include "shared/CombatPathT.h"
#include "types/CombatPathingGoalPolicyFollow.h"

// @f4 0x141216160
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_32 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_32(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_32(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_32

// @f4 0x1412161b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_33 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_33(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_33(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_33

// @f4 0x141216200
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_34 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_34(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_34(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_34

// @f4 0x141216250
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_35 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_35(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_35(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_35

// @f4 0x1412162a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_36 {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_36(uint32_t flags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (flags & 1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPathUtilities_36

// @f4 0x1412162f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities

// @f4 0x141216340
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_2 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_2

// @f4 0x141216390
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_3 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_3(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_3

// @f4 0x1412163e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_4 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_4(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_4(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_4

// @f4 0x141216430
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_5 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_5(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_5(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_5

// @f4 0x141216480
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x1412164d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestHover {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestHover(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestHover(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141216520
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestLanding {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestLanding(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestLanding(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141216570
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_6 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_6(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_6(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_6

// @f4 0x1412165c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_7 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_7(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_7(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_7

// @f4 0x141216610
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x141216660
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x1412166b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_8 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_8(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_8(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_8

// @f4 0x141216700
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_9 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_9(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_9(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_9

// @f4 0x141216750
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_10 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_10(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_10(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_10

// @f4 0x1412167a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x1412167f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_11 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_11(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_11(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_11

// @f4 0x141216840
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_12 {
// The factory manager's lazy-initialization state and its instance storage.
// src: RTTI (AutoRegisterFactory<...> vftable and the IBSTCreator<CombatObjectBase> base)
extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* creator, int flags);
}

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase> vftable)
template <class T>
struct IBSTCreator {
    virtual T* Create() = 0;

    IBSTCreator(unsigned char registerFlags);
};

// Installs the creator vftable and, when bit 0 of the flags is set, registers
// this creator with the lazily initialized factory manager.
template <class T>
IBSTCreator<T>::IBSTCreator(unsigned char registerFlags)
{
    if (registerFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

template struct IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathUtilities_12

// @f4 0x141216890
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities

// @f4 0x1412168e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_2 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_2

// @f4 0x141216930
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_3 {
struct MemoryManager;
struct CreatorMethods;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const CreatorMethods IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct CombatObjectCreator
{
    const CreatorMethods* methods;
};

CombatObjectCreator* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_3(CombatObjectCreator* creator, uint32_t flags)
{
    creator->methods = &IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_3

// @f4 0x141216980
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_4 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_4(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_4(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_4

// @f4 0x1412169d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141216a20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestFlyingAttack {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestFlyingAttack(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestFlyingAttack(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141216a70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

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

// Creator base for CombatObjectBase factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterFactory_scalar_deleting_dtor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141216ac0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestLanding {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestLanding(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestLanding(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestLanding

// @f4 0x141216b10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_5 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_5(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_5(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_5

// @f4 0x141216b60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_6 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_6(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_6(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_6

// @f4 0x141216bb0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestOrbit {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestOrbit(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestOrbit(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x141216c00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestRotatePath {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestRotatePath(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestRotatePath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141216c50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_7 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_7(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_7(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_7

// @f4 0x141216ca0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_8 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_8(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_8(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_8

// @f4 0x141216cf0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_9 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_9(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_9(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_9

// @f4 0x141216d40
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestStraightPath {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestStraightPath(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestStraightPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x141216d90
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_10 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_10(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_10(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_10

// @f4 0x141216de0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_11 {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_11(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_11(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathUtilities_11

// @f4 0x141216e30
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141216e80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat

// @f4 0x141216ed0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatApproachTargetPathController {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
    }
};

template class IBSTCreator<CombatObjectBase>;

IBSTCreator<CombatObjectBase>* AutoRegisterFactory_scalar_deleting_dtor_CombatApproachTargetPathController(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
    {
        IBSTCreator<CombatObjectBase>::operator delete(creator);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatApproachTargetPathController

// @f4 0x141216f20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatFollowTargetPathController {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatFollowTargetPathController(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatFollowTargetPathController(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatFollowTargetPathController

// @f4 0x141216f70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingTweener {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathingTweener(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathingTweener(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingTweener

// @f4 0x141216fc0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFollow {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFollow(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFollow(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFollow

// @f4 0x141217010
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat

// @f4 0x141217060
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_CombatPathMovementMessageEvent {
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

	void* AutoRegisterPathing_scalar_deleting_dtor_CombatPathMovementMessageEvent(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_dtor_CombatPathMovementMessageEvent(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_CombatPathMovementMessageEvent

// @f4 0x1412170b0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFollow {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFollow(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFollow(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFollow

// @f4 0x141217100
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat

// @f4 0x141217150
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathMovementMessageEvent {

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
//   BSTDerivedCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent>, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_CombatPathMovementMessageEvent_CombatPathTeleportEvent_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathMovementMessageEvent

// @f4 0x1412171a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard_CombatPathDestinationFollowActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities

// @f4 0x1412171f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2 {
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

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatPathingGoalPolicyRetreat(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2

// @f4 0x141217240
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3

// @f4 0x141217290
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4

// @f4 0x1412172e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5

// @f4 0x141217330
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141217380
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x1412173d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141217420
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6

// @f4 0x141217470
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7

// @f4 0x1412174c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x141217510
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141217560
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8

// @f4 0x1412175b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9

// @f4 0x141217600
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10

// @f4 0x141217650
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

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

// Creator base for combat object factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x1412176a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11

// @f4 0x1412176f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRefs;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12

// @f4 0x141217740
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities

// @f4 0x141217790
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2

// @f4 0x1412177e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3

// @f4 0x141217830
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4

// @f4 0x141217880
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_5

// @f4 0x1412178d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestFlyingAttack;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141217920
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestHover;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x141217970
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x1412179c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_6

// @f4 0x141217a10
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_7

// @f4 0x141217a60
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
extern const unsigned char IBSTCreator_CombatObjectBase_vftable[]; // IBSTCreator<CombatObjectBase>::`vftable'  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];       // MemoryManager::Instance cbuffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;              // MemoryManager::Instance init fence  // src: PDB 1.10.155

void MemoryManager_UpdateInitState(void *cbuffer, unsigned *initFence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155

// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestOrbit,CombatPathDestinationLocation>,CombatObjectBase>::`scalar deleting destructor'  // src: PDB 1.10.155
void *BSTDerivedCreator_scalar_deleting_dtor_CombatPathRequestOrbit(void *thisPtr, int shouldDeallocate)
{
    *(const void **)thisPtr = IBSTCreator_CombatObjectBase_vftable;
    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x141217ab0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141217b00
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_8

// @f4 0x141217b50
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_9

// @f4 0x141217ba0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_10

// @f4 0x141217bf0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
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

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x141217c40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_11

// @f4 0x141217c90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_12 {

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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_12

// @f4 0x141217ce0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard_CombatPathDestinationFollowActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x141217d30
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_2 {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_2

// @f4 0x141217d80
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141217dd0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathUtilities {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathUtilities

// @f4 0x141217e20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);


// Exact game template name so the automatic vptr store relocates to
// ??_7?$IBSTCreator@VCombatObjectBase@@@@6B@ (Q6 exception: RTTI-bound name).
template <class T>
struct IBSTCreator {
    IBSTCreator(int flags) throw() {
        __assume(this != 0);
        if (flags & 1) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
        }
    }
    virtual void Undefined();
};

IBSTCreator<CombatObjectBase>* BSTDerivedCreator_scalar_deleting_dtor_CombatPathDestinationRef(IBSTCreator<CombatObjectBase>* self, int flags)
{
    __assume(self != 0);
    return new (self) IBSTCreator<CombatObjectBase>(flags);
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141217e70
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141217ec0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestHover {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141217f10
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141217f60
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_3 {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_3

// @f4 0x141217fb0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_4 {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_4

// @f4 0x141218000
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x141218050
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x1412180a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_5 {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_5

// @f4 0x1412180f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_6 {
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

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatPathRequestStandard(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatPathRequestStandard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_6

// @f4 0x141218140
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141218190
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x1412181e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_7 {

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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_7

// @f4 0x141218230
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_8 {
// Scalar deleting destructor of the creator that builds
// CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs> objects: resets the
// vtable to the IBSTCreator<CombatObjectBase> base and frees the block when bit 0 of the flags is set.


// Creator interface of a factory.  src: RTTI
template <class T>
struct IBSTCreator {
    const void* const* vtable;
};

// IBSTCreator<CombatObjectBase> vtable.
extern const void* IBSTCreator_CombatObjectBase_vftable[];

class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// src: RTTI (vtable slot 0 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal,
// CombatPathDestinationRefs>, CombatObjectBase>)
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(
    IBSTCreator<CombatObjectBase>* creator, unsigned int flags)
{
    creator->vtable = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_8

// @f4 0x141218280
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard_CombatPathDestinationFollowActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x1412182d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat

// @f4 0x141218320
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141218370
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlight {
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

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatPathRequestFlight_CombatPathDestinationLocation(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatPathRequestFlight_CombatPathDestinationLocation(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlight

// @f4 0x1412183c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141218410
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlyingAttack {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141218460
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x1412184b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestLanding {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestLanding

// @f4 0x141218500
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {

template <class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() throw() {}
};

class CombatPathCreator : public IBSTCreator<CombatObjectBase>
{
public:
    CombatPathCreator* BSTDerivedCreator_scalar_deleting_dtor_CombatPathRequestMultiGoal(uint32_t flags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CombatPathCreator* CombatPathCreator::BSTDerivedCreator_scalar_deleting_dtor_CombatPathRequestMultiGoal(uint32_t flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141218550
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x1412185a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestOrbit {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x1412185f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestRotatePath {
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

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatPathRequestRotatePath(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatPathRequestRotatePath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141218640
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141218690
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x1412186e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141218730
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStraightPath {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x141218780
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_9 {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_9

// @f4 0x1412187d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_10 {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_10

// @f4 0x141218820
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow {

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
//   BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141218870
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat {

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
//   BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat

// @f4 0x1412188c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatApproachTargetPathController {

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
//   BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatApproachTargetPathController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatApproachTargetPathController

// @f4 0x141218910
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatFollowTargetPathController {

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
//   BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatFollowTargetPathController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatFollowTargetPathController

// @f4 0x141218960
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingTweener {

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
//   BSTDerivedCreator<CombatPathingTweener, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathingTweener_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingTweener

// @f4 0x1412189b0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
struct MemoryManager;
struct Component;

struct Owner
{
    uint8_t unk00[0x1d0];
    uint8_t component[1];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);
void CombatPathingGoalPolicyFollow_dtor(void* component);
void CombatNavmeshSearch_dtor(Owner* owner);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Scalar deleting destructor: tears down the component and base, then frees the object when bit 0 of flags is set.
Owner* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFollow(Owner* owner, uint32_t flags)
{
    CombatPathingGoalPolicyFollow_dtor(owner->component);
    CombatNavmeshSearch_dtor(owner);
    if (flags & 1)
    {
        FreeMemory(owner);
    }
    return owner;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x141218a20
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard {
void CombatPathingGoalPolicyFollow_dtor(void* subobject);
void CombatNavmeshSearch_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI CombatNavmeshSearchTOfCombatPathingGoalPolicyFollow; REASONED; destroys the object and conditionally releases its storage.
void* DeleteCombatNavmeshSearchTOfCombatPathingGoalPolicyFollow(void* object, uint32_t flags) {
    CombatPathingGoalPolicyFollow_dtor(static_cast<unsigned char*>(object) + 0x1d0);
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard

// @f4 0x141218a90
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFollow {
void CombatPathingGoalPolicyFollow_dtor(void* subobject);
void CombatNavmeshSearch_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI CombatNavmeshSearchTunnelOfCombatPathingGoalPolicyFollow; REASONED; destroys the object and conditionally releases its storage.
void* DeleteCombatNavmeshSearchTunnelOfCombatPathingGoalPolicyFollow(void* object, uint32_t flags) {
    CombatPathingGoalPolicyFollow_dtor(static_cast<unsigned char*>(object) + 0x1d0);
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFollow

// @f4 0x141218b00
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFollow {
extern "C" void CombatRayCastPath_dtor(void* self);
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void CombatPathBuilder_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x80];
    uint8_t unk80[0x150];
};

extern "C" Cls* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFollow(Cls* self, uint32_t flags)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x1D0;
    int edi = 1;
    do {
        rbx -= 0x88;
        CombatRayCastPath_dtor(rbx);
        --edi;
    } while (edi >= 0);
    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 0x80);
    CombatPathBuilder_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFollow

// @f4 0x141218bb0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathUtilities {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathUtilities(Obj* self, int flag)
{
    CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathUtilities

// @f4 0x141218c10
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_84[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_85[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationActor* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationActor* CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_84;
    path->destinationVtable = CombatPathT_vftable_85;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141218cb0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathUtilities {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathFlightLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathFlightLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathFlightLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathFlightLocation* CombatPathFlightLocation_ScalarDeletingDestructor(CombatPathFlightLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathUtilities

// @f4 0x141218d40
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_76[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_77[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef* CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_76;
    path->destinationVtable = CombatPathT_vftable_77;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141218de0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestFlyingAttack_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestFlyingAttack_DestinationNone* CombatPathT_SharedPathT_CoveredPath_RequestFlyingAttack_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141218e70
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestHover_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestHover_DestinationNone* path);
void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(void* request);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestHover_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestHover_DestinationNone* CombatPathT_SharedPathT_CoveredPath_RequestHover_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestHover_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141218f10
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestLanding_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestLanding_DestinationLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestLanding_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestLanding_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestLanding_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestLanding_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141218fa0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x141219000
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_2(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_2

// @f4 0x141219060
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x1412190f0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141219180
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_3 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_51[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_52[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_51;
    path->destinationVtable = CombatPathT_vftable_52;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_3

// @f4 0x141219220
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_4 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_4

// @f4 0x1412192b0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_43[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_44[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_43;
    path->destinationVtable = CombatPathT_vftable_44;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141219350
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x1412193e0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_5 {
struct CombatPath;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(CombatPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CombatPath* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_3(CombatPath* path, uint32_t flags)
{
    CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(path);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, path, false);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_5

// @f4 0x141219440
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_6 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_4(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_6

// @f4 0x1412194a0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141219500
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_82[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_83[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_82;
    path->destinationVtable = CombatPathT_vftable_83;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x1412195a0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation* CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141219630
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_74[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_75[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_74;
    path->destinationVtable = CombatPathT_vftable_75;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x1412196d0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone* CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141219760
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestHover {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestHover_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestHover_DestinationNone* path);
void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(void* request);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestHover_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestHover_DestinationNone* CombatPathT_SharedPathT_Path_RequestHover_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestHover_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x141219800
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestLanding[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation* CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestLanding;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x141219890
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x1412198f0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141219950
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestOrbit[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation* CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestOrbit;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x1412199e0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation* CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141219a70
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_49[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_50[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_49;
    path->destinationVtable = CombatPathT_vftable_50;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141219b10
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation* CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141219ba0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_41[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_42[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_41;
    path->destinationVtable = CombatPathT_vftable_42;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141219c40
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
struct StraightCombatPath;
struct CombatPathingRequest;
struct MemoryManager;

struct PathRequestDispatch
{
    void (*destroy)(CombatPathingRequest*, unsigned);
};

struct CombatPathingRequest
{
    PathRequestDispatch* dispatch;
    long uiRefCount;

    void Release()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            dispatch->destroy(this, 1);
    }
};

extern void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatPath_Fail(StraightCombatPath* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(StraightCombatPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct StraightCombatPath
{
    void** dispatch;
    uint64_t pathData08;
    uint32_t actorHandle;
    uint32_t state;
    uint64_t pathData18;
    float lastUpdateTime;
    uint32_t pathData24;
    uint64_t pathData28;
    void* listeners;
    uint32_t flags;
    uint32_t pathData3c;
    uint64_t pathData40;
    uint64_t pathData48;
    uint64_t pathData50;
    uint64_t pathData58;
    uint64_t pathData60;
    uint64_t pathData68;
    uint64_t pathData70;
    uint64_t pathData78;
    uint64_t pathData80;
    uint64_t pathData88;
    uint64_t pathData90;
    CombatPathingRequest* request;

    StraightCombatPath* CombatPathT_scalar_deleting_dtor_CombatPathRequestStraightPath(unsigned deleteFlags);
};

StraightCombatPath* StraightCombatPath::CombatPathT_scalar_deleting_dtor_CombatPathRequestStraightPath(unsigned deleteFlags)
{
    dispatch = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;
    if (state - 1 <= 3)
        CombatPath_Fail(this);

    if (request)
        request->Release();
    CombatSharedPathT_CombatPath_dtor_CombatPath(this);

    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x141219cd0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_7 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_5(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_7

// @f4 0x141219d30
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_8 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_6(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_8

// @f4 0x141219d90
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x40];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const CombatPathT_vftable_88[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0x78)
extern const void* const CombatPathT_vftable_89[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);
void CombatPathingGoalPolicyFollow_dtor(void* request);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_88;
    path->destinationVtable = CombatPathT_vftable_89;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFollow_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141219e40
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct MemoryManager;

struct CombatPathingRequest
{
    virtual void Destroy(uint32_t flags);
    volatile long references;
};

struct FlightRequest
{
    const void* dispatch;
    uint8_t requestState[0x38];
    CombatPathingRequest* destination;
};

struct FlightCombatPath
{
    const void* dispatch;
    uint64_t pathData;
    uint32_t actorHandle;
    uint32_t state;
    uint8_t coveredPathState[0x60];
    FlightRequest request;
};

extern const void* CombatPathT_vftable_80[];
extern const void* CombatPathT_vftable_81[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatPath_Fail(FlightCombatPath* path);
void CombatCoveredPath_dtor(FlightCombatPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

FlightCombatPath* CombatPathT_scalar_deleting_dtor_CombatPathRequestFlight(FlightCombatPath* path, uint32_t deletionFlags)
{
    path->dispatch = CombatPathT_vftable_80;
    path->request.dispatch = CombatPathT_vftable_81;
    if (path->state - 1u <= 3u)
        CombatPath_Fail(path);

    CombatPathingRequest* destination = path->request.destination;
    if (destination && !_InterlockedDecrement(&destination->references))
        destination->Destroy(1);

    CombatCoveredPath_dtor(path);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, path, false);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141219ee0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestFlight_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestFlight_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestFlight_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestFlight_DestinationLocation* CombatPathT_CoveredPath_RequestFlight_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestFlight_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141219f70
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_CoveredPath_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_72[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x78)
extern const void* const CombatPathT_vftable_73[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestFlight_DestinationRef* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestFlight_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestFlight_DestinationRef* CombatPathT_CoveredPath_RequestFlight_DestinationRef_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestFlight_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_72;
    path->destinationVtable = CombatPathT_vftable_73;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121a010
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestFlyingAttack {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone* CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x14121a0a0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestHover_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestHover_DestinationNone* path);
void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(void* request);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestHover_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestHover_DestinationNone* CombatPathT_CoveredPath_RequestHover_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestHover_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14121a140
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestLanding {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestLanding_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestLanding_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestLanding_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestLanding_DestinationLocation* CombatPathT_CoveredPath_RequestLanding_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestLanding_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x14121a1d0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14121a230
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121a290
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestOrbit {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestOrbit_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestOrbit_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestOrbit_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestOrbit_DestinationLocation* CombatPathT_CoveredPath_RequestOrbit_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestOrbit_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x14121a320
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestRotatePath {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation* CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14121a3b0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_47[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x78)
extern const void* const CombatPathT_vftable_48[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestStandard_DestinationActor* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestStandard_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestStandard_DestinationActor* CombatPathT_CoveredPath_RequestStandard_DestinationActor_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestStandard_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_47;
    path->destinationVtable = CombatPathT_vftable_48;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121a450
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestStandard_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestStandard_DestinationLocation* CombatPathT_CoveredPath_RequestStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121a4e0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_39[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x78)
extern const void* const CombatPathT_vftable_40[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestStandard_DestinationRef* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestStandard_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestStandard_DestinationRef* CombatPathT_CoveredPath_RequestStandard_DestinationRef_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestStandard_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_39;
    path->destinationVtable = CombatPathT_vftable_40;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121a580
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestStraightPath {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation* CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14121a610
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14121a670
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121a6d0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x40];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const CombatPathT_vftable_86[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_87[];
void CombatPath_Fail(CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);
void CombatPathingGoalPolicyFollow_dtor(void* request);
void CombatPath_dtor(CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_86;
    path->destinationVtable = CombatPathT_vftable_87;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFollow_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121a780
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestFlight_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_78[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_79[];
void CombatPath_Fail(CombatPathT_Path_RequestFlight_DestinationActor* path);
void CombatPath_dtor(CombatPathT_Path_RequestFlight_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestFlight_DestinationActor* CombatPathT_Path_RequestFlight_DestinationActor_ScalarDeletingDestructor(CombatPathT_Path_RequestFlight_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_78;
    path->destinationVtable = CombatPathT_vftable_79;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121a820
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestFlight_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_Path_RequestFlight_DestinationLocation* path);
void CombatPath_dtor(CombatPathT_Path_RequestFlight_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestFlight_DestinationLocation* CombatPathT_Path_RequestFlight_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestFlight_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121a8b0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_Path_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_70[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_71[];
void CombatPath_Fail(CombatPathT_Path_RequestFlight_DestinationRef* path);
void CombatPath_dtor(CombatPathT_Path_RequestFlight_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestFlight_DestinationRef* CombatPathT_Path_RequestFlight_DestinationRef_ScalarDeletingDestructor(CombatPathT_Path_RequestFlight_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_70;
    path->destinationVtable = CombatPathT_vftable_71;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121a950
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_Path_RequestFlyingAttack_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone[];
void CombatPath_Fail(CombatPathT_Path_RequestFlyingAttack_DestinationNone* path);
void CombatPath_dtor(CombatPathT_Path_RequestFlyingAttack_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestFlyingAttack_DestinationNone* CombatPathT_Path_RequestFlyingAttack_DestinationNone_ScalarDeletingDestructor(CombatPathT_Path_RequestFlyingAttack_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14121a9e0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {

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

// Intrusively counted object deleted through its first virtual (the deleting destructor).
class CombatPathingRequest
{
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;  // 0x08
};

// Counted pointer released on destruction.
struct RefPointer
{
    ~RefPointer()
    {
        CombatPathingRequest* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->DeleteThis(1);
    }

    CombatPathingRequest* object;
};

struct PathSmoother;

void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(PathSmoother* smoother) throw();

// Path smoothing state torn down by its own routine.
struct PathSmoother
{
    ~PathSmoother() { BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(this); }

    uint8_t data[0x10];
};

// Base combat path; its teardown runs out of line.  src: RTTI
class CombatPath
{
public:
    virtual void Update();

    uint8_t pad08[0xc];
    uint32_t state;  // 0x14
    uint8_t pad18[0x28];
};

void CombatPath_Fail(CombatPath* path) throw();
void CombatPath_dtor(CombatPath* path) throw();

class CombatPathRequestHover;

// Combat path specialised by request and destination type; cancels a running request on destruction.  src: RTTI
template <class Base, class Request, class Destination>
class CombatPathT : public Base
{
public:
    virtual ~CombatPathT()
    {
        if (this->state >= 1 && this->state <= 4)
            CombatPath_Fail(this);
    }

    RefPointer target;      // 0x40
    PathSmoother smoother;  // 0x48
};

// Hover path with no destination.
class HoverPath : public CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>
{
public:
    HoverPath* CombatPathT_scalar_deleting_dtor_CombatPathRequestHover(uint32_t flags);
};

// Deleting destructor: tears the path down to its base and frees it when asked to.
HoverPath* HoverPath::CombatPathT_scalar_deleting_dtor_CombatPathRequestHover(uint32_t flags)
{
    this->CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::~CombatPathT();
    CombatPath_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14121aa80
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestLanding_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_Path_RequestLanding_DestinationLocation* path);
void CombatPath_dtor(CombatPathT_Path_RequestLanding_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestLanding_DestinationLocation* CombatPathT_Path_RequestLanding_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestLanding_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14121ab10
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestMultiGoal {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestMultiGoal(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestMultiGoal

// @f4 0x14121ab70
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121abd0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestOrbit_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_Path_RequestOrbit_DestinationLocation* path);
void CombatPath_dtor(CombatPathT_Path_RequestOrbit_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestOrbit_DestinationLocation* CombatPathT_Path_RequestOrbit_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestOrbit_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14121ac60
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestRotatePath {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestRotatePath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_Path_RequestRotatePath_DestinationLocation* path);
void CombatPath_dtor(CombatPathT_Path_RequestRotatePath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestRotatePath_DestinationLocation* CombatPathT_Path_RequestRotatePath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestRotatePath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestRotatePath

// @f4 0x14121acf0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_45[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_46[];
void CombatPath_Fail(CombatPathT_Path_RequestStandard_DestinationActor* path);
void CombatPath_dtor(CombatPathT_Path_RequestStandard_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestStandard_DestinationActor* CombatPathT_Path_RequestStandard_DestinationActor_ScalarDeletingDestructor(CombatPathT_Path_RequestStandard_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_45;
    path->destinationVtable = CombatPathT_vftable_46;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121ad90
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct MemoryManager;

struct CombatPathingRequest
{
    virtual void Destroy(uint32_t flags);
    volatile long references;
};

struct LocationCombatPath
{
    const void* vtable;
    std::aligned_storage<0xc, 4>::type baseState;
    uint32_t status;
    std::aligned_storage<0x28, 8>::type requestState;
    CombatPathingRequest* destination;
};

extern const void* CombatPathT_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatPath_Fail(LocationCombatPath* path);
void CombatPath_dtor(LocationCombatPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

LocationCombatPath* CombatPathT_scalar_deleting_dtor_CombatPathRequestStandard(LocationCombatPath* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
    if (path->status - 1u <= 3u)
        CombatPath_Fail(path);

    CombatPathingRequest* destination = path->destination;
    if (destination && _InterlockedDecrement(&destination->references) == 0)
        destination->Destroy(1);

    CombatPath_dtor(path);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, path, false);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121ae20
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_Path_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_37[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_38[];
void CombatPath_Fail(CombatPathT_Path_RequestStandard_DestinationRef* path);
void CombatPath_dtor(CombatPathT_Path_RequestStandard_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestStandard_DestinationRef* CombatPathT_Path_RequestStandard_DestinationRef_ScalarDeletingDestructor(CombatPathT_Path_RequestStandard_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_37;
    path->destinationVtable = CombatPathT_vftable_38;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121aec0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestStraightPath {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestStraightPath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation[];
void CombatPath_Fail(CombatPathT_Path_RequestStraightPath_DestinationLocation* path);
void CombatPath_dtor(CombatPathT_Path_RequestStraightPath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestStraightPath_DestinationLocation* CombatPathT_Path_RequestStraightPath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestStraightPath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestStraightPath

// @f4 0x14121af50
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14121afb0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
// CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatValueNode
{
public:
    virtual CombatValueNode* CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(unsigned int a_flags);

    void CombatPathT_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();
};

CombatValueNode* CombatValueNode::CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(unsigned int a_flags)
{
    CombatPathT_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121b010
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFollow {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);


struct Object
{
	char pad00[0x168];
	CombatPathingGoalPolicyFollow k168;
};
void CombatPathingGoalPolicyFollow_dtor(void* apThis);
void CombatPathingRequest_dtor(Object* apThis);

Object* CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFollow(Object* apThis, unsigned int auiFlags)
{
	CombatPathingGoalPolicyFollow_dtor(&apThis->k168);
	CombatPathingRequest_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFollow

// @f4 0x14121b080
namespace ns_CombatFollowTargetPathController_scalar_deleting_dtor {
struct CombatFollowTargetPathController;
struct CombatAimController;
struct CombatPathController;

struct CombatFollowTargetPathController
{
    uint8_t pad0[0x10];
    CombatPathController* spNextController; // +0x10
    uint8_t pad18[0x10];
    CombatAimController* spAimController; // +0x28
};

struct CombatAimController
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatPathController
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* CombatObjectBase_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* CombatFollowTargetPathController_scalar_deleting_dtor(CombatFollowTargetPathController* apArg1, int apArg2)
{
    if (apArg1->spAimController != 0)
    {
        CombatAimController* value = apArg1->spAimController;
        long count0 = _InterlockedDecrement((long*)&apArg1->spAimController->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spNextController != 0)
    {
        CombatPathController* value3 = apArg1->spNextController;
        if (_InterlockedDecrement((long*)&apArg1->spNextController->m_uiRefCount) == 0)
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
}   // namespace ns_CombatFollowTargetPathController_scalar_deleting_dtor

// @f4 0x14121b110
namespace ns_CombatPathingTweener_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingTweener_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatPathingTweener_scalar_deleting_dtor

// @f4 0x14121b180  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple3_unsigned_int_float_NiPoint3_BSTArrayHeapAllocator_Add {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


struct Object2
{
    unsigned int m0; // +0x0
    unsigned int m4; // +0x4
    Point3 m8; // +0x8
};

struct Object3
{
    unsigned int m0; // +0x0
    unsigned int m4; // +0x4
    Point3 m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_BSTTuple3_unsigned_int_float_NiPoint3_BSTArrayHeapAllocator_Add(Object* aValue, Object2* apArg1)
{
    StackObj20 tmp;
    unsigned int value = aValue->m8;
    tmp.m8 = aValue;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    unsigned int result = BSTArrayBase_AddUninitialized(&aValue->m10, &tmp, value, 0x14);
    uint64_t index = (uint32_t)result;
    if (result != -1)
    {
        Object3* sub = (Object3*)((uint8_t*)aValue->m0 + index * 20);
        if (sub != 0)
        {
            sub->m0 = apArg1->m0;
            sub->m4 = apArg1->m4;
            sub->m8 = apArg1->m8;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple3_unsigned_int_float_NiPoint3_BSTArrayHeapAllocator_Add

// @f4 0x14121b200  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_CombatPathUtilities {
// The same machine code as BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>::Add(BSTTuple<uint,uint>&) (0x1403890f0); the declarations below are named after that copy's types.

// BSTTuple<uint,uint>
struct BSTTupleUintUint {
    BSTTupleUintUint(const BSTTupleUintUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_CombatPathUtilities(const BSTTupleUintUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintUintArray::BSTArray_Add_CombatPathUtilities(const BSTTupleUintUint& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintUint*>(data)[index]) BSTTupleUintUint(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CombatPathUtilities

// @f4 0x14121b270  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_Add {
// BSTTuple<BGSWorldLocation,float>
struct BSTTupleBGSWorldLocationFloat {
    BSTTupleBGSWorldLocationFloat(const BSTTupleBGSWorldLocationFloat& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint64_t value3;
    uint32_t value4;
};

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSWorldLocationFloat& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSWorldLocationFloatArray::Add(const BSTTupleBGSWorldLocationFloat& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSWorldLocationFloat));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSWorldLocationFloat*>(data)[index]) BSTTupleBGSWorldLocationFloat(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_Add

// @f4 0x14121bd40  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x14121bda0  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard

// @f4 0x14121be00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple3_NiPoint3 {
struct BSTTuple3UintFloatNiPoint3;  // BSTTuple3<uint,float,NiPoint3>

// BSTArray<BSTTuple3<uint,float,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTuple3UintFloatNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTuple3UintFloatNiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(BSTTuple3<uint,float,NiPoint3>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple3_NiPoint3

// @f4 0x14121be40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_BGSWorldLocation {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSWorldLocationFloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_BGSWorldLocation

// @f4 0x14121be80  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_AddUninitialized {
struct BSPathingStart;  // BSPathingStart
class ScrapHeap;

// BSTArray<BSPathingStart, BSScrapArrayAllocator>
struct BSPathingStartArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingStartArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BSPathingStart) */);
}
}   // namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14121bec0  bspathfinding/BSPathingSolution.h:396
extern "C" void* BSPathingLocation_ctor_2(void* self);
extern "C" void BSTArray_Add_BSVirtualPathingNode_112_uchar(void* self, void* a, uint8_t b);

extern "C" void BSPathingSolution_AddVirtualPathingNode_uchar(void* self, void* a, uint8_t b)
{
    uint8_t buf[0x30];
    void* r = BSPathingLocation_ctor_2(buf);
    BSTArray_Add_BSVirtualPathingNode_112_uchar(reinterpret_cast<uint8_t*>(self) + 8, r, b);
}

// @f4 0x14121cd70  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFollow(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFollow(rcx + 280, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121cd80  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121cd90  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121cda0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121cdb0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x14121cdc0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x14121cdd0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x14121cde0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14121cdf0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 288, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121ce00  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x14121ce10  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14121ce20  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121ce30  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121ce40  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121ce50  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14121ce60  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPathUtilities {
void CombatPathRequest_CombatPathingRequestMultiGoal_Build(void *adjusted, void *original);

void CombatPathT_BuildPath_CombatPathUtilities(void *object) {
  CombatPathRequest_CombatPathingRequestMultiGoal_Build(static_cast<char *>(object) + 0xd0, object);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities

// @f4 0x14121ce70  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 288, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121ce80  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFollow(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFollow(rcx + 224, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121ce90  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121cea0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121ceb0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121cec0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x14121ced0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14121cee0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestLanding(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x14121cef0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14121cf00  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 232, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121cf10  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x14121cf20  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x14121cf30  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121cf40  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121cf50  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121cf60  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x14121cf70  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14121cf80  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 232, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121cf90  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFollow(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFollow(rcx + 192, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121cfa0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121cfb0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121cfc0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121cfd0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14121cfe0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14121cff0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14121d000  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14121d010  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 200, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121d020  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14121d030  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14121d040  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121d050  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121d060  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121d070  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x14121d080  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestWeightedMultiGoal {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestWeightedMultiGoal(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestWeightedMultiGoal

// @f4 0x14121d090  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 200, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121d0a0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFollow(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFollow(rcx + 136, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121d0b0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_BuildPath_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor();
};

void CombatPathRequestAdapter_PathingRequestFly_Build(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_BuildPath_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor()
{
    CombatPathRequestAdapter_PathingRequestFly_Build(&member, this);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121d0c0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121d0d0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121d0e0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14121d0f0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14121d100  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14121d110  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14121d120  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 144, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121d130  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14121d140  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14121d150  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_BuildPath_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor();
};

void CombatPathRequest_CombatPathingRequestStandard_Build(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_BuildPath_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor()
{
    CombatPathRequest_CombatPathingRequestStandard_Build(&member, this);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121d160  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121d170  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121d180  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x14121d190  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14121d1a0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 144, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121d1b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTTuple3_NiPoint3 {
struct BSTTuple3UintFloatNiPoint3;  // BSTTuple3<uint,float,NiPoint3>

// BSTArray<BSTTuple3<uint,float,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTuple3UintFloatNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTuple3UintFloatNiPoint3Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple3_NiPoint3

// @f4 0x14121d1e0  game/ai/combat/CombatPathUtilities.h:113
namespace ns_CombatPathingSolution_Clear {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void BSPathingSolution_dtor(BSPathingSolution* obj);
extern "C" void MemoryManager_UpdateInitState(void* manager, int* initState);
extern "C" void MemoryManager_Deallocate(void* manager, void* ptr, bool free);

class CombatPathingSolution
{
public:
    BSPathingSolution* spPath;
    float fPosition;

    void Clear();
};

// src: PC_PDB_2019 0x14121d1e0
void CombatPathingSolution::Clear()
{
    BSPathingSolution* path = spPath;
    int zero = 0;
    CombatPathingSolution* self = this;
    if (path)
    {
        spPath = nullptr;
        if (_InterlockedDecrement(&path->refCount) == 0)
        {
            BSPathingSolution_dtor(path);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, false);
            *&self->fPosition = zero;
        }
    }
    *&self->fPosition = zero;
}
}   // namespace ns_CombatPathingSolution_Clear

// @f4 0x14121d260  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFollow {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* CombatPathingRequestGeneric_ctor_CombatPathUtilities_2(void* mem);
}

struct CombatPathingRequest {
    virtual void DeleteThis(uint32_t flags);
    virtual void GetType();
    virtual void Attach(CombatPathingRequest* other);
    long uiRefCount;
};

struct Ptr {
    CombatPathingRequest* ptr;
    CombatPathingRequest* Assign(CombatPathingRequest* rhs) {
        CombatPathingRequest* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->uiRefCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x1e8, attaches it, and updates the pointer.
// src: reasoned name
CombatPathingRequest* AttachNewChild(Ptr* self) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1e8, 0, false);
    CombatPathingRequest* obj = mem ? (CombatPathingRequest*)CombatPathingRequestGeneric_ctor_CombatPathUtilities_2(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFollow

// @f4 0x14121d320  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CombatPathingRequestAdapter_CloneRequest {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

class CombatPathingRequest;

void CombatPathingRequest_ctor(CombatPathingRequest* request) throw();

// A combat pathing request (reference counted); slot 2 copies its settings into another request.  src: RTTI
class __declspec(novtable) CombatPathingRequest
{
public:
    CombatPathingRequest() { CombatPathingRequest_ctor(this); }

    virtual void DeleteThis(uint32_t flags);
    virtual void Function01();
    virtual void CopyTo(CombatPathingRequest* other);

    long refCount;  // 0x08
    uint8_t pad0c[0x168 - 0x0c];
};

// Counted pointer to a pathing request.
struct RequestPointer
{
    RequestPointer() : request(0) {}

    CombatPathingRequest* request;

    RequestPointer& operator=(CombatPathingRequest* newRequest)
    {
        CombatPathingRequest* old = request;
        if (newRequest != old)
        {
            if (newRequest)
                _InterlockedIncrement(&newRequest->refCount);
            request = newRequest;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return *this;
    }

    CombatPathingRequest* CombatPathRequest_CombatPathingRequestAdapter_CloneRequest();
};

// Request that adapts another pathing request.  src: RTTI
class CombatPathingRequestAdapter : public CombatPathingRequest
{
public:

    virtual void DeleteThis(uint32_t flags);

    RequestPointer adapted;  // 0x168
};

// Replaces the request with an adapter carrying a copy of its settings; returns the new request.
CombatPathingRequest* RequestPointer::CombatPathRequest_CombatPathingRequestAdapter_CloneRequest()
{
    void* memory = GameHeapAlloc(sizeof(CombatPathingRequestAdapter));
    CombatPathingRequestAdapter* adapter = memory ? new (memory) CombatPathingRequestAdapter() : 0;
    request->CopyTo(adapter);
    *this = adapter;
    return request;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestAdapter_CloneRequest

// @f4 0x14121d3f0  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* CombatPathingRequestMultiGoal_ctor(void* mem);
}

struct CombatPathingRequest {
    virtual void DeleteThis(uint32_t flags);
    virtual void GetType();
    virtual void Attach(CombatPathingRequest* other);
    long uiRefCount;
};

struct Ptr {
    CombatPathingRequest* ptr;
    CombatPathingRequest* Assign(CombatPathingRequest* rhs) {
        CombatPathingRequest* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->uiRefCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x1a0, attaches it, and updates the pointer.
// src: reasoned name
CombatPathingRequest* AttachNewChild(Ptr* self) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1a0, 0, false);
    CombatPathingRequest* obj = mem ? (CombatPathingRequest*)CombatPathingRequestMultiGoal_ctor(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest

// @f4 0x14121d4b0  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CombatPathingRequestStandard_CloneRequest {
// Memory manager singleton.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer[];
// Memory-manager shutdown state.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
// Prepares the memory manager for an allocation.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* heap, void* state);
// Base constructor of the pathing request.  src: reasoned name
extern "C" void CombatPathingRequest_ctor(void* obj);
// Vtable installed by the derived pathing request.  src: RTTI (class key)
extern "C" char CombatPathingRequestStandard_vftable[];

// Pathing request object: refcounted at +8.  src: reasoned name
struct CombatPathingRequestStandard {
    void** vtable;          // +0
    volatile long refs;     // +8
    char pad00c[0x160];
};

// Virtual table of the pathing request.  src: reasoned name
struct PathVtbl {
    void (*destroy)(CombatPathingRequestStandard* self, int flags);      // +0
    void* pad008;
    void (*notify)(CombatPathingRequestStandard* self, CombatPathingRequestStandard* other);   // +0x10
};

// Creates a standard pathing request and installs it in the slot.  src: reasoned name
CombatPathingRequestStandard* CombatPathRequest_CombatPathingRequestStandard_CloneRequest(CombatPathingRequestStandard** slot)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatPathingRequestStandard* obj = (CombatPathingRequestStandard*)((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x168, 0, false);
    if (obj) {
        CombatPathingRequest_ctor(obj);
        obj->vtable = (void**)CombatPathingRequestStandard_vftable;
    } else {
        obj = 0;
    }

    CombatPathingRequestStandard* old = *slot;
    ((PathVtbl*)old->vtable)->notify(old, obj);

    CombatPathingRequestStandard* current = *slot;
    if (obj != current) {
        if (obj)
            _InterlockedIncrement(&obj->refs);
        *slot = obj;
        if (current) {
            if (_InterlockedDecrement(&current->refs) == 0)
                ((PathVtbl*)current->vtable)->destroy(current, 1);
            return *slot;
        }
        return obj;
    }
    return current;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_CloneRequest

// @f4 0x14121d570  game/ai/combat/CombatPath.h:480
namespace ns_CombatPathRequestGeneric_CloneRequest {
uint64_t CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFollow();
uint64_t CombatPathingGoalPolicyFollow_Update(uint64_t, uint64_t);

uint64_t CombatPathRequestGeneric_CloneRequest()
{
    const uint64_t callResult1 = CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFollow();
    CombatPathingGoalPolicyFollow_Update(callResult1 + 0x168, callResult1);
    return callResult1;
}
}   // namespace ns_CombatPathRequestGeneric_CloneRequest

// @f4 0x14121d5a0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
char* CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFollow(char*);
void CombatPathingGoalPolicyFollow_Update(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(char* self)
{
    char* result1 = CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFollow((self + 0x118));
    CombatPathingGoalPolicyFollow_Update((result1 + 0x168), result1);
    return result1;
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121d5d0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121d5e0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121d5f0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m108);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121d600  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x14121d610  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x14121d620  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x14121d630  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14121d640  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m120);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121d650  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x14121d660  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14121d670  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121d680  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121d690  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m108);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121d6a0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14121d6b0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities

// @f4 0x14121d6c0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_2(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m120);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_2

// @f4 0x14121d6d0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
char* CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFollow(char*);
void CombatPathingGoalPolicyFollow_Update(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(char* self)
{
    char* result1 = CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFollow((self + 0xE0));
    CombatPathingGoalPolicyFollow_Update((result1 + 0x168), result1);
    return result1;
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121d700  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121d710  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121d720  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121d730  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x14121d740  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x14121d750  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x14121d760  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14121d770  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->me8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121d780  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x14121d790  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x14121d7a0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121d7b0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121d7c0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121d7d0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x14121d7e0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14121d7f0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->me8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121d800  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
char* CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFollow(char*);
void CombatPathingGoalPolicyFollow_Update(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(char* self)
{
    char* result1 = CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFollow((self + 0xC0));
    CombatPathingGoalPolicyFollow_Update((result1 + 0x168), result1);
    return result1;
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121d830  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121d840  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121d850  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->mb0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121d860  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14121d870  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14121d880  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14121d890  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14121d8a0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->mc8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121d8b0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14121d8c0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14121d8d0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121d8e0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121d8f0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->mb0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121d900  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestStraightPath {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestStraightPath(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14121d910  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14121d920  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->mc8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121d930  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
char* CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFollow(char*);
void CombatPathingGoalPolicyFollow_Update(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(char* self)
{
    char* result1 = CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFollow((self + 0x88));
    CombatPathingGoalPolicyFollow_Update((result1 + 0x168), result1);
    return result1;
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121d960  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121d970  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121d980  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121d990  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14121d9a0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14121d9b0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14121d9c0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14121d9d0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m90);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121d9e0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14121d9f0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14121da00  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121da10  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121da20  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121da30  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x14121da40  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestWeightedMultiGoal {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestWeightedMultiGoal(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestWeightedMultiGoal

// @f4 0x14121da50  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m90);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121da60  game/ai/combat/combatpathingrequestgeneric.inl:14
void CombatPathingRequest_CopyTo(char*);
void CombatPathingGoalPolicyFollow_operator_assign(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFollow(char* self, char* apRequest)
{
    CombatPathingRequest_CopyTo(self);
    CombatPathingGoalPolicyFollow_operator_assign((apRequest + 0x168), (self + 0x168));
    char* v3 = *reinterpret_cast<char**>((self + 0x1D0));
    *reinterpret_cast<char**>((apRequest + 0x1D0)) = v3;
    char* v4 = *reinterpret_cast<char**>((self + 0x1D8));
    *reinterpret_cast<char**>((apRequest + 0x1D8)) = v4;
    char* v5 = *reinterpret_cast<char**>((self + 0x1E0));
    *reinterpret_cast<char**>((apRequest + 0x1E0)) = v5;
}

// @f4 0x14121dac0  bssystem/bstcreatefactory.h:110
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t CombatPathMovementMessageEvent_CombatPathTeleportEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_CombatPathMovementMessageEvent(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = CombatPathMovementMessageEvent_CombatPathTeleportEvent_vftable;
        return obj;
    }
    return nullptr;
}

// @f4 0x14121db20  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_2(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1a0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities

// @f4 0x14121db70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_3(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x108, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_3(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2

// @f4 0x14121dbc0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_4(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x118, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_4(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3

// @f4 0x14121dc10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_5(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xf8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_5(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4

// @f4 0x14121dc60  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_6(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_6(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5

// @f4 0x14121dcb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void CombatPathRequestFlyingAttack_ctor(void* self) throw();


class CombatPathRequestFlyingAttack
{
};

class CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement() throw();
    virtual void Dummy0();

    char pad08[0xd0 - 8];
};

class __declspec(novtable) CombatPathData : public CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatPathData() throw() { CombatPathRequestFlyingAttack_ctor(member); }

    char member[0x10];
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathData
{
public:
    CombatPathT() throw() {}

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                    CombatPathRequestFlyingAttack,
                    CombatPathDestinationNone> FlyingAttackPath;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<FlyingAttackPath, CombatObjectBase>::Create()
{
    return (CombatObjectBase*)new FlyingAttackPath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x14121dd20  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(char*);
void CombatPathRequestHover_ctor(char*);
extern char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover()
{
    int value1 = MemoryManager_Instance_uiinitFence;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* result3 = static_cast<char*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xF0, 0, false));
    if (result3 != 0) {
        CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(result3);
        CombatPathRequestHover_ctor((result3 + 0xD0));
        *reinterpret_cast<char**>(result3) = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover;
        return result3;
    }
    return result3;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x14121dd90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x108, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x14121dde0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6 {
extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);


// src: RTTI. BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal,
// CombatPathDestinationLocations>, CombatObjectBase>, virtual slot 1: creates the multi-goal path object (shared
// path base, no goals, empty location list).


template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(CombatSharedPathT<CombatCoveredPath>* path) throw();   // CombatSharedPathT<CombatCoveredPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    char unk08[0xd0 - 0x08];
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase()

// A BSTArray<T, BSTArrayHeapAllocator> as its constructor sees it.  src: reasoned name (layout from BSTArray.h)
template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};


// src: RTTI (CombatPathDestinationLocations)
class CombatPathDestinationLocations
{
public:
    HeapArray<NiPoint3> locations;   // +00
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
    return (Base*)new Derived;
}

template class BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal,
                                             CombatPathDestinationLocations>,
                                 CombatObjectBase>;
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6

// @f4 0x14121de70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7 {
extern uint8_t CombatPathT_vftable_59[];
extern uint8_t CombatPathT_vftable_60[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(uint64_t);
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0x128),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement((uint64_t)(destination1));
    destination1[0x24] = 0;
    CombatPathDestinationRefs_ctor_CombatPathUtilities_2((uint64_t)(destination1 + 0x1a));
    *destination1 = (uint64_t)CombatPathT_vftable_59;
    destination1[0x1a] = (uint64_t)CombatPathT_vftable_60;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7

// @f4 0x14121df10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x100, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x14121df60  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xf8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x14121dfb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_7(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x118, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_7(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8

// @f4 0x14121e000  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_8(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xf8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_8(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9

// @f4 0x14121e050  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_9(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_9(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10

// @f4 0x14121e0a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xf8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14121e0f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11 {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);



// Stand-in for the CombatPath base (src: RTTI); its constructor is CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement.
class CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement() throw();
    virtual ~CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement();

    char pad08[0xd0 - 0x8];
};

struct MemberA_CombatPathRequestWeightedMultiGoal_ctor { MemberA_CombatPathRequestWeightedMultiGoal_ctor() throw(); char data[0x20]; };

class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

class CombatPathRequestWeightedMultiGoal;
class CombatPathDestinationLocations;

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement, public MemberA_CombatPathRequestWeightedMultiGoal_ctor, public LocalBSTArray<void*>
{
public:
    CombatPathT() throw() {}
    virtual ~CombatPathT();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                    CombatPathRequestWeightedMultiGoal,
                    CombatPathDestinationLocations> WeightedPath;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<WeightedPath, CombatObjectBase>::Create()
{
    return (CombatObjectBase*)new WeightedPath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11

// @f4 0x14121e180  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(char*);
void CombatPathRequestWeightedMultiGoal_ctor(char*);
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(char*);
extern char CombatPathT_vftable_68[];
extern char CombatPathT_vftable_69[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2()
{
    int value1 = MemoryManager_Instance_uiinitFence;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* result3 = static_cast<char*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x140, 0, false));
    if (result3 != 0) {
        CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(result3);
        CombatPathRequestWeightedMultiGoal_ctor((result3 + 0x120));
        CombatPathDestinationRefs_ctor_CombatPathUtilities_2((result3 + 0xD0));
        *reinterpret_cast<char**>(result3) = CombatPathT_vftable_68;
        *reinterpret_cast<char**>((result3 + 0xD0)) = CombatPathT_vftable_69;
        return result3;
    }
    return result3;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12

// @f4 0x14121e220  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_11(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x168, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_11(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121e270  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_12(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_12(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathUtilities

// @f4 0x14121e2c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xe0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121e310  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121e360  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121e3b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void CombatPathRequestFlyingAttack_ctor(void* self) throw();


class CombatPath
{
};

class CombatPathRequestFlyingAttack
{
};

class CombatPathBase_CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatPathBase_CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement() throw();
    virtual void Dummy0();

    char pad08[0x98 - 8];
};

class __declspec(novtable) CombatPathData : public CombatPathBase_CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement
{
public:
    CombatPathData() throw() { CombatPathRequestFlyingAttack_ctor(member98); }

    char member98[0x10];
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathData
{
public:
    CombatPathT() throw() {}

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestFlyingAttack,
                    CombatPathDestinationNone> FlyingAttackPath;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<FlyingAttackPath, CombatObjectBase>::Create()
{
    return (CombatObjectBase*)new FlyingAttackPath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x14121e420  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(char*);
void CombatPathRequestHover_ctor(char*);
extern char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover()
{
    int value1 = MemoryManager_Instance_uiinitFence;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* result3 = static_cast<char*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xB8, 0, false));
    if (result3 != 0) {
        CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(result3);
        CombatPathRequestHover_ctor((result3 + 0x98));
        *reinterpret_cast<char**>(result3) = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;
        return result3;
    }
    return result3;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x14121e490  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x14121e4e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtilities {
extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);


// src: RTTI. BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal,
// CombatPathDestinationLocations>, CombatObjectBase>, virtual slot 1: creates the multi-goal path object (shared
// path base, no goals, empty location list).

class CombatPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(CombatSharedPathT<CombatPath>* path) throw();   // CombatSharedPathT<CombatPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    char unk08[0x98 - 0x08];
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase()

// A BSTArray<T, BSTArrayHeapAllocator> as its constructor sees it.  src: reasoned name (layout from BSTArray.h)
template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};


// src: RTTI (CombatPathDestinationLocations)
class CombatPathDestinationLocations
{
public:
    HeapArray<NiPoint3> locations;   // +00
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
    return (Base*)new Derived;
}

template class BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal,
                                             CombatPathDestinationLocations>,
                                 CombatObjectBase>;
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtilities

// @f4 0x14121e570  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern uint8_t CombatPathT_vftable_57[];
extern uint8_t CombatPathT_vftable_58[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(uint64_t);
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0xf0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement((uint64_t)(destination1));
    destination1[0x1d] = 0;
    CombatPathDestinationRefs_ctor_CombatPathUtilities_2((uint64_t)(destination1 + 0x13));
    *destination1 = (uint64_t)CombatPathT_vftable_57;
    destination1[0x13] = (uint64_t)CombatPathT_vftable_58;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121e610  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestOrbit_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x14121e660  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x14121e6b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xe0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121e700  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathUtilities {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_13(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_13(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathUtilities

// @f4 0x14121e750  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121e7a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath_CombatPathUtilities(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x14121e7f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities {
// Engine heap manager and its initialisation state.
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void* MemoryManager_Allocate(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@6B@
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations[];

struct CombatSharedPath;
struct CombatPathDestinations;
// CombatSharedPathT<CombatPath> constructor.
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(CombatSharedPath* path);
CombatPathDestinations* CombatPathRequestWeightedMultiGoal_ctor(CombatPathDestinations* destinations);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct CombatPathDestinations
{
    void* unk00;
    BSTArrayHeapAllocator unk08;
    BSTArrayBase unk18;
};

struct CombatPathArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// CombatSharedPathT<CombatPath>, fields as its constructor sets them.
struct CombatSharedPath
{
    const void* const* vtable;      // 00
    uint32_t refCount;              // 08
    uint32_t unk0C;                 // 0c
    uint32_t unk10;                 // 10
    uint32_t unk14;                 // 14
    uint64_t unk18;                 // 18
    float unk20;                    // 20
    float unk24;                    // 24
    float unk28;                    // 28
    float unk2C;                    // 2c
    uint64_t unk30;                 // 30
    uint32_t unk38;                 // 38
    uint32_t unk3C;                 // 3c
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    BSTArrayHeapAllocator unk68;    // 68
    BSTArrayBase unk78;             // 78
    uint32_t unk7C;                 // 7c
    uint32_t unk80;                 // 80
    uint32_t unk84;                 // 84
    float unk88;                    // 88
    float unk8C;                    // 8c
    uint64_t unk90;                 // 90
};

struct CombatPathWeightedMultiGoal : CombatSharedPath
{
    CombatPathDestinations destinations;  // 98
    CombatPathArray goals;                // b8
};

// Allocates and constructs a weighted multi-goal combat path.
CombatPathWeightedMultiGoal* BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CombatPathWeightedMultiGoal* path = static_cast<CombatPathWeightedMultiGoal*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd0, 0, false));
    if (path)
    {
        CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(path);
        CombatPathRequestWeightedMultiGoal_ctor(&path->destinations);
        path->goals.Construct();
        path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations;
        return path;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities

// @f4 0x14121e880  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(char*);
void CombatPathRequestWeightedMultiGoal_ctor(char*);
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(char*);
extern char CombatPathT_vftable_66[];
extern char CombatPathT_vftable_67[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2()
{
    int value1 = MemoryManager_Instance_uiinitFence;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* result3 = static_cast<char*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x108, 0, false));
    if (result3 != 0) {
        CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(result3);
        CombatPathRequestWeightedMultiGoal_ctor((result3 + 0xE8));
        CombatPathDestinationRefs_ctor_CombatPathUtilities_2((result3 + 0x98));
        *reinterpret_cast<char**>(result3) = CombatPathT_vftable_66;
        *reinterpret_cast<char**>((result3 + 0x98)) = CombatPathT_vftable_67;
        return result3;
    }
    return result3;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2

// @f4 0x14121e920  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_15(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x148, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_15(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121e970  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat_CombatPathUtilities(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone

// @f4 0x14121e9c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
// BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>,
// CombatObjectBase>::Create  // src: PDB 1.10.155
// Allocates a combat path from the memory manager and constructs it in place.

extern unsigned char MemoryManager_Instance_cbuffer[]; // memory manager initialization buffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // memory manager initialization fence

void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);              // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* buffer, unsigned int size, int align, bool aligned); // MemoryManager::Allocate
void* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(void* path);                                    // CombatPathT<...>::CombatPathT

void* BSTDerivedCreator_Create_CombatPathRequestFlight(void* self)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xC0, 0, false);
    if (result != nullptr)
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(result);
    return result;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121ea10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121ea60  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121eab0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
struct Result1;

struct Member78_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x70];
	Member78_Result1 k78;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone[];
void MemoryManager_UpdateInitState(void*, void*);
void CombatCoveredPath_ctor(Result1*);
void CombatPathRequestFlyingAttack_ctor(void*);

Result1* BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x88, 0, false));
	if (r1)
	{
	CombatCoveredPath_ctor(r1);
	CombatPathRequestFlyingAttack_ctor(&r1->k78);
	r1->pVtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone
