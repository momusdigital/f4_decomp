// src/f4staging/f4blk_141c60000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141c6a060
namespace f4m_141c6a060 {
struct ObjectStream;
struct ParticleSystem;
struct NiPSysSpawnModifier;

struct ParticleModifier
{
    void* dispatch;
    uint32_t references;
    const char* name;
    uint32_t order;
    ParticleSystem* target;
    bool active;
};

struct AgeDeathModifier : ParticleModifier
{
    bool spawnOnDeath;
    NiPSysSpawnModifier* spawnModifier;
};

void FUN_141c64ee0(ParticleModifier* modifier, ObjectStream* stream);
NiPSysSpawnModifier* FUN_141bba1a0(ObjectStream* stream);

void FUN_141c6a060(AgeDeathModifier* modifier, ObjectStream* stream)
{
    FUN_141c64ee0(modifier, stream);
    modifier->spawnModifier = FUN_141bba1a0(stream);
}
}   // namespace f4m_141c6a060

// @f4 0x141c6a0a0
namespace f4m_141c6a0a0 {
void FUN_141c64f10();

void FUN_141c6a0a0(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141c6a0a0

// @f4 0x141c6a0b0
namespace f4m_141c6a0b0 {
class OutputStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t Write(const void* data, uint64_t size);

    uint64_t position;
};

class SaveContext {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void WriteObject(void* object);

    uint8_t unk008[0x398];
    OutputStream* stream;
};

struct SavedNode;
void FUN_141c64f60(SavedNode* node, SaveContext* context);

struct SavedNode {
    void FUN_141c6a0b0(SaveContext* context);

    uint8_t unk00[0x30];
    uint8_t mode;
    uint8_t unk31[7];
    void* child;
};

// Saves the node: base data, the mode byte, then the child link.
void SavedNode::FUN_141c6a0b0(SaveContext* context) {
    FUN_141c64f60(this, context);
    {
        uint8_t value = mode;
        OutputStream* stream = context->stream;
        stream->position += stream->Write(&value, 1);
    }
    context->WriteObject(child);
}
}   // namespace f4m_141c6a0b0

// @f4 0x141c6a120
namespace f4m_141c6a120 {
// NiPSysAgeDeathModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches, the spawn-on-death flag is the same and both spawn
// modifiers are equal (or both missing).
struct NiPSysAgeDeathModifier
{
	char pad00[0x30];
	bool spawnOnDeath;        // +0x30
	char pad31[7];
	NiObject* spawnModifier;  // +0x38
};

bool FUN_141c64ff0(NiPSysAgeDeathModifier* self, NiPSysAgeDeathModifier* other);

bool FUN_141c6a120(NiPSysAgeDeathModifier* self, NiPSysAgeDeathModifier* other)
{
	if (!FUN_141c64ff0(self, other))
		return false;
	if (other->spawnOnDeath != self->spawnOnDeath)
		return false;
	if (other->spawnModifier && !self->spawnModifier || !other->spawnModifier && self->spawnModifier)
		return false;
	if (other->spawnModifier && self->spawnModifier && !other->spawnModifier->IsEqual(self->spawnModifier))
		return false;
	return true;
}
}   // namespace f4m_141c6a120

// @f4 0x141c6a1a0
namespace f4m_141c6a1a0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_141c6a1a0
{
    explicit ScopedMemoryContext_141c6a1a0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141c6a1a0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

// Stand-in for NiPSysCollider base (src: RTTI); its constructor is FUN_141c65180.
class NiPSysModifier_FUN_141c65180
{
public:
    NiPSysModifier_FUN_141c65180() throw();
    virtual ~NiPSysModifier_FUN_141c65180();

    char pad08[0x30 - 0x8];
};

struct Ptr_141c6a1a0 { Ptr_141c6a1a0() throw() : p(0) {} void* p; };

// src: RTTI (class name)
class NiPSysAgeDeathModifier : public NiPSysModifier_FUN_141c65180
{
public:
    NiPSysAgeDeathModifier() throw() : spawnOnDeath(false), spawnModifier(0) {}
    virtual ~NiPSysAgeDeathModifier();

    bool spawnOnDeath;      // 0x30
    void* spawnModifier; // 0x38
};

NiPSysAgeDeathModifier* FUN_141c6a1a0()
{
    ScopedMemoryContext_141c6a1a0 scope(0x3e);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x40, 0, false);
    return memory ? new (memory) NiPSysAgeDeathModifier() : 0;
}
}   // namespace f4m_141c6a1a0

// @f4 0x141c6a260
namespace f4m_141c6a260 {
extern uint8_t DAT_142e28818[];
uint64_t FUN_141b41d40(uint64_t);
void FUN_141c651d0(uint64_t, uint64_t, uint64_t);
void FUN_141b41e60(uint64_t);

uint64_t *
FUN_141c6a260(uint64_t *argument1,uint64_t argument2,uint8_t argument3,uint64_t argument4)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];
  
  value1 = FUN_141b41d40((uint64_t)(auStackX_8));
  FUN_141c651d0((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(0));
  FUN_141b41e60((uint64_t)(auStackX_8));
  *(uint8_t *)(argument1 + 6) = argument3;
  *argument1 = (uint64_t)DAT_142e28818;
  argument1[7] = argument4;
  return argument1;
}
}   // namespace f4m_141c6a260

// @f4 0x141c6a460
namespace f4m_141c6a460 {
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.


void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
void FUN_141c65080(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct Owner_141c6a460 {
    char pad00[0x38];
    NiObject* field;   // +0x38
};

void FUN_141c6a460(Owner_141c6a460* self, NiCloningProcess* cloning)
{
    FUN_141c65080((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner_141c6a460* dest = (Owner_141c6a460*)clone;
    if (self->field) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->field, fieldClone);
        dest->field = cloned ? fieldClone : self->field;
    }
}
}   // namespace f4m_141c6a460

// @f4 0x141c6a570
namespace f4m_141c6a570 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned char u30;
	char pad31[0x7];
	unsigned __int64 u38;
};
extern void* DAT_142e28818[];
void FUN_141c65180(Object* apThis);

Object* FUN_141c6a570(Object* apThis)
{
	FUN_141c65180(apThis);
	apThis->pVtable = DAT_142e28818;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_141c6a570

// @f4 0x141c6a5b0
namespace f4m_141c6a5b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c6a1a0();

void FUN_141c6a5b0(void)
{
    FUN_141c6a1a0();
    return;
}
}   // namespace f4m_141c6a5b0

// @f4 0x141c6a5d0
namespace f4m_141c6a5d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c6a5d0(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c6a5d0

// @f4 0x141c6a640
namespace f4m_141c6a640 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bfd0;

class NiPSysAgeDeathModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysAgeDeathModifier::GetRTTI() const
{
    return &DAT_145c0bfd0;
}
}   // namespace f4m_141c6a640

// @f4 0x141c6a650
namespace f4m_141c6a650 {
struct Self141c6a650 {
    void* f000; void* f008;
    float value;
};

// src: reasoned - float accessor at offset 0x10
float FUN_141c6a650(Self141c6a650* self)
{
    return self->value;
}
}   // namespace f4m_141c6a650

// @f4 0x141c6a790
namespace f4m_141c6a790 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
};

void FUN_141c64e00();

void FUN_141c6a790(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	unsigned int v0 = apThis->u50;
	apArg1->u50 = v0;
}
}   // namespace f4m_141c6a790

// @f4 0x141c6a7e0
namespace f4m_141c6a7e0 {
// NiPSysBombModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, the bomb object link, the axis, decay, delta-v and decay/symmetry types.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void FUN_141bb9fe0(NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);
struct NiPSysBombModifier
{
	char pad00[0x38];
	NiPoint3 bombAxis;      // +0x38
	float decay;            // +0x44
	float deltaV;           // +0x48
	uint32_t decayType;     // +0x4C
	uint32_t symmetryType;  // +0x50
};

void FUN_141c64e40(NiPSysBombModifier* self, NiStream* stream);

void FUN_141c6a7e0(NiPSysBombModifier* self, NiStream* stream)
{
	FUN_141c64e40(self, stream);
	FUN_141bb9fe0(stream);
	FUN_141b8f960(&self->bombAxis, stream);
	StreamRead(stream, &self->decay, 4);
	StreamRead(stream, &self->deltaV, 4);
	StreamRead(stream, &self->decayType, 4);
	StreamRead(stream, &self->symmetryType, 4);
}
}   // namespace f4m_141c6a7e0

// @f4 0x141c6a8a0
namespace f4m_141c6a8a0 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
};

unsigned __int64 FUN_141c64ee0();
unsigned __int64 FUN_141bba1a0(unsigned __int64);

void FUN_141c6a8a0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_141c64ee0();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_141bba1a0(auiArg1);
	unsigned __int64 v1 = r1;
	apThis->u30 = v1;
}
}   // namespace f4m_141c6a8a0

// @f4 0x141c6a8e0
namespace f4m_141c6a8e0 {
void FUN_141c64f10();

void FUN_141c6a8e0(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141c6a8e0

// @f4 0x141c6a8f0
namespace f4m_141c6a8f0 {
uint64_t FUN_141c64f60();
class DispatchInterface141c6a8f0_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_141b8f9f0(uint64_t, uint64_t);
class DispatchInterface141c6a8f0_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c6a8f0_68 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c6a8f0_86 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c6a8f0_a4 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c6a8f0(uint64_t arg1, uint64_t arg2)
{
    FUN_141c64f60();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    reinterpret_cast<DispatchInterface141c6a8f0_24*>(arg2)->Invoke(value3);
    FUN_141b8f9f0(arg1 + 0x38, arg2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c6a8f0_4a*>(value6)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult4);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c6a8f0_68*>(value10)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult5);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c6a8f0_86*>(value14)->Invoke(arg1 + 0x4c, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult6);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141c6a8f0_a4*>(value18)->Invoke(arg1 + 0x50, 4);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult7);
    return callResult7;
}
}   // namespace f4m_141c6a8f0

// @f4 0x141c6ab60
namespace f4m_141c6ab60 {
class NiAVObject;
class NiPSysModifier;

BSFixedString* FUN_141b41d40(BSFixedString* str, const char* text);
void FUN_141b41e60(BSFixedString* str) throw();
void FUN_141c651d0(NiPSysModifier* modifier, const BSFixedString& name, uint32_t order) throw();

struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

// The abstract particle-system modifier base; its constructor is out of line.
class __declspec(novtable) NiPSysModifier
{
public:
    NiPSysModifier(const char* name, uint32_t order)
    {
        BSFixedString fixedName;
        FUN_141c651d0(this, *FUN_141b41d40(&fixedName, name), order);
        FUN_141b41e60(&fixedName);
    }
    virtual ~NiPSysModifier();
    char modifierData[0x28];
};

class NiPSysBombModifier : public NiPSysModifier
{
public:
    enum DecayType {
        NONE,
        LINEAR,
        EXPONENTIAL
    };
    enum SymmType {
        SPHERICAL,
        CYLINDRICAL,
        PLANAR
    };

    NiPSysBombModifier(const char* name, NiAVObject* bombObject, NiPoint3 bombAxis, float decay, float deltaV,
                       DecayType decayType, SymmType symmType);
    virtual ~NiPSysBombModifier();

    NiAVObject* bombObject;
    NiPoint3 bombAxis;
    float decay;
    float deltaV;
    DecayType decayType;
    SymmType symmType;
};

// src: RTTI (NiPSysBombModifier vtable); Gamebryo's ORDER_FORCE is 4000
NiPSysBombModifier::NiPSysBombModifier(const char* name, NiAVObject* bombObject, NiPoint3 bombAxis, float decay,
                                       float deltaV, DecayType decayType, SymmType symmType)
    : NiPSysModifier(name, 4000), bombObject(bombObject), bombAxis(bombAxis), decay(decay), deltaV(deltaV),
      decayType(decayType), symmType(symmType)
{
}
}   // namespace f4m_141c6ab60
