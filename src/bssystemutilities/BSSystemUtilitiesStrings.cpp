// Functions of bssystemutilities/BSSystemUtilitiesStrings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d4c0  bssystemutilities/BSSystemUtilitiesStrings.cpp:33
namespace ns_BSSystemUtilitiesStrings_QInstance {
// src: PC_PDB_2019 0x14292d4c0
// Original source file: BSSystemUtilities/BSSystemUtilitiesStrings.cpp
class BSSystemUtilitiesStrings
{
public:
    BSSystemUtilitiesStrings() throw()
    {
        for (int i = 0; i < 16; ++i)
            pcStrings[i] = 0;
    }

    static BSSystemUtilitiesStrings& QInstance();

    virtual void Initialize();

    const char* pcStrings[16];
};

extern unsigned int S1_BSSystemUtilitiesStrings;
extern BSSystemUtilitiesStrings ststringsUtility;

extern "C" void atexit_BSSystemUtilitiesStrings_QInstance_ststringsUtility();
extern "C" void __cdecl atexit_atonexit(void (__cdecl*)());

BSSystemUtilitiesStrings& BSSystemUtilitiesStrings::QInstance()
{
    if ((S1_BSSystemUtilitiesStrings & 1) == 0)
    {
        S1_BSSystemUtilitiesStrings |= 1;
        ststringsUtility.BSSystemUtilitiesStrings::BSSystemUtilitiesStrings();
        atexit_atonexit(atexit_BSSystemUtilitiesStrings_QInstance_ststringsUtility);
    }
    return ststringsUtility;
}
}   // namespace ns_BSSystemUtilitiesStrings_QInstance

// @f4 0x14292d540  bssystemutilities/BSSystemUtilitiesStrings.cpp:42
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void BSSystemUtilitiesStrings_Initialize(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s2();
    return;
}

// @f4 0x14292d550  bssystemutilities/BSSystemUtilitiesStrings.cpp:51
namespace ns_BSSystemUtilitiesStrings_Destroy {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);

struct BSSystemUtilitiesStrings
{
    uint64_t unk00;
    void* slots[16];
};

void BSSystemUtilitiesStrings_Destroy(BSSystemUtilitiesStrings* array)
{
    for (uint32_t i = 0; i < 16; ++i)
    {
        void* item = array->slots[i];
        if (item != nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, item, false);
            array->slots[i] = nullptr;
        }
    }
}
}   // namespace ns_BSSystemUtilitiesStrings_Destroy

// @f4 0x14292d5d0  bssystemutilities/BSSystemUtilitiesStrings.cpp:69
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state
void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

struct BSSystemUtilitiesStrings {
    void* header;
    char* strings[1];

    void SetString(int index, const char* text);
};

// src: reasoned name (frees the slot's old copy and stores a heap copy of the new string)
void BSSystemUtilitiesStrings::SetString(int index, const char* text)
{
    char*& slot = strings[index];
    char* old = slot;
    if (old) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, false);
        slot = 0;
    }
    if (text) {
        size_t size = strlen(text) + 1;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        slot = static_cast<char*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false));
        memset(slot, 0, size);
        strcpy_s(slot, size, text);
    }
}

// @f4 0x14292d6b0  bssystemutilities/BSSystemUtilitiesStrings.cpp:16
namespace ns_BSSystemUtilitiesStrings_ctor {
extern unsigned char BSSystemUtilitiesStrings_vftable[];

uint64_t BSSystemUtilitiesStrings_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSSystemUtilitiesStrings_vftable);
    __stosq(reinterpret_cast<unsigned __int64*>(self + 0x8), static_cast<unsigned __int64>(static_cast<uint64_t>(0)), static_cast<uint64_t>(16));
    return self;
}
}   // namespace ns_BSSystemUtilitiesStrings_ctor

// @f4 0x14292d6e0
namespace ns_BSSystemUtilitiesStrings_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSSystemUtilitiesStrings, vtable slot 0 is its scalar deleting destructor)
class BSSystemUtilitiesStrings
{
public:
	virtual ~BSSystemUtilitiesStrings() {}

	void* BSSystemUtilitiesStrings_scalar_deleting_dtor(unsigned int flags);
};

void* BSSystemUtilitiesStrings::BSSystemUtilitiesStrings_scalar_deleting_dtor(unsigned int flags)
{
	this->BSSystemUtilitiesStrings::~BSSystemUtilitiesStrings();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSSystemUtilitiesStrings_scalar_deleting_dtor

// @f4 0x142c0be40
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSSystemUtilitiesStrings_vftable;
extern void* ststringsUtility;

void atexit_BSSystemUtilitiesStrings_QInstance_ststringsUtility()
{
    ststringsUtility = &BSSystemUtilitiesStrings_vftable;
}
