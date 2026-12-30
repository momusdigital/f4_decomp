// Functions of bnet/ConfigurationEntryFloat in the original source (src: PDB 1.10.155).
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

// @f4 0x1425e9030
// src: PDB 1.10.155
namespace bnet {

class IDynamicVariableDeleter {};

class ConfigurationEntry {
public:
    const void* vtable_;  // offset 0
    char _pad[0x78];      // offset 8..0x7f
    void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(void);
};

class ConfigurationEntryFloat : public ConfigurationEntry {
    char* mName;              // offset 0x80
    IDynamicVariableDeleter* mDeleter;  // offset 0x88
    float mValue;             // offset 0x90
public:
    ConfigurationEntryFloat(char* name, float value, IDynamicVariableDeleter* deleter);
};

} // namespace bnet

extern const void* bnet_ConfigurationEntryFloat_vftable;

void __fastcall bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(void* thisPtr);

bnet::ConfigurationEntryFloat::ConfigurationEntryFloat(
    char* name,
    float value,
    bnet::IDynamicVariableDeleter* deleter
) {
    ConfigurationEntry::bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor();
    mName = name;
    mDeleter = deleter;
    mValue = value;
    vtable_ = &bnet_ConfigurationEntryFloat_vftable;
}

// @f4 0x1425e9680
extern const char bnet_ConfigurationEntry_vftable[];
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(DispatchObject* self);

void bnet_ConfigurationEntryFloat_dtor(DispatchObject* self)
{
    self->dispatch = bnet_ConfigurationEntry_vftable;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(self);
}

// @f4 0x1425ea460
namespace ns_bnet_ConfigurationEntryFloat_GetFloatValue {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	float f90;
};

float bnet_ConfigurationEntryFloat_GetFloatValue(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->f90;
}
}   // namespace ns_bnet_ConfigurationEntryFloat_GetFloatValue

// @f4 0x1425ea4e0
// Reasoned: the float at 0x90 as an integer; always reports success.
struct bnet_ConfigurationEntryFloat_GetIntegerValue_Object
{
    int32_t bnet_ConfigurationEntryFloat_GetIntegerValue(bool* ok) const;

    uint8_t unk00[0x90];
    float   value; // 0x90
};

int32_t bnet_ConfigurationEntryFloat_GetIntegerValue_Object::bnet_ConfigurationEntryFloat_GetIntegerValue(bool* ok) const
{
    *ok = true;
    return (int32_t)value;
}

// @f4 0x1425ea520
// An object with a float at +0x90 (the pack places the function in bnet::ConfigurationEntryFloat, virtual slot 8;
// written here as a plain member of a stand-in).
struct FloatAt90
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
	float m_value;  // 90

	unsigned int bnet_ConfigurationEntryFloat_GetLongValue(bool* a_valid) const;
};

// Reports success and returns the float truncated to an unsigned integer.
unsigned int FloatAt90::bnet_ConfigurationEntryFloat_GetLongValue(bool* a_valid) const
{
	*a_valid = true;
	return (unsigned int)m_value;
}

// @f4 0x1425eab30
namespace ns_bnet_ConfigurationEntryFloat_SetValue_int {
struct UnkStruct {
    uint8_t unk00[0x90];
    float unk90;
};

extern "C" {
    void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(UnkStruct* self);
}

bool bnet_ConfigurationEntryFloat_SetValue_int(UnkStruct* self, int32_t param_edx)
{
    self->unk90 = (float)param_edx;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(self);
    return true;
}
}   // namespace ns_bnet_ConfigurationEntryFloat_SetValue_int

// @f4 0x1425eab50
namespace ns_bnet_ConfigurationEntryFloat_SetValue_float {
struct UnkStruct {
    uint8_t unk00[0x90];
    float unk90;
};

extern "C" {
    void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(UnkStruct* self);
}

bool bnet_ConfigurationEntryFloat_SetValue_float(UnkStruct* self, float param_xmm1)
{
    self->unk90 = param_xmm1;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(self);
    return true;
}
}   // namespace ns_bnet_ConfigurationEntryFloat_SetValue_float

// @f4 0x1425eab70
namespace ns_bnet_ConfigurationEntryFloat_SetValue_int64 {
struct Object;

struct Object
{
	char pad00[0x90];
	float f90;
};

void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(float);

unsigned char bnet_ConfigurationEntryFloat_SetValue_int64(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->f90 = (float)((__int64)auiArg1);
	bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers((float)((__int64)auiArg1));
	return 1;
}
}   // namespace ns_bnet_ConfigurationEntryFloat_SetValue_int64
