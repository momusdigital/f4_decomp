// Functions of bssystemutilities/BSDiscBootSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>
#include "BSTArray_inst.h"

// @f4 0x14292d8c0  bssystemutilities/BSDiscBootSystemUtility.cpp:28
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSDiscBootSystemUtility_vftable[];
}

void BSDiscBootSystemUtility_dtor(void* self)
{
    *(void**)self = BSDiscBootSystemUtility_vftable;
}

// @f4 0x14292d8e0  bssystemutilities/BSDiscBootSystemUtility.cpp:38
namespace ns_BSDiscBootSystemUtility_Initialize {
// Disc-boot settings holder for BSDiscBootSystemUtility.obj
// (this function is BSDiscBootSystemUtility::Initialize, src: PDB 1.10.155).
class BSDiscBootSystemUtility {
public:
    virtual void Unk00();
    virtual void Initialize(const char* apcDefaultTitleID, unsigned int auiDefaultParentalLevel,
                               bool abAllowDiscEjectChange);
    virtual void Destroy();

    char cTitleID[64];            // src: PDB 1.10.155
    char cLeadTitleID[64];        // src: PDB 1.10.155
    bool bMultilingual;           // src: PDB 1.10.155
    int iParentalLevel;           // src: PDB 1.10.155
    bool bAllowDiscEjectChange;   // src: PDB 1.10.155
    void (*pNotificationCallback)(int);  // src: PDB 1.10.155
    bool bDiscBooted;             // src: PDB 1.10.155
};

// Resets the utility and stores the supplied title id, parental level and eject policy.
void BSDiscBootSystemUtility::Initialize(const char* apcDefaultTitleID,
                                            unsigned int auiDefaultParentalLevel,
                                            bool abAllowDiscEjectChange) {
    Destroy();
    if (apcDefaultTitleID != nullptr) {
        if (cTitleID[0] == 0) {
            strcpy_s(cTitleID, sizeof(cTitleID), apcDefaultTitleID);
        }
        strcpy_s(cLeadTitleID, sizeof(cLeadTitleID), apcDefaultTitleID);
    }
    if (iParentalLevel == -1) {
        iParentalLevel = auiDefaultParentalLevel;
    }
    bAllowDiscEjectChange = abAllowDiscEjectChange;
}
}   // namespace ns_BSDiscBootSystemUtility_Initialize

// @f4 0x14292d970  bssystemutilities/BSDiscBootSystemUtility.cpp:63
class BSDiscBootSystemUtility;

void BSDiscBootSystemUtility_Destroy(BSDiscBootSystemUtility*)
{
}

// @f4 0x14292d980  bssystemutilities/BSDiscBootSystemUtility.cpp:20
namespace ns_BSDiscBootSystemUtility_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// Tells whether the game started from a disc.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSDiscBootSystemUtility {
public:
    BSDiscBootSystemUtility();

    virtual ~BSDiscBootSystemUtility();
    char path[0x80];
    bool booted;
    int32_t discIndex;
    bool checked;
    void* handle;
    bool ready;
};

// src: modding community (Buffout 4 PDB)
BSDiscBootSystemUtility::BSDiscBootSystemUtility() : booted(false), discIndex(-1), checked(false), handle(0), ready(false)
{
    path[0] = 0;
}
}   // namespace ns_BSDiscBootSystemUtility_ctor

// @f4 0x14292d9c0
namespace ns_BSDiscBootSystemUtility_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSDiscBootSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSDiscBootSystemUtility
{
public:
	virtual ~BSDiscBootSystemUtility() {}

	void* BSDiscBootSystemUtility_scalar_deleting_dtor(unsigned int flags);
};

void* BSDiscBootSystemUtility::BSDiscBootSystemUtility_scalar_deleting_dtor(unsigned int flags)
{
	this->BSDiscBootSystemUtility::~BSDiscBootSystemUtility();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSDiscBootSystemUtility_scalar_deleting_dtor
