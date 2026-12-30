// Functions of bssystemutilities/BSAwardsSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>
#include "shared/DispatchObject.h"
#include "types/BSAwardsSystemUtility.h"

// @f4 0x14292d1e0  bssystemutilities/BSAwardsSystemUtility.cpp:22
namespace ns_BSAwardsSystemUtility_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSAwardsSystemUtility_vftable[];
}

void BSAwardsSystemUtility_dtor(void* self)
{
    *(void**)self = BSAwardsSystemUtility_vftable;
}
}   // namespace ns_BSAwardsSystemUtility_dtor

// @f4 0x14292d200  bssystemutilities/BSAwardsSystemUtility.cpp:15
extern const char BSAwardsSystemUtility_vftable[];

DispatchObject* BSAwardsSystemUtility_ctor(DispatchObject* self)
{
    self->dispatch = BSAwardsSystemUtility_vftable;
    return self;
}

// @f4 0x14292d220  bssystemutilities/BSAwardsSystemUtility.cpp:29

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoInitialize()
{
}

// @f4 0x14292d230  bssystemutilities/BSAwardsSystemUtility.cpp:43

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoClearAward(int id)
{
}

// @f4 0x14292d240  bssystemutilities/BSAwardsSystemUtility.cpp:36

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoDestroy()
{
}

// @f4 0x14292d250  bssystemutilities/BSAwardsSystemUtility.cpp:50
class BSSteamAwardsSystemUtility {
public:
    virtual void DoRegister();
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSSteamAwardsSystemUtility::DoRegister()
{
}

// @f4 0x14292d260  bssystemutilities/BSAwardsSystemUtility.cpp:59

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoUnlockAward(int id)
{
}

// @f4 0x14292d270  bssystemutilities/BSAwardsSystemUtility.cpp:67


bool BSAwardsSystemUtility::DoGetUltimateAwardEarned() const
{
    return false;
}


// @f4 0x14292d280
namespace ns_BSAwardsSystemUtility_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAwardsSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSAwardsSystemUtility
{
public:
	virtual ~BSAwardsSystemUtility() {}

	void* BSAwardsSystemUtility_scalar_deleting_dtor(unsigned int flags);
};

void* BSAwardsSystemUtility::BSAwardsSystemUtility_scalar_deleting_dtor(unsigned int flags)
{
	this->BSAwardsSystemUtility::~BSAwardsSystemUtility();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSAwardsSystemUtility_scalar_deleting_dtor
