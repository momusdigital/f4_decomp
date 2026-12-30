// Functions of bnet/ConfigurationEntryLong in the original source (src: PDB 1.10.155).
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

// @f4 0x1425e90f0
namespace bnet {

class ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor
{
public:
    ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor() throw();
    virtual ~ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor();

    char pad08[0x78];
};

class ConfigurationEntryLong : public ConfigurationEntryBase_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor
{
public:
    ConfigurationEntryLong(uint64_t a, uint64_t b, uint64_t c) throw();
    virtual ~ConfigurationEntryLong();

    uint64_t a;     // 0x80
    uint64_t c;     // 0x88
    uint64_t b;     // 0x90
};

ConfigurationEntryLong::ConfigurationEntryLong(uint64_t a, uint64_t b, uint64_t c) throw()
{
    this->c = c;
    this->a = a;
    this->b = b;
}

}

// @f4 0x1425e96a0
extern const char bnet_ConfigurationEntry_vftable[];
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(DispatchObject* self);

void bnet_ConfigurationEntryLong_dtor(DispatchObject* self)
{
    self->dispatch = bnet_ConfigurationEntry_vftable;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(self);
}

// @f4 0x1425ea480
// An object with a 64-bit integer at +0x90 (the pack places the function in bnet's configuration entries;
// written here as a plain member of a stand-in).
struct Int64At90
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
	long long m_value;  // 90

	float bnet_ConfigurationEntryLong_GetFloatValue(bool* a_valid) const;
};

// Reports success and returns the integer as a float.
float Int64At90::bnet_ConfigurationEntryLong_GetFloatValue(bool* a_valid) const
{
	*a_valid = true;
	return (float)m_value;
}

// @f4 0x1425ea500
namespace ns_bnet_ConfigurationEntryLong_GetIntegerValue {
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

unsigned int bnet_ConfigurationEntryLong_GetIntegerValue(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace ns_bnet_ConfigurationEntryLong_GetIntegerValue

// @f4 0x1425ea540
namespace ns_bnet_ConfigurationEntryLong_GetLongValue {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
};

unsigned __int64 bnet_ConfigurationEntryLong_GetLongValue(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace ns_bnet_ConfigurationEntryLong_GetLongValue

// @f4 0x1425eabf0
// Reasoned: stores a value (widened to 64 bits) and refreshes.
struct bnet_ConfigurationEntryLong_SetValue_int_Object
{
    void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(); // refreshes
    bool bnet_ConfigurationEntryLong_SetValue_int(int32_t value);

    uint8_t unk00[0x90];
    int64_t value; // 0x90
};

bool bnet_ConfigurationEntryLong_SetValue_int_Object::bnet_ConfigurationEntryLong_SetValue_int(int32_t v)
{
    value = v;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers();
    return true;
}

// @f4 0x1425eac10
extern "C" {
    void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(void* param);
}

struct bnet_ConfigurationEntryLong_SetValue_float_Struct {
    uint8_t unk00[0x90];
    int64_t val;
    uint8_t unk98[0x18];
};

uint8_t bnet_ConfigurationEntryLong_SetValue_float(bnet_ConfigurationEntryLong_SetValue_float_Struct* self, float param_xmm1)
{
    int64_t val = (int64_t)param_xmm1;
    self->val = val;

    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(self);

    return 1;
}

// @f4 0x1425eac30
namespace ns_bnet_ConfigurationEntryLong_SetValue_int64 {
// bnet::_impl::OneToManyObservable<bnet::ConfigurationEntry>::NotifyObservers // src: PDB 1.10.155
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(void* self);

// bnet::ConfigurationEntryLong // src: PDB 1.10.155
struct ConfigurationEntryLong
{
    char pad0[0x90];
    __int64 value;
};

// bnet::ConfigurationEntryLong::SetValue(__int64) // src: PDB 1.10.155
bool bnet_ConfigurationEntryLong_SetValue_int64(ConfigurationEntryLong* self, __int64 value)
{
    self->value = value;
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_NotifyObservers(self);
    return true;
}
}   // namespace ns_bnet_ConfigurationEntryLong_SetValue_int64
