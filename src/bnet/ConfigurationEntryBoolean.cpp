// Functions of bnet/ConfigurationEntryBoolean in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <assert.h>
#include "shared/DispatchObject.h"

// @f4 0x1425e8fd0
namespace ns_bnet_ConfigurationEntryBoolean_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[120u];
    void* m80; // +0x80
    void* m88; // +0x88
    uint8_t m90; // +0x90
};

extern unsigned char bnet_ConfigurationEntryBoolean_vftable[];
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(void*, void*, unsigned char, void*);

void* bnet_ConfigurationEntryBoolean_ctor(Object* apArg1, void* apArg2, unsigned char apArg3, void* apArg4)
{
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(apArg1, apArg2, apArg3, apArg4);
    apArg1->m80 = apArg2;
    apArg1->m88 = apArg4;
    apArg1->m0 = bnet_ConfigurationEntryBoolean_vftable;
    apArg1->m90 = apArg3;
    return apArg1;
}
}   // namespace ns_bnet_ConfigurationEntryBoolean_ctor

// @f4 0x1425e9670
extern const char bnet_ConfigurationEntry_vftable[];
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(DispatchObject* self);

void bnet_ConfigurationEntryBoolean_dtor(DispatchObject* self)
{
    self->dispatch = bnet_ConfigurationEntry_vftable;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(self);
}

// @f4 0x1425ea410
namespace ns_bnet_ConfigurationEntryBoolean_GetBooleanValue {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	unsigned char u90;
};

unsigned int bnet_ConfigurationEntryBoolean_GetBooleanValue(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace ns_bnet_ConfigurationEntryBoolean_GetBooleanValue

// @f4 0x1425eab10
extern "C" {
    void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(void* param);
}

struct bnet_ConfigurationEntryBoolean_SetValue_Param {
    uint8_t unk00[0x90];
    uint8_t flag;
    uint8_t unk91[0x1F];
};

bool bnet_ConfigurationEntryBoolean_SetValue(bnet_ConfigurationEntryBoolean_SetValue_Param* self, uint8_t param_dl)
{
    self->flag = param_dl;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(self);
    return true;
}
