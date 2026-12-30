// Functions of gamebryo/corelibs/niparticle/NiPSysCylinderEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "NiAVObject.h"
#include "shared/NiColorA.h"
#include "types/NiRTTI.h"

// @f4 0x141c62270  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.cpp:72
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x78];
	unsigned int u78;
	unsigned int u7c;
};

struct Arg1
{
	char pad00[0x78];
	unsigned int u78;
	unsigned int u7c;
};

void NiPSysVolumeEmitter_CopyMembers();

void NiPSysCylinderEmitter_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysVolumeEmitter_CopyMembers();
	apArg1->u78 = apThis->u78;
	unsigned int u7c2 = apThis->u7c;
	apArg1->u7c = u7c2;
}

// @f4 0x141c622b0  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.cpp:92
namespace ns_NiPSysCylinderEmitter_LoadBinary {
// NiPSysCylinderEmitter::LoadBinary (vtable slot 27): loads the base volume
// emitter data, then the radius and height.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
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

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysCylinderEmitter
{
	char pad00[0x78];
	float radius;  // +0x78
	float height;  // +0x7C
};

void NiPSysVolumeEmitter_LoadBinary(NiPSysCylinderEmitter* self, NiStream* stream);

void NiPSysCylinderEmitter_LoadBinary(NiPSysCylinderEmitter* self, NiStream& kStream)
{
	NiPSysVolumeEmitter_LoadBinary(self, &kStream);
	StreamRead(&kStream, &self->radius, 4);
	StreamRead(&kStream, &self->height, 4);
}
}   // namespace ns_NiPSysCylinderEmitter_LoadBinary

// @f4 0x141c62320  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.cpp:100
void NiPSysVolumeEmitter_LinkObject();

void NiPSysCylinderEmitter_LinkObject(void)
{
    NiPSysVolumeEmitter_LinkObject();
    return;
}

// @f4 0x141c62330  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.cpp:105
void NiPSysVolumeEmitter_RegisterStreamables();

void NiPSysCylinderEmitter_RegisterStreamables(void)
{
    NiPSysVolumeEmitter_RegisterStreamables();
    return;
}

// @f4 0x141c62340  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.cpp:110
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiPSysCylinderEmitter@@); the two fields this function streams
struct NiPSysCylinderEmitterView {
    void* vtable;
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
    uint32_t value78;  // 78
    uint32_t value7C;  // 7C
};

void NiPSysVolumeEmitter_SaveBinary(NiPSysCylinderEmitterView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiPSysCylinderEmitter) and RTTI. Streams the base part, then
// the fields at +0x78 and +0x7C.
void SaveBinary(NiPSysCylinderEmitterView* object, PairStream& stream)
{
    NiPSysVolumeEmitter_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value78);
    PairSaveBinary(stream, object->value7C);
}

// @f4 0x141c624b0  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.cpp:34
namespace ns_NiPSysCylinderEmitter_ctor_char {


extern uint8_t NiPSysCylinderEmitter_vftable[];

void NiPSysVolumeEmitter_ctor_char(void* object, char const* pcName, NiAVObject* pkEmitterObj,
    float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
    float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
    float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);

class NiPSysCylinderEmitter
{
public:
    NiPSysCylinderEmitter(char const* pcName, NiAVObject* pkEmitterObj, float fEmitterRadius,
        float fEmitterHeight, float fSpeed, float fSpeedVar, float fDeclination,
        float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar,
        NiColorA kInitialColor, float fInitialRadius, float fLifeSpan,
        float fLifeSpanVar, float fRadiusVar);

    uint8_t base[0x78];
    float m_fEmitterRadius;
    float m_fEmitterHeight;
};

// src: PC_PDB_2019 0x141c624b0
NiPSysCylinderEmitter::NiPSysCylinderEmitter(char const* pcName, NiAVObject* pkEmitterObj,
    float fEmitterRadius, float fEmitterHeight, float fSpeed, float fSpeedVar,
    float fDeclination, float fDeclinationVar, float fPlanarAngle,
    float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius,
    float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
{
    NiPSysVolumeEmitter_ctor_char(this, pcName, pkEmitterObj, fSpeed, fSpeedVar, fDeclination,
        fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor,
        fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar);
    *(void**)this = NiPSysCylinderEmitter_vftable;
    m_fEmitterRadius = fEmitterRadius;
    m_fEmitterHeight = fEmitterHeight;
}
}   // namespace ns_NiPSysCylinderEmitter_ctor_char

// @f4 0x141c625b0  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.cpp:80
void NiPSysVolumeEmitter_ProcessClone();

void NiPSysCylinderEmitter_ProcessClone(void)
{
    NiPSysVolumeEmitter_ProcessClone();
    return;
}

// @f4 0x141c625c0  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.cpp:39
namespace ns_NiPSysCylinderEmitter_ctor {
// The base class constructor.  src: traced callee
extern "C" void NiPSysVolumeEmitter_ctor(void* self);

// The derived class vtable.  src: RTTI (??_7NiPSysCylinderEmitter@@6B@)
extern "C" char NiPSysCylinderEmitter_vftable[];

// The emitter's two radius/height values.  src: reasoned name
struct CylinderShape {
    float m_fRadius;   // +0x00
    float m_fHeight;   // +0x04
};

// A cylinder particle-system emitter.  src: RTTI (NiPSysCylinderEmitter)
struct NiPSysCylinderEmitter {
    void* m_pVtable;          // +0x00
    uint8_t m_pad08[0x70];
    CylinderShape m_kShape78; // +0x78
};

// Constructs the cylinder emitter.  src: RTTI (NiPSysCylinderEmitter)
NiPSysCylinderEmitter* NiPSysCylinderEmitter_ctor(NiPSysCylinderEmitter* self)
{
    NiPSysVolumeEmitter_ctor(self);

    self->m_pVtable = NiPSysCylinderEmitter_vftable;
    self->m_kShape78.m_fRadius = 0.0f;
    self->m_kShape78.m_fHeight = 0.0f;

    return self;
}
}   // namespace ns_NiPSysCylinderEmitter_ctor

// @f4 0x141c627f0  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.cpp:89
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysCylinderEmitter_CreateObject();

void CreateNS_NiPSysCylinderEmitter_Create(void)
{
    NiPSysCylinderEmitter_CreateObject();
    return;
}

// @f4 0x141c62820
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysCylinderEmitter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141c62880  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.h:23
namespace ns_NiPSysCylinderEmitter_GetRTTI {
extern const NiRTTI NiPSysCylinderEmitter_ms_RTTI;

class NiPSysCylinderEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysCylinderEmitter::GetRTTI() const
{
    return &NiPSysCylinderEmitter_ms_RTTI;
}
}   // namespace ns_NiPSysCylinderEmitter_GetRTTI

// @f4 0x141c62890  gamebryo/corelibs/niparticle/NiPSysEmitter.h:94
float NiPSysEmitter_QEmitRateMultiplier()
{
    return 1.0f;
}

// @f4 0x141c628a0  gamebryo/corelibs/niparticle/NiPSysEmitter.h:95
float NiPSysEmitter_QRadiusMultiplier()
{
    return 1.0f;
}

// @f4 0x141c628b0  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.inl:21
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    void* unk70;
};

void NiPSysVolumeEmitter_SetEmitterObj(C* self, void* value)
{
    self->unk70 = value;
}

// @f4 0x142af2720  gamebryo/corelibs/niparticle/NiPSysCylinderEmitter.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysCylinderEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysCylinderEmitter type by name.  src: STRING "NiPSysCylinderEmitter"
void init_NiPSysCylinderEmitter_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysCylinderEmitter_ms_RTTI, "NiPSysCylinderEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}
