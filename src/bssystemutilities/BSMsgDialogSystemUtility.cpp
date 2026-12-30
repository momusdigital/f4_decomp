// Functions of bssystemutilities/BSMsgDialogSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d7e0  bssystemutilities/BSMsgDialogSystemUtility.cpp:25
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSMsgDialogSystemUtility_vftable[];
}

void BSMsgDialogSystemUtility_dtor(void* self)
{
    *(void**)self = BSMsgDialogSystemUtility_vftable;
}

// @f4 0x14292d800  bssystemutilities/BSMsgDialogSystemUtility.cpp:18
namespace ns_BSMsgDialogSystemUtility_ctor {
struct BSMsgDialogSystemUtility
{
	void** pVtable;
	unsigned int iNumProgressBars;
	unsigned char bForceClose;
	char pad0d[0x3];
	unsigned __int64 pIdleCallback;
};
extern void* BSMsgDialogSystemUtility_vftable[];

BSMsgDialogSystemUtility* BSMsgDialogSystemUtility_ctor(BSMsgDialogSystemUtility* apThis)
{
	apThis->pVtable = BSMsgDialogSystemUtility_vftable;
	apThis->iNumProgressBars = 0;
	apThis->bForceClose = 0;
	apThis->pIdleCallback = 0;
	return apThis;
}
}   // namespace ns_BSMsgDialogSystemUtility_ctor

// @f4 0x14292d820
namespace ns_BSMsgDialogSystemUtility_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSMsgDialogSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSMsgDialogSystemUtility
{
public:
	virtual ~BSMsgDialogSystemUtility() {}

	void* BSMsgDialogSystemUtility_scalar_deleting_dtor(unsigned int flags);
};

void* BSMsgDialogSystemUtility::BSMsgDialogSystemUtility_scalar_deleting_dtor(unsigned int flags)
{
	this->BSMsgDialogSystemUtility::~BSMsgDialogSystemUtility();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSMsgDialogSystemUtility_scalar_deleting_dtor

// @f4 0x14292d870  bssystemutilities/BSMsgDialogSystemUtility.h:51
class BSMsgDialogSystemUtility;

void BSMsgDialogSystemUtility_DisplayMessage(BSMsgDialogSystemUtility*)
{
}

// @f4 0x14292d880  bssystemutilities/BSMsgDialogSystemUtility.h:80
class BSMsgDialogSystemUtility;

void BSMsgDialogSystemUtility_IncrementProgressBar(BSMsgDialogSystemUtility*)
{
}

// @f4 0x14292d890  bssystemutilities/BSMsgDialogSystemUtility.h:76
class BSMsgDialogSystemUtility;

void BSMsgDialogSystemUtility_ResetProgressBar(BSMsgDialogSystemUtility*)
{
}

// @f4 0x14292d8a0  bssystemutilities/BSMsgDialogSystemUtility.h:48
class BSMsgDialogSystemUtility;

int BSMsgDialogSystemUtility_RunDialog(const BSMsgDialogSystemUtility*)
{
    return 0;
}

// @f4 0x14292d8b0  bssystemutilities/BSMsgDialogSystemUtility.h:72
class BSMsgDialogSystemUtility;

void BSMsgDialogSystemUtility_SetProgressBarText(BSMsgDialogSystemUtility*)
{
}
