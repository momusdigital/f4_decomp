// Functions of bnet/ConfigurationEntryInteger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <cstring>
#include <new>
#include <assert.h>
#include "shared/DispatchObject.h"

// @f4 0x1425e9090
namespace bnet {

// The common part of a bnet configuration entry (its observer list and the shared mutex at +0x78).
struct ConfigurationEntry {
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* mutex;
};

// Integer entry: the common part, then the name, the value's storage and its default.
struct ConfigurationEntryInteger : ConfigurationEntry {
    void* unk80;
    void* unk88;
    int32_t unk90;

    ConfigurationEntryInteger* bnet_ConfigurationEntryInteger_ctor(void* name, int32_t defaultValue, void* storage);
};

}  // namespace bnet

void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(void* entry);
extern const void* bnet_ConfigurationEntryInteger_vftable[];

// Builds the common part, then sets the integer entry's vtable and fields.
bnet::ConfigurationEntryInteger* bnet::ConfigurationEntryInteger::bnet_ConfigurationEntryInteger_ctor(void* name, int32_t defaultValue, void* storage)
{
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(this);
    vtable = bnet_ConfigurationEntryInteger_vftable;
    unk88 = storage;
    unk80 = name;
    unk90 = defaultValue;
    return this;
}

// @f4 0x1425e9690
extern const char bnet_ConfigurationEntry_vftable[];
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(DispatchObject* self);

void bnet_ConfigurationEntryInteger_dtor(DispatchObject* self)
{
    self->dispatch = bnet_ConfigurationEntry_vftable;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(self);
}

// @f4 0x1425ea470
// An object with a 32-bit integer at +0x90 (the pack places the function in bnet's configuration entries;
// written here as a plain member of a stand-in).
struct IntAt90
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	int m_value;  // 90

	float bnet_ConfigurationEntryInteger_GetFloatValue(bool* a_valid) const;
};

// Reports success and returns the integer as a float.
float IntAt90::bnet_ConfigurationEntryInteger_GetFloatValue(bool* a_valid) const
{
	*a_valid = true;
	return (float)m_value;
}

// @f4 0x1425ea4f0
namespace ns_bnet_ConfigurationEntryInteger_GetIntegerValue {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	unsigned int u90;
};

unsigned int bnet_ConfigurationEntryInteger_GetIntegerValue(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace ns_bnet_ConfigurationEntryInteger_GetIntegerValue

// @f4 0x1425ea530
namespace ns_bnet_ConfigurationEntryInteger_GetLongValue {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	int u90;
};

unsigned __int64 bnet_ConfigurationEntryInteger_GetLongValue(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace ns_bnet_ConfigurationEntryInteger_GetLongValue

// @f4 0x1425eab90
extern "C" void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(void* self);

extern "C" bool bnet_ConfigurationEntryInteger_SetValue_int(void* self, uint32_t value)
{
    ((uint32_t*)((uint8_t*)self + 0x90))[0] = value;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(self);
    return true;
}

// @f4 0x1425eabb0
extern "C" {
    void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(void* param_rcx);
}

struct bnet_ConfigurationEntryInteger_SetValue_float_Struct {
    uint8_t unk00[0x90];
    int32_t val;
    uint8_t unk94[0x1c];
};

uint8_t bnet_ConfigurationEntryInteger_SetValue_float(bnet_ConfigurationEntryInteger_SetValue_float_Struct* self, float param_xmm1)
{
    int32_t val = (int32_t)param_xmm1;
    self->val = val;

    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(self);

    return 1;
}

// @f4 0x1425eabd0
extern "C" void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(void* self);

extern "C" bool bnet_ConfigurationEntryInteger_SetValue_int64(void* self, uint32_t value)
{
    ((uint32_t*)((uint8_t*)self + 0x90))[0] = value;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(self);
    return true;
}
