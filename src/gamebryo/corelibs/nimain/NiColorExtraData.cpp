// Functions of gamebryo/corelibs/nimain/NiColorExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"
#include <new>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
#include "shared/NiColor.h"
#include "NiExtraData.h"
#include "types/NiRTTI.h"

// @f4 0x141bd0e80  gamebryo/corelibs/nimain/NiColorExtraData.cpp:54
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

void NiExtraData_CopyMembers();

void NiColorExtraData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	apArg1->u20 = apThis->u20;
	unsigned int u242 = apThis->u24;
	apArg1->u24 = u242;
}

// @f4 0x141bd0ec0  gamebryo/corelibs/nimain/NiColorExtraData.cpp:67
extern "C" {
    void NiExtraData_LoadBinary(void* self, void* stream);
    void NiColorA_LoadBinary(void* param1, void* param2);
}


void NiColorExtraData_LoadBinary(NiExtraData* self, void* stream) {
    NiExtraData_LoadBinary(self, stream);
    NiColorA_LoadBinary((uint8_t*)self + 0x18, stream);
}

// @f4 0x141bd0f00  gamebryo/corelibs/nimain/NiColorExtraData.cpp:73
void NiExtraData_LinkObject();

void NiColorExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141bd0f10  gamebryo/corelibs/nimain/NiColorExtraData.cpp:78
void NiExtraData_RegisterStreamables();

void NiColorExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141bd0f20  gamebryo/corelibs/nimain/NiColorExtraData.cpp:83
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Member member;

    void NiColorExtraData_SaveBinary(Arg* arg);
};

void NiExtraData_SaveBinary(Owner* owner, Arg* arg);
void NiColorA_SaveBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiColorExtraData_SaveBinary(Arg* arg)
{
    NiExtraData_SaveBinary(this, arg);
    NiColorA_SaveBinary(&member, arg);
}

// @f4 0x141bd1080  gamebryo/corelibs/nimain/NiColorExtraData.cpp:24
namespace ns_NiColorExtraData_ctor_NiColorA {
// A colour with four floating-point channels.  src: reasoned name
struct NiColor {
    float red;    // 0x00
    float green;  // 0x04
    float blue;   // 0x08
    float alpha;  // 0x0c
};

// The extra-data object carrying a colour.  src: RTTI
struct NiColorExtraData {
    void* vtable;         // 0x00
    uint8_t pad08[0x10];  // 0x08
    NiColor color;        // 0x18
};

// The derived vtable of the colour extra data.  src: RTTI
extern "C" char NiColorExtraData_vftable[];

// Initialises the base extra-data part.  src: traced callee
extern "C" void NiExtraData_ctor(void* self);

// Builds the colour extra data from the source colour.
// src: reasoned name
NiColorExtraData* NiColorExtraData_Construct(NiColorExtraData* self, const NiColor* kColorA)
{
    NiExtraData_ctor(self);
    self->vtable = NiColorExtraData_vftable;

    memset(&self->color, 0, sizeof(self->color));
    self->color.red = kColorA->red;
    self->color.green = kColorA->green;
    self->color.blue = kColorA->blue;
    self->color.alpha = kColorA->alpha;

    return self;
}
}   // namespace ns_NiColorExtraData_ctor_NiColorA

// @f4 0x141bd10e0  gamebryo/corelibs/nimain/NiColorExtraData.cpp:29
namespace ns_NiColorExtraData_ctor_NiColor {
// src: PC_PDB_2019 0x141bd10e0 (declaration types; members are read and written at byte offsets)
// NiColorExtraData::NiColorExtraData(class NiColor) (symbols file)

// src: RTTI
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f)
        : r(fR), g(fG), b(fB), a(fA)
    {
    }
};

// src: RTTI
class NiExtraData
{
public:
    NiExtraData();
    virtual ~NiExtraData();

    uint32_t m_uiRefCount;
    void* m_kName;
};

// src: RTTI
class NiColorExtraData : public NiExtraData
{
public:
    NiColorExtraData(NiColor kColor);
    virtual ~NiColorExtraData();

    void SetValue(const NiColor kColor)
    {
        m_kColor.r = kColor.r;
        m_kColor.g = kColor.g;
        m_kColor.b = kColor.b;
        m_kColor.a = 1.0f;
    }

    NiColorA m_kColor;
};

NiColorExtraData::NiColorExtraData(NiColor kColor)
{
    SetValue(kColor);
}
}   // namespace ns_NiColorExtraData_ctor_NiColor

// @f4 0x141bd1150  gamebryo/corelibs/nimain/NiColorExtraData.cpp:35
// src: REASONED copies the observed fields in order.
void CopyDword0To18And4To1CAnd8To20AndCTo24(uint32_t* dest, const uint32_t* src) {
    dest[6] = src[0];
    dest[7] = src[1];
    dest[8] = src[2];
    dest[9] = src[3];
}

// @f4 0x141bd1170  gamebryo/corelibs/nimain/NiColorExtraData.cpp:40
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void NiColorExtraData_SetValue_NiColor(TargetStruct* dest, SourceStruct* src)
{
    dest->unk18 = src->unk00;
    dest->unk1c = src->unk04;
    dest->unk20 = src->unk08;
}

// @f4 0x141bd1190  gamebryo/corelibs/nimain/NiColorExtraData.cpp:64
void NiColorExtraData_CreateObject();

void CreateNS_NiColorExtraData_Create(void)
{
    NiColorExtraData_CreateObject();
    return;
}

// @f4 0x141bd11a0  gamebryo/corelibs/nimain/NiColorExtraData.inl:18
uint64_t NiExtraData_ctor();

extern unsigned char NiColorExtraData_vftable[];
extern uint32_t NiColorA_BLACK;
extern uint32_t NiColorA_BLACK_g;
extern uint32_t NiColorA_BLACK_b;
extern uint32_t NiColorA_BLACK_a;

uint64_t NiColorExtraData_ctor(uint64_t self)
{
    NiExtraData_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiColorExtraData_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x20) = static_cast<uint64_t>(0);
    const uint32_t value5 = NiColorA_BLACK;
    *reinterpret_cast<uint32_t*>(self + 0x18) = value5;
    const uint32_t value7 = NiColorA_BLACK_g;
    *reinterpret_cast<uint32_t*>(self + 0x1c) = value7;
    const uint32_t value9 = NiColorA_BLACK_b;
    *reinterpret_cast<uint32_t*>(self + 0x20) = value9;
    const uint32_t value11 = NiColorA_BLACK_a;
    *reinterpret_cast<uint32_t*>(self + 0x24) = value11;
    return self;
}

// @f4 0x141bd1200
namespace ns_NiColorExtraData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (NiColorExtraData, vtable slot 0 is its scalar deleting destructor)
class NiColorExtraData
{
public:
	virtual ~NiColorExtraData() { NiExtraData_dtor(this); }

	void* NiColorExtraData_scalar_deleting_dtor(unsigned int flags);
};

void* NiColorExtraData::NiColorExtraData_scalar_deleting_dtor(unsigned int flags)
{
	this->NiColorExtraData::~NiColorExtraData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiColorExtraData_scalar_deleting_dtor

// @f4 0x141bd1260  gamebryo/corelibs/nimain/NiColorExtraData.h:26
namespace ns_NiColorExtraData_GetRTTI {
extern const NiRTTI NiColorExtraData_ms_RTTI;

class NiColorExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiColorExtraData::GetRTTI() const
{
    return &NiColorExtraData_ms_RTTI;
}
}   // namespace ns_NiColorExtraData_GetRTTI

// @f4 0x142aefee0  gamebryo/corelibs/nimain/NiColorExtraData.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiColorExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorExtraData type by name.  src: STRING "NiColorExtraData"
void init_NiColorExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiColorExtraData_ms_RTTI, "NiColorExtraData", &NiExtraData_ms_RTTI);
}
