// src/f4staging/f4blk_141c60000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <atomic>
#include <intrin.h>
#include "NiRefObject.h"
#include <stddef.h>

// @f4 0x141c640b0
namespace f4m_141c640b0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

class NiObject_FUN_141bd3000 {
public:
    NiObject_FUN_141bd3000() throw();
    virtual void Unk00();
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
};

struct DataTail {
    void* first;
    void* second;
    uint32_t count;
    DataTail() : first(0), second(0), count(0) {}
};

class NiPSysData : public NiObject_FUN_141bd3000 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    NiPSysData() {}
    virtual ~NiPSysData() {}
    DataTail tail; // +0x90
    uint32_t pad;
};

NiPSysData* FUN_141c640b0()
{
    ContextSave context(0x3e);
    NiPSysData* data = new NiPSysData();
    context.Restore();
    return data;
}
}   // namespace f4m_141c640b0

// @f4 0x141c642b0
namespace f4m_141c642b0 {
extern uint8_t DAT_142e27528[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);
extern void FUN_141b3d920(uint64_t);
extern void FUN_141bd30b0(uint64_t);

void FUN_141c642b0(uint64_t *argument1)
{
  uint64_t value1;

  value1 = argument1[0x12];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e27528);
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  FUN_141b3d920((uint64_t)(argument1[0x13]));
  FUN_141bd30b0((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141c642b0

// @f4 0x141c64320
namespace f4m_141c64320 {
struct Object;

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_141c64320(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u90;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u90 = auiArg1;
}
}   // namespace f4m_141c64320

// @f4 0x141c64390
namespace f4m_141c64390 {
uint64_t FUN_141b3d920(uint64_t);

uint64_t FUN_141c64390(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    const uint64_t callResult1 = FUN_141b3d920(value1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = arg2;
    return callResult1;
}
}   // namespace f4m_141c64390

// @f4 0x141c643d0
namespace f4m_141c643d0 {
// src: modding community (Gamebryo NiParticleInfo: velocity, age, life span, last update, generation, code; 32 bytes)
struct NiParticleInfo {
    NiParticleInfo& operator=(const NiParticleInfo& other)
    {
        velocity[0] = other.velocity[0];
        velocity[1] = other.velocity[1];
        velocity[2] = other.velocity[2];
        age = other.age;
        lifeSpan = other.lifeSpan;
        lastUpdate = other.lastUpdate;
        generation = other.generation;
        code = other.code;
        unk1C = other.unk1C;
        unk1E = other.unk1E;
        return *this;
    }

    float velocity[3];    // 00
    float age;            // 0C
    float lifeSpan;       // 10
    float lastUpdate;     // 14
    uint16_t generation;  // 18
    uint16_t code;        // 1A
    uint16_t unk1C;
    uint16_t unk1E;
};

// src: RTTI (.?AVNiPSysData@@); fields from this function, names from the modding community (Gamebryo)
class NiPSysData {
public:
    virtual ~NiPSysData();

    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;              // 14
    uint16_t unk16;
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
    NiParticleInfo* particleInfo;      // 90
    float* rotationSpeeds;             // 98
};

void FUN_141bd3770(NiPSysData* data, uint16_t index);  // NiParticlesData::RemoveParticle

// src: modding community (NiParticlesData::RemoveParticle, slot 42, overridden by NiPSysData) and RTTI. Removes the
// particle at index by moving the last particle's data into its place.
void RemoveParticle(NiPSysData* data, uint16_t index)
{
    uint16_t last = data->activeCount - 1;
    FUN_141bd3770(data, index);
    if (index != last) {
        data->particleInfo[index] = data->particleInfo[last];
        if (data->rotationSpeeds) {
            data->rotationSpeeds[index] = data->rotationSpeeds[last];
        }
    }
}
}   // namespace f4m_141c643d0

// @f4 0x141c644a0
namespace f4m_141c644a0 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern "C" const NiPoint3 DAT_145c08da0;  // Zero position.

class NiParticlesData {
public:
    virtual ~NiParticlesData();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void RemoveParticle(unsigned short index);

private:
    char m_objectAndVertexCounts[0xC];

protected:
    unsigned short m_usActive;

private:
    char m_geometryState[0x22];

protected:
    NiPoint3* m_pkVertex;

private:
    char m_vertexAndParticleArrays[0x50];
};

class NiPSysData : public NiParticlesData {
public:
    virtual void ResolveAddedParticles();

private:
    void* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

// src: PC_PDB_2019 0x141c644a0
void NiPSysData::ResolveAddedParticles() {
    if (m_usActive < m_usAddedParticlesBase) {
        unsigned short index = m_usActive;
        m_usActive = m_usAddedParticlesBase + m_usNumAddedParticles;
        for (; index < m_usAddedParticlesBase; ++index) {
            if (m_usActive <= m_usAddedParticlesBase)
                break;
            RemoveParticle(index);
        }
        if (index < m_usAddedParticlesBase)
            m_usActive = index;

        for (unsigned int position = m_usAddedParticlesBase; position < m_usActive; ++position)
            m_pkVertex[position] = DAT_145c08da0;
    } else {
        m_usActive += m_usNumAddedParticles;
    }
    m_usNumAddedParticles = 0;
    m_usAddedParticlesBase = m_usActive;
}
}   // namespace f4m_141c644a0

// @f4 0x141c645a0
namespace f4m_141c645a0 {
struct Object
{
	void** pVtable;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned int ua0;
};
extern void* DAT_142e27528[];
void FUN_141bd3000(Object* apThis);

Object* FUN_141c645a0(Object* apThis)
{
	FUN_141bd3000(apThis);
	apThis->pVtable = DAT_142e27528;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	return apThis;
}
}   // namespace f4m_141c645a0

// @f4 0x141c645e0
namespace f4m_141c645e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c640b0();

void FUN_141c645e0(void)
{
    FUN_141c640b0();
    return;
}
}   // namespace f4m_141c645e0

// @f4 0x141c64640
namespace f4m_141c64640 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct NiPSysData;  // src: PDB 1.10.155

void FUN_141c642b0(NiPSysData* obj);                    // NiPSysData::~NiPSysData
void FUN_141b0f2e0(void* cbuffer, void* ptr, bool shouldFree);  // MemoryManager::Deallocate
void FUN_141b0f450(void* cbuffer, unsigned* fence);     // MemoryManager::UpdateInitState

// NiPSysData::`scalar deleting destructor' (virtual slot 0)  // src: PDB 1.10.155
NiPSysData* FUN_141c64640(NiPSysData* self, int flags)
{
    FUN_141c642b0(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141c64640

// @f4 0x141c646a0
namespace f4m_141c646a0 {
class NiParticlesData {
public:
    virtual ~NiParticlesData();

    uint8_t pad08[0x0A];
    unsigned short m_usVertices;
    unsigned short m_usActiveVertices;
    uint8_t pad16[0x7A];
};

class NiPSysData : public NiParticlesData {
public:
    virtual unsigned short AddParticle();

    void* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

// src: PC_PDB_2019 0x141c646a0
unsigned short NiPSysData::AddParticle() {
    if (m_usNumAddedParticles == 0) {
        m_usAddedParticlesBase = m_usActiveVertices;
        if (m_usAddedParticlesBase < m_usVertices) {
            m_usNumAddedParticles = 1;
            return m_usAddedParticlesBase;
        }
    } else if (m_usAddedParticlesBase + m_usNumAddedParticles < m_usVertices) {
        return static_cast<unsigned short>(m_usAddedParticlesBase + m_usNumAddedParticles++);
    }

    return 0xFFFF;
}
}   // namespace f4m_141c646a0

// @f4 0x141c64700
namespace f4m_141c64700 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bee0;

class NiPSysData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysData::GetRTTI() const
{
    return &DAT_145c0bee0;
}
}   // namespace f4m_141c64700

// @f4 0x141c64710
namespace f4m_141c64710 {
struct Object;

struct Object
{
	char pad00[0x8c];
	unsigned short u8c;
};



unsigned int FUN_141c64710(Object* apThis)
{

	return (apThis->u8c >> 1) & 1;
}
}   // namespace f4m_141c64710

// @f4 0x141c64720
namespace f4m_141c64720 {
struct Object;

struct Object
{
	char pad00[0x8c];
	unsigned short u8c;
};



unsigned int FUN_141c64720(Object* apThis)
{

	return (apThis->u8c >> 8) & 1;
}
}   // namespace f4m_141c64720

// @f4 0x141c64730
namespace f4m_141c64730 {
struct Object;

struct Object
{
	char pad00[0x8c];
	unsigned short u8c;
};



unsigned int FUN_141c64730(Object* apThis)
{

	return apThis->u8c & 1;
}
}   // namespace f4m_141c64730

// @f4 0x141c64740
namespace f4m_141c64740 {
struct Self141c64740 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; int f078;
    float value;
};

// src: reasoned - float accessor at offset 0x7c
void FUN_141c64740(Self141c64740* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c64740

// @f4 0x141c64750
namespace f4m_141c64750 {
// FUN_141c64750: sets or clears flag 0x2 of the 16-bit flags at +0x8C.
// src: reasoned (name unknown)
struct Object_141c64750 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint32_t unk88;  // 88
    uint16_t flags;  // 8C

    void FUN_141c64750(bool a_set);
};

void Object_141c64750::FUN_141c64750(bool a_set)
{
    if (a_set) {
        flags |= 0x2;
    } else {
        flags &= ~0x2;
    }
}
}   // namespace f4m_141c64750

// @f4 0x141c64770
namespace f4m_141c64770 {
// FUN_141c64770: sets the float at +0x80.
// src: reasoned (name unknown)
struct Object_141c64770 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    float    value;  // 80

    void FUN_141c64770(float a_value);
};

void Object_141c64770::FUN_141c64770(float a_value)
{
    value = a_value;
}
}   // namespace f4m_141c64770

// @f4 0x141c64780
namespace f4m_141c64780 {
// FUN_141c64780: sets or clears flag 0x100 of the 16-bit flags at +0x8C.
// src: reasoned (name unknown)
struct Object_141c64780 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint32_t unk88;  // 88
    uint16_t flags;  // 8C

    void FUN_141c64780(bool a_set);
};

void Object_141c64780::FUN_141c64780(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}
}   // namespace f4m_141c64780

// @f4 0x141c647a0
namespace f4m_141c647a0 {
// FUN_141c647a0: sets the float at +0x84.
// src: reasoned (name unknown)
struct Object_141c647a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint32_t unk80;  // 80
    float    value;  // 84

    void FUN_141c647a0(float a_value);
};

void Object_141c647a0::FUN_141c647a0(float a_value)
{
    value = a_value;
}
}   // namespace f4m_141c647a0

// @f4 0x141c647b0
namespace f4m_141c647b0 {
// FUN_141c647b0: sets the float at +0x88.
// src: reasoned (name unknown)
struct Object_141c647b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    float    value;  // 88

    void FUN_141c647b0(float a_value);
};

void Object_141c647b0::FUN_141c647b0(float a_value)
{
    value = a_value;
}
}   // namespace f4m_141c647b0

// @f4 0x141c647c0
namespace f4m_141c647c0 {
// FUN_141c647c0: sets or clears flag bit 0 of the 16-bit flags at +0x8c.

struct FlaggedNode
{
    void FUN_141c647c0(bool a_set);

    unsigned char pad00[0x8c];
    uint16_t flags;
};

void FlaggedNode::FUN_141c647c0(bool a_set)
{
    if (a_set) {
        flags |= 1;
    } else {
        flags &= 0xfffe;
    }
}
}   // namespace f4m_141c647c0

// @f4 0x141c647e0
namespace f4m_141c647e0 {
struct Object;
struct Arg1;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x50];
	Member50_Object k50;
};

struct Member50_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x50];
	Member50_Arg1 k50;
};

void FUN_141c1f7e0();
void FUN_141b41ed0(void*, void*);

void FUN_141c647e0(Object* apThis, Arg1* apArg1)
{
	FUN_141c1f7e0();
	FUN_141b41ed0(&apArg1->k50, &apThis->k50);
}
}   // namespace f4m_141c647e0

// @f4 0x141c64820
namespace f4m_141c64820 {
// NiPSysModifierCtlr::LoadBinary (vtable slot 27): loads the base
// controller data, then the modifier name (old or new string format).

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
struct NiFixedString
{
	const char* data;
};

struct NiPSysModifierCtlr
{
	char pad00[0x50];
	NiFixedString modifierName;  // +0x50
};

void FUN_141c1f850(NiPSysModifierCtlr* self, NiStream* stream);
void FUN_141bb9a50(NiStream* stream, NiFixedString* str);
void FUN_141bb9b80(NiStream* stream, NiFixedString* str);

void FUN_141c64820(NiPSysModifierCtlr* self, NiStream* stream)
{
	FUN_141c1f850(self, stream);
	if (stream->fileVersion < 0x14010001)
		FUN_141bb9b80(stream, &self->modifierName);
	else
		FUN_141bb9a50(stream, &self->modifierName);
}
}   // namespace f4m_141c64820

// @f4 0x141c64870
namespace f4m_141c64870 {
void FUN_141c1f8b0();

void FUN_141c64870(void)
{
    FUN_141c1f8b0();
    return;
}
}   // namespace f4m_141c64870

// @f4 0x141c64880
namespace f4m_141c64880 {
void FUN_141c1f8c0();

void FUN_141c64880(void)
{
    FUN_141c1f8c0();
    return;
}
}   // namespace f4m_141c64880

// @f4 0x141c64890
namespace f4m_141c64890 {
struct Object;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x50];
	Member50_Object k50;
};

void FUN_141c1f910();
void FUN_141bb9af0(unsigned __int64, void*);

void FUN_141c64890(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141c1f910();
	FUN_141bb9af0(auiArg1, &apThis->k50);
}
}   // namespace f4m_141c64890

// @f4 0x141c648d0
namespace f4m_141c648d0 {
// NiPSysModifierCtlr::IsEqual (vtable slot 31): equal when the base
// controller data matches, both interpolators are equal (or both missing) and
// both name the same modifier.
struct NiObject
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30();
	virtual bool IsEqual(NiObject* other);  // slot 31
};
struct NiPSysModifierCtlr
{
	char pad00[0x50];
	const char* modifierName;  // +0x50
	NiObject* interpolator;    // +0x58
};

bool FUN_141c1f950(NiPSysModifierCtlr* self, NiPSysModifierCtlr* other);

bool FUN_141c648d0(NiPSysModifierCtlr* self, NiPSysModifierCtlr* other)
{
	if (!FUN_141c1f950(self, other))
		return false;
	if (self->interpolator && !other->interpolator || !self->interpolator && other->interpolator)
		return false;
	if (self->interpolator && other->interpolator && !self->interpolator->IsEqual(other->interpolator))
		return false;
	if (self->modifierName != other->modifierName)
		return false;
	return true;
}
}   // namespace f4m_141c648d0

// @f4 0x141c64950
namespace f4m_141c64950 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_141ba6950(uint64_t);
class DispatchInterface141c64950_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142e276c8[];

uint64_t FUN_141c64950(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x50) = reinterpret_cast<uintptr_t>(DAT_142e276c8);
    FUN_141b41e60((arg1 + 0x50));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (value3 == 0) {
        return FUN_141ba6950(arg1);
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return FUN_141ba6950(arg1);
    }
    reinterpret_cast<DispatchInterface141c64950_2f*>(value3)->Invoke();
    return FUN_141ba6950(arg1);
}
}   // namespace f4m_141c64950

// @f4 0x141c649a0
namespace f4m_141c649a0 {
// src: PC_PDB_2019 0x141c649a0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (member); two fixed strings are equal when they hold the same pooled string
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};

// src: PDB 1.10.155 (the smart pointer's member and its conversion)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (list item members; the list's head, GetHeadPos; the pointer list's GetNext)
template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    void* GetHeadPos() const { return m_pkHead; }

    // the element at the position, which then moves on to the next item
    const T& GetNext(void*& position) const
    {
        const T& current = static_cast<NiTListItem<T>*>(position)->m_element;
        position = static_cast<NiTListItem<T>*>(position)->m_pkNext;
        return current;
    }

private:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (the virtual destructor)
class NiObject
{
public:
    virtual ~NiObject();

protected:
    unsigned int m_uiRefCount;
};

class NiObjectNET : public NiObject
{
};

// src: PDB 1.10.155 (member, GetName)
class NiPSysModifier : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

private:
    BSFixedString m_kName;
};

// src: PDB 1.10.155 (member, GetModifierByName and its parameter); the base classes in between are not touched
class NiParticleSystem : public NiObjectNET
{
public:
    // the first modifier with the name, or none
    NiPSysModifier* GetModifierByName(const BSFixedString& kName)
    {
        void* position = m_kModifierList.GetHeadPos();
        while (position)
        {
            NiPSysModifier* modifier = m_kModifierList.GetNext(position);
            if (modifier && modifier->GetName() == kName)
                return modifier;
        }
        return 0;
    }

private:
    uint8_t unknown010[0x160];
    NiTPointerList<NiPointer<NiPSysModifier> > m_kModifierList;
};

// src: PDB 1.10.155 (member, SetTarget and its parameter)
class NiTimeController : public NiObject
{
public:
    virtual void SetTarget(NiObjectNET* pkTarget);

protected:
    uint8_t unknown010[0x28];
    NiObjectNET* m_pkTarget;
    uint8_t unknown040[0x8];
};

class NiInterpController : public NiTimeController
{
};

class NiSingleInterpController : public NiInterpController
{
private:
    uint8_t unknown048[0x8];
};

// src: PDB 1.10.155 (members, SetTarget, GetModifierPointerFromName)
class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    virtual void SetTarget(NiObjectNET* pkTarget);

    void GetModifierPointerFromName()
    {
        m_pkModifier = static_cast<NiParticleSystem*>(m_pkTarget)->GetModifierByName(m_kModifierName);
    }

private:
    BSFixedString m_kModifierName;
    NiPSysModifier* m_pkModifier;
};

// Sets the target and, when there is one, finds the target particle system's modifier this controller drives by its
// name.
void NiPSysModifierCtlr::SetTarget(NiObjectNET* pkTarget)
{
    m_pkModifier = 0;

    NiSingleInterpController::SetTarget(pkTarget);

    if (m_pkTarget)
        GetModifierPointerFromName();
}
}   // namespace f4m_141c649a0

// @f4 0x141c64a10
namespace f4m_141c64a10 {
class NiPSysEmitterCtlr;

void FUN_141c64a10(NiPSysEmitterCtlr*)
{
}
}   // namespace f4m_141c64a10

// @f4 0x141c64a20
namespace f4m_141c64a20 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void* FUN_141b41fe0(void*);

void FUN_141c64a20(Object* apArg1)
{
    FUN_141b41fe0(&apArg1->m50);
}
}   // namespace f4m_141c64a20

// @f4 0x141c64a30
namespace f4m_141c64a30 {
// One 0x18-byte entry of a pointer-keyed hash table: the key, the value it maps
// to and the next entry of the same bucket chain.  src: reasoned name
struct HashEntry {
    uint64_t key;     // 0x00
    uint64_t value;   // 0x08
    HashEntry* next;  // 0x10
};

// The hash table the lookup walks: the bucket count, the end of every chain and
// the bucket array.  src: reasoned name
struct HashTable {
    uint32_t unknown00;     // 0x00
    uint32_t unknown04;     // 0x04
    uint32_t unknown08;     // 0x08
    uint32_t bucketCount;   // 0x0c
    uint64_t unknown10;     // 0x10
    HashEntry* chainEnd;    // 0x18
    uint64_t unknown20;     // 0x20
    HashEntry* buckets;     // 0x28
};

// The object looked up in the table; only the two pointer fields the function
// touches are modelled.  src: reasoned name
struct TableObject {
    unsigned char unknown00[0x38];  // 0x00
    TableObject* linked;            // 0x38
    unsigned char unknown40[0x18];  // 0x40
    TableObject* owner;             // 0x58
};

extern "C" void FUN_141c1fad0(TableObject* object, HashTable* table);
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

// Finds the entry with the key inside the bucket the hash selects.  src: reasoned name
static inline HashEntry* HashTable_Find(HashTable* table, uint64_t key, uint32_t hash)
{
    HashEntry* result = 0;
    if (table->buckets != 0) {
        HashEntry* entry = &table->buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->chainEnd);
        }
    }
    return result;
}

// Points the object's owner at the object registered for it, or at itself.
// src: RTTI (NiPSysModifierCtlr vtable slot 32), reasoned name
void NiPSysModifierCtlr_ResolveOwner(TableObject* object, HashTable* table)
{
    FUN_141c1fad0(object, table);

    uint32_t hash;
    uint64_t value = 0;
    FUN_141b10830(&hash, (uint64_t)object, 0);

    HashEntry* entry = HashTable_Find(table, (uint64_t)object, hash);
    if (entry != 0)
        value = entry->value;

    TableObject* owner = (TableObject*)value;
    if (object->linked != 0 && owner->linked != 0) {
        uint64_t ownerKey = (uint64_t)object->owner;
        FUN_141b10830(&hash, ownerKey, 0);
        HashEntry* ownerEntry = HashTable_Find(table, ownerKey, hash);
        if (ownerEntry != 0)
            value = ownerEntry->value;
        owner->owner = (TableObject*)value;
    }
}
}   // namespace f4m_141c64a30

// @f4 0x141c64b40
namespace f4m_141c64b40 {
class BSFixedString
{
    const char* pData;
public:
    bool operator==(const BSFixedString& other) const {return pData==other.pData;}
};
class NiPSysModifier
{
    unsigned char objectLayout[16];
    BSFixedString m_kName;
public:
    const BSFixedString& GetName() const {return m_kName;}
};
template<class T> class ModifierPointerList
{
    struct Node {Node* next;Node* previous;T value;};
    Node* head;
public:
    typedef Node* Position;
    Position GetHeadPos() const {return head;}
    T& GetNext(Position& position) const {T& value=position->value;position=position->next;return value;}
};
class NiParticleSystem
{
    unsigned char particleLayout[368];
    ModifierPointerList<NiPSysModifier*> m_kModifiers;
public:
    NiPSysModifier* GetModifierByName(const BSFixedString& name) const
    {
        ModifierPointerList<NiPSysModifier*>::Position position=m_kModifiers.GetHeadPos();
        while(position) {
            NiPSysModifier* modifier=m_kModifiers.GetNext(position);
            if(modifier && modifier->GetName()==name) return modifier;
        }
        return 0;
    }
};
class NiStream;
class NiSingleInterpController
{
    unsigned char beforeTarget[48];
protected:
    NiParticleSystem* m_pkTarget;
    unsigned char interpolatorLayout[16];
public:
    virtual void PostLinkObject(NiStream&);
};
class NiPSysModifierCtlr : public NiSingleInterpController
{
    BSFixedString m_kModifierName;
    NiPSysModifier* m_pkModifier;
public:
    virtual void PostLinkObject(NiStream& kStream);
};
extern void FUN_141b94e70(NiPSysModifierCtlr*,NiStream&);
// src: PC_PDB_2019 0x141c64b40
void NiPSysModifierCtlr::PostLinkObject(NiStream& kStream)
{
    FUN_141b94e70(this,kStream);
    if(m_pkTarget) m_pkModifier=m_pkTarget->GetModifierByName(m_kModifierName);
}
}   // namespace f4m_141c64b40

// @f4 0x141c64bb0
namespace f4m_141c64bb0 {
struct Object;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50_Object k50;
	unsigned __int64 u58;
};

extern void* DAT_142e276c8[];
void FUN_141c1fb10();
void FUN_141b41ca0(void*);
void FUN_141b41ed0(void*, unsigned __int64);

Object* FUN_141c64bb0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141c1fb10();
	apThis->pVtable = DAT_142e276c8;
	FUN_141b41ca0(&apThis->k50);
	apThis->u58 = 0;
	FUN_141b41ed0(&apThis->k50, auiArg1);
	return apThis;
}
}   // namespace f4m_141c64bb0

// @f4 0x141c64c10
namespace f4m_141c64c10 {
struct Member50
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
	unsigned __int64 u58;
};
void FUN_141c1fb10(Object* apThis);
extern void* DAT_142e276c8[];
void FUN_141b41ca0(void* apThis);

Object* FUN_141c64c10(Object* apThis)
{
	FUN_141c1fb10(apThis);
	apThis->pVtable = DAT_142e276c8;
	FUN_141b41ca0(&apThis->k50);
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_141c64c10

// @f4 0x141c64c50
namespace f4m_141c64c50 {
// NiPSysModifierCtlr::InterpTargetIsCorrectType
// src: PC_PDB_2019 0x141c64c50

struct NiRTTI;

// Q5: the Gamebryo particle classes are not in the shared headers yet.
struct BSFixedString
{
    void* pData;                    // 0x00  BSStringPool::Entry*

    bool operator==(const BSFixedString& kOther) const
    {
        return pData == kOther.pData;
    }
};

struct NiObject : NiRefObject
{
    virtual const NiRTTI* GetRTTI() const;  // vtable slot 2
};

struct NiRTTI
{
    const char* m_pcName;           // 0x00
    const NiRTTI* m_pkBaseRTTI;     // 0x08

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTest = this;
        while (pkTest != NULL)
        {
            if (pkTest == pkRTTI)
                return true;
            pkTest = pkTest->m_pkBaseRTTI;
        }
        return false;
    }
};

struct NiObjectNET : NiObject
{
    BSFixedString m_kName;          // 0x10
    void* m_spControllers;          // 0x18
    void* pExtra;                   // 0x20
};

struct NiTimeController : NiObject
{
    char m_kFlagsAndTimes[0x38 - sizeof(NiObject)];
    NiObjectNET* m_pkTarget;        // 0x38
    void* m_spNext;                 // 0x40
};

struct NiInterpController : NiTimeController
{
};

struct NiSingleInterpController : NiInterpController
{
    void* m_spInterpolator;         // 0x48
};

struct NiPSysModifier : NiObject
{
    BSFixedString m_kName;          // 0x10
    unsigned int m_uiOrder;         // 0x18
    void* m_pkTarget;               // 0x20
    bool m_bActive;                 // 0x28
};

struct NiPointerModifier          // NiPointer<NiPSysModifier>
{
    NiPSysModifier* m_pObject;      // 0x00
};

struct NiTListItem
{
    NiTListItem* m_pkNext;          // 0x00
    NiTListItem* m_pkPrev;          // 0x08
    NiPointerModifier m_kModifier;  // 0x10
};

struct NiTPointerList
{
    NiTListItem* m_pkHead;          // 0x00
    NiTListItem* m_pkTail;          // 0x08
};

struct NiParticleSystem : NiObjectNET
{
    char m_kParticles[0x170 - sizeof(NiObjectNET)];
    NiTPointerList m_kModifierList; // 0x170
};

class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;

protected:
    BSFixedString m_kModifierName;  // 0x50
    NiPSysModifier* m_pkModifier;   // 0x58
};

extern "C" NiRTTI DAT_145c0bd50;                      // NiParticleSystem::ms_RTTI
extern "C" bool FUN_141b42010(const BSFixedString*);  // BSFixedString::operator!

bool NiPSysModifierCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    NiParticleSystem* pkParticleSystem = (NiParticleSystem*)pkTarget;
    const BSFixedString& kModifierName = m_kModifierName;

    if (pkTarget == NULL)
        return false;

    const NiRTTI* pkRTTI = pkTarget->GetRTTI();
    if (pkRTTI == NULL || !pkRTTI->IsKindOf(&DAT_145c0bd50))
        return false;

    if (FUN_141b42010(&kModifierName))
        return false;

    if (m_pkTarget == NULL)
        return false;

    NiTListItem* pkItem = pkParticleSystem->m_kModifierList.m_pkHead;
    while (pkItem != NULL)
    {
        NiPointerModifier& rspModifier = pkItem->m_kModifier;
        pkItem = pkItem->m_pkNext;
        if (rspModifier.m_pObject != NULL && rspModifier.m_pObject->m_kName == kModifierName)
            return true;
    }

    return false;
}
}   // namespace f4m_141c64c50

// @f4 0x141c64d10
namespace f4m_141c64d10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    Object2* m48; // +0x48
    unsigned char m50; // +0x50
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142e276c8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*, int);
void* FUN_141ba6950(void*);

void* FUN_141c64d10(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e276c8;
    FUN_141b41e60(&apArg1->m50, apArg2);
    if (apArg1->m48 != 0)
    {
        Object2* value2 = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value2->vf1();
        }
    }
    FUN_141ba6950(apArg1);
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
}   // namespace f4m_141c64d10

// @f4 0x141c64de0
namespace f4m_141c64de0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bef8;

class NiPSysModifierCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierCtlr::GetRTTI() const
{
    return &DAT_145c0bef8;
}
}   // namespace f4m_141c64de0

// @f4 0x141c64df0
namespace f4m_141c64df0 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void FUN_141b41ed0(void*);

void FUN_141c64df0(Object* apArg1)
{
    FUN_141b41ed0(&apArg1->m50);
}
}   // namespace f4m_141c64df0

// @f4 0x141c64e00
namespace f4m_141c64e00 {
struct Object;
struct Arg1;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	unsigned int u18;
	char pad1c[0xc];
	unsigned char u28;
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
	unsigned int u18;
	char pad1c[0xc];
	unsigned char u28;
};

void FUN_141b949a0();
void FUN_141b41ed0(void*, void*);

void FUN_141c64e00(Object* apThis, Arg1* apArg1)
{
	FUN_141b949a0();
	FUN_141b41ed0(&apArg1->k10, &apThis->k10);
	apArg1->u18 = apThis->u18;
	unsigned char v0 = apThis->u28;
	apArg1->u28 = (unsigned char)v0;
}
}   // namespace f4m_141c64e00

// @f4 0x141c64e40
namespace f4m_141c64e40 {
// NiPSysModifier::LoadBinary (vtable slot 27): loads the base object data,
// then the name, order, target system link and active flag.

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
struct NiFixedString
{
	const char* data;
};

struct NiPSysModifier
{
	char pad00[0x10];
	NiFixedString name;  // +0x10
	uint32_t order;      // +0x18
	char pad1C[0x28 - 0x1C];
	bool active;         // +0x28
};

void FUN_141b94a40(NiPSysModifier* self, NiStream* stream);
void FUN_141bb9a50(NiStream* stream, NiFixedString* str);
void FUN_141bb9b80(NiStream* stream, NiFixedString* str);

void FUN_141c64e40(NiPSysModifier* self, NiStream* stream)
{
	FUN_141b94a40(self, stream);
	if (stream->fileVersion < 0x14010001)
		FUN_141bb9b80(stream, &self->name);
	else
		FUN_141bb9a50(stream, &self->name);
	StreamRead(stream, &self->order, 4);
	FUN_141bb9fe0(stream);
	char value;
	StreamRead(stream, &value, 1);
	self->active = value != 0;
}
}   // namespace f4m_141c64e40

// @f4 0x141c64ee0
namespace f4m_141c64ee0 {
void FUN_141b94a50(void*, void*);
void FUN_141bba1a0(void*);

void FUN_141c64ee0(void* apArg1, void* apArg2)
{
    FUN_141b94a50(apArg1, apArg2);
    FUN_141bba1a0(apArg2);
}
}   // namespace f4m_141c64ee0

// @f4 0x141c64f10
namespace f4m_141c64f10 {
// Registers a particle-system modifier with the stream: its base object, then its name.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool FUN_141b94a60(NiStream& stream);   // NiObject::RegisterStreamables, the base class's own

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiPSysModifier); the name field as the NIF format names it (NifTools nif.xml).
class NiPSysModifier : public NiObject
{
public:
    bool FUN_141c64f10(NiStream& stream);

    BSFixedString name;
};

bool NiPSysModifier::FUN_141c64f10(NiStream& stream)
{
    if (!NiObject::FUN_141b94a60(stream))
        return false;
    stream.RegisterFixedString(name);
    return true;
}
}   // namespace f4m_141c64f10

// @f4 0x141c64f60
namespace f4m_141c64f60 {
struct LinkedObject;
struct BinaryOutput;
struct ObjectWriter;

typedef size_t (*WriteBytes)(BinaryOutput*, const void*, uint32_t);
typedef void (*WriteLink)(ObjectWriter*, LinkedObject*);

struct BinaryOutput
{
    const char* dispatch;
    size_t bytesWritten;

    size_t Write(const void* data, uint32_t size)
    {
        return (*reinterpret_cast<const WriteBytes*>(dispatch + 0x30))(this, data, size);
    }
};

struct ObjectWriter
{
    const char* dispatch;

    BinaryOutput* Output()
    {
        return *reinterpret_cast<BinaryOutput**>(reinterpret_cast<char*>(this) + 0x3a0);
    }

    void Link(LinkedObject* link)
    {
        (*reinterpret_cast<const WriteLink*>(dispatch + 0x58))(this, link);
    }
};

struct InternedName
{
    const char* text;
};

struct LinkedRecord
{
    void* dispatch;
    uint32_t references;
    uint32_t objectFlags;
    InternedName name;
    uint32_t index;
    LinkedObject* link;
    bool enabled;
};

void FUN_141b94a80(LinkedRecord* record, ObjectWriter* writer);
void FUN_141bb9af0(ObjectWriter* writer, InternedName* name);

void FUN_141c64f60(LinkedRecord* record, ObjectWriter* writer)
{
    FUN_141b94a80(record, writer);
    FUN_141bb9af0(writer, &record->name);

    BinaryOutput* output = writer->Output();
    output->bytesWritten += output->Write(&record->index, sizeof(record->index));
    writer->Link(record->link);

    const bool enabled = record->enabled;
    output = writer->Output();
    output->bytesWritten += output->Write(&enabled, sizeof(enabled));
}
}   // namespace f4m_141c64f60

// @f4 0x141c64ff0
namespace f4m_141c64ff0 {
// NiPSysModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the name, order and active flag are the same.

struct NiPSysModifier
{
	char pad00[0x10];
	void* field10;  // +0x10
	uint32_t field18;  // +0x18
	char pad1C[0xC];
	bool field28;  // +0x28
};

bool FUN_141b94a90(NiPSysModifier* self, NiPSysModifier* other);

bool FUN_141c64ff0(NiPSysModifier* self, NiPSysModifier* other)
{
	return FUN_141b94a90(self, other) && self->field10 == other->field10
		&& self->field18 == other->field18
		&& self->field28 == other->field28;
}
}   // namespace f4m_141c64ff0
