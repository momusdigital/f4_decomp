// Functions of gamebryo/corelibs/niparticle/NiPSysEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "shared/NiColorA.h"
#include "types/NiRTTI.h"
#include "types/NiParticles.h"
#include "types/NiParticleInfo.h"

// @f4 0x141c62c90  gamebryo/corelibs/niparticle/NiPSysEmitter.cpp:187
namespace ns_NiPSysEmitter_CopyMembers {
struct NiPSysEmitter;
struct Arg1;

struct NiPSysEmitter
{
	char pad00[0x34];
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int m_fRadiusVar;
	unsigned int u64;
	unsigned int u68;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x34];
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

void NiPSysModifier_CopyMembers();

void NiPSysEmitter::CopyMembers(Arg1* pkDest)
{
	NiPSysModifier_CopyMembers();
	pkDest->u34 = u34;
	pkDest->u38 = u38;
	pkDest->u3c = u3c;
	pkDest->u40 = u40;
	pkDest->u44 = u44;
	pkDest->u48 = u48;
	pkDest->u4c = u4c;
	pkDest->u50 = u50;
	pkDest->u54 = u54;
	pkDest->u58 = u58;
	pkDest->u5c = u5c;
	pkDest->u64 = u64;
	pkDest->u68 = u68;
	unsigned int u602 = m_fRadiusVar;
	pkDest->u60 = u602;
}
}   // namespace ns_NiPSysEmitter_CopyMembers

// @f4 0x141c62d10  gamebryo/corelibs/niparticle/NiPSysEmitter.cpp:208
namespace ns_NiPSysEmitter_LoadBinary {
// NiPSysEmitter::LoadBinary (vtable slot 27): loads the base modifier data,
// the speed, declination, planar angle and color values, the radius and the
// life span values (radius variation from 10.3.0.2).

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

struct NiPSysEmitter
{
	char pad00[0x34];
	float speed;                // +0x34
	float speedVar;             // +0x38
	float declination;          // +0x3C
	float declinationVar;       // +0x40
	float planarAngle;          // +0x44
	float planarAngleVar;       // +0x48
	NiColorA initialColor;      // +0x4C
	float initialRadius;        // +0x5C
	float radiusVar;            // +0x60
	float lifeSpan;             // +0x64
	float lifeSpanVar;          // +0x68
};

void NiPSysModifier_LoadBinary(NiPSysEmitter* self, NiStream* stream);
void NiColorA_LoadBinary(NiColorA* color, NiStream* stream);

void NiPSysEmitter_LoadBinary(NiPSysEmitter* self, NiStream& kStream)
{
	NiPSysModifier_LoadBinary(self, &kStream);
	StreamRead(&kStream, &self->speed, 4);
	StreamRead(&kStream, &self->speedVar, 4);
	StreamRead(&kStream, &self->declination, 4);
	StreamRead(&kStream, &self->declinationVar, 4);
	StreamRead(&kStream, &self->planarAngle, 4);
	StreamRead(&kStream, &self->planarAngleVar, 4);
	NiColorA_LoadBinary(&self->initialColor, &kStream);
	StreamRead(&kStream, &self->initialRadius, 4);
	if (kStream.fileVersion >= 0x0A030002)
		StreamRead(&kStream, &self->radiusVar, 4);
	StreamRead(&kStream, &self->lifeSpan, 4);
	StreamRead(&kStream, &self->lifeSpanVar, 4);
}
}   // namespace ns_NiPSysEmitter_LoadBinary

// @f4 0x141c62e90  gamebryo/corelibs/niparticle/NiPSysEmitter.cpp:228
void NiPSysModifier_LinkObject();

void NiPSysEmitter_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}

// @f4 0x141c62ea0  gamebryo/corelibs/niparticle/NiPSysEmitter.cpp:233
void NiPSysModifier_RegisterStreamables();

void NiPSysEmitter_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141c62eb0  gamebryo/corelibs/niparticle/NiPSysEmitter.cpp:238
uint64_t NiPSysModifier_SaveBinary();
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_c7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiColorA_SaveBinary(uint64_t, uint64_t);
class DispatchInterface_f1 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_10f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_12d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_14b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPSysEmitter_SaveBinary(uint64_t self, uint64_t kStream)
{
    NiPSysModifier_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_31*>(value2)->Invoke(self + 0x34, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4f*>(value6)->Invoke(self + 0x38, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_6d*>(value10)->Invoke(self + 0x3c, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_8b*>(value14)->Invoke(self + 0x40, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface_a9*>(value18)->Invoke(self + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface_c7*>(value22)->Invoke(self + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value22 + 0x8) = (*reinterpret_cast<const uint64_t*>(value22 + 0x8) + callResult7);
    NiColorA_SaveBinary(self + 0x4c, kStream);
    const uint64_t value27 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult9 = reinterpret_cast<DispatchInterface_f1*>(value27)->Invoke(self + 0x5c, 4);
    *reinterpret_cast<uint64_t*>(value27 + 0x8) = (*reinterpret_cast<const uint64_t*>(value27 + 0x8) + callResult9);
    const uint64_t value31 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult10 = reinterpret_cast<DispatchInterface_10f*>(value31)->Invoke(self + 0x60, 4);
    *reinterpret_cast<uint64_t*>(value31 + 0x8) = (*reinterpret_cast<const uint64_t*>(value31 + 0x8) + callResult10);
    const uint64_t value35 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult11 = reinterpret_cast<DispatchInterface_12d*>(value35)->Invoke(self + 0x64, 4);
    *reinterpret_cast<uint64_t*>(value35 + 0x8) = (*reinterpret_cast<const uint64_t*>(value35 + 0x8) + callResult11);
    const uint64_t value39 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult12 = reinterpret_cast<DispatchInterface_14b*>(value39)->Invoke(self + 0x68, 4);
    *reinterpret_cast<uint64_t*>(value39 + 0x8) = (*reinterpret_cast<const uint64_t*>(value39 + 0x8) + callResult12);
    return callResult12;
}

// @f4 0x141c630e0  gamebryo/corelibs/niparticle/NiPSysEmitter.cpp:71
class NiPSysData
{
public:
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetActiveVertexCount();
    virtual uint16_t GetActiveVertexCount();
};

bool NiPSysEmitter_Update(void* source, void* target, NiPSysData* object)
{
    return object->GetActiveVertexCount() != 0;
}

// @f4 0x141c63540  gamebryo/corelibs/niparticle/NiPSysEmitter.cpp:42
namespace ns_NiPSysEmitter_ctor_char {
struct NiPSysEmitter;
struct Object2;

struct NiPSysEmitter
{
    uint8_t pad8[0x28];
    void* m0;
    int fEmissionRemainder;
    float m_fSpeed;
    float m_fSpeedVar;
    float m_fDeclination;
    float m_fDeclinationVar;
    float m_fPlanarAngle;
    float m_fPlanarAngleVar;
    int m_kInitialColor_r;
    int m_kInitialColor_g;
    int32_t m_kInitialColor_b;
    int m_kInitialColor_a;
    float m_fInitialRadius;
    float m_fRadiusVar;
    float m_fLifeSpan;
    float m_fLifeSpanVar;
    int32_t m_fScale;
};

struct Object2
{
    unsigned int m0;
    int m4;
    unsigned int m8;
    int mc;
};

struct StackObj40
{
    char data[8];
};

extern "C" int8_t NiPSysEmitter_vftable[];
extern "C" void* BSFixedString_ctor_char(void*, const char*);
extern "C" void BSFixedString_dtor(void* object);
extern "C" void* NiPSysModifier_ctor_BSFixedString(void* __restrict self, void* name, uint32_t order);

void* NiPSysEmitter_ctor_char(NiPSysEmitter* apArg1, const char* pcName, uint32_t uiOrder, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, Object2* kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
{
    StackObj40 tmp;
    NiPSysModifier_ctor_BSFixedString(apArg1, (BSFixedString_ctor_char(&tmp, pcName)), uiOrder);
    BSFixedString_dtor(&tmp);
    (&apArg1->m_fSpeed)[0] = fSpeed;
    apArg1->fEmissionRemainder = 1056964608;
    apArg1->m_fSpeedVar = fSpeedVar;
    apArg1->m_fDeclination = fDeclination;
    ((void**)apArg1)[0] = NiPSysEmitter_vftable;
    apArg1->m_fDeclinationVar = fDeclinationVar;
    apArg1->m_fPlanarAngle = fPlanarAngle;
    apArg1->m_fPlanarAngleVar = fPlanarAngleVar;
    apArg1->m_kInitialColor_r = kInitialColor->m0;
    apArg1->m_kInitialColor_g = kInitialColor->m4;
    apArg1->m_kInitialColor_b = kInitialColor->m8;
    int value4;
    value4 = kInitialColor->mc;
    apArg1->m_fScale = 0x3f800000;
    apArg1->m_fInitialRadius = fInitialRadius;
    apArg1->m_fRadiusVar = fRadiusVar;
    apArg1->m_kInitialColor_a = value4;
    apArg1->m_fLifeSpan = fLifeSpan;
    apArg1->m_fLifeSpanVar = fLifeSpanVar;
    return apArg1;
}
}   // namespace ns_NiPSysEmitter_ctor_char

// @f4 0x141c63650  gamebryo/corelibs/niparticle/NiPSysEmitter.cpp:60
namespace ns_NiPSysEmitter_ctor {
extern uint32_t NiColorA_WHITE;
extern uint32_t NiColorA_WHITE_g;
extern uint32_t NiColorA_WHITE_b;
extern uint32_t NiColorA_WHITE_a;

class ModifierBase_NiPSysModifier_ctor
{
public:
    ModifierBase_NiPSysModifier_ctor() throw();
    virtual ~ModifierBase_NiPSysModifier_ctor();
    char pad08[0x30 - 0x8];
};

#pragma pack(push, 4)
class EmitterMid : public ModifierBase_NiPSysModifier_ctor
{
public:
    EmitterMid() throw() : a(0.5f), b(0.0f), c(0), d(0), e(0) {}
    virtual ~EmitterMid();

    float a;        // 0x30
    float b;        // 0x34
    uint64_t c;     // 0x38
    uint64_t d;     // 0x40
    uint32_t e;     // 0x48
};

class NiPSysEmitter : public EmitterMid
{
public:
    NiPSysEmitter() throw();
    virtual ~NiPSysEmitter();

    uint32_t m_kInitialColor_r;    // 0x4c
    uint32_t m_kInitialColor_g;    // 0x50
    uint32_t m_kInitialColor_b;    // 0x54
    uint32_t m_kInitialColor_a;    // 0x58
    float g0;       // 0x5c
    float g1;       // 0x60
    uint32_t h0;    // 0x64
    uint32_t h1;    // 0x68
    float i;        // 0x6c
};

#pragma pack(pop)

// src: RTTI (vtable ??_7NiPSysEmitter@@6B@)
NiPSysEmitter::NiPSysEmitter() throw() :
    m_kInitialColor_r(NiColorA_WHITE), m_kInitialColor_g(NiColorA_WHITE_g), m_kInitialColor_b(NiColorA_WHITE_b), m_kInitialColor_a(NiColorA_WHITE_a),
    g0(1.0f), g1(0.0f), h0(0), h1(0), i(1.0f)
{
}
}   // namespace ns_NiPSysEmitter_ctor

// @f4 0x141c636c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysEmitter_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c63730  gamebryo/corelibs/niparticle/NiPSysEmitter.h:29
namespace ns_NiPSysEmitter_GetRTTI {
extern const NiRTTI NiPSysEmitter_ms_RTTI;

class NiPSysEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitter::GetRTTI() const
{
    return &NiPSysEmitter_ms_RTTI;
}
}   // namespace ns_NiPSysEmitter_GetRTTI

// @f4 0x141c63740  gamebryo/corelibs/nimain/NiParticlesData.inl:18
namespace ns_NiParticlesData_GetRadii {
struct NiParticlesData {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    void* m_pfRadii;
    void* GetRadii();
};

void* NiParticlesData::GetRadii()
{
    return m_pfRadii;
}
}   // namespace ns_NiParticlesData_GetRadii

// @f4 0x141c63750  gamebryo/corelibs/nimain/NiParticlesData.inl:28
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
    void* unk50;
};

void* NiParticlesData_GetSizes(C* self)
{
    return self->unk50;
}

// @f4 0x141c63760  gamebryo/corelibs/nimain/NiParticlesData.inl:140
namespace ns_NiParticlesData_GetSubTextureOffsetCount {
struct NiParticlesData
{
    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int m_kBound_m_kCenter_x;
    int m_kBound_m_kCenter_y;
    int m_kBound_m_kCenter_z;
    int m_kBound_m_fRadius;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int m_uiSubTextureOffsetCount;
    int GetSubTextureOffsetCount() const;
};
int NiParticlesData::GetSubTextureOffsetCount() const
{
    return m_uiSubTextureOffsetCount;
}
}   // namespace ns_NiParticlesData_GetSubTextureOffsetCount

// @f4 0x141c63770  gamebryo/corelibs/nimain/NiParticlesData.inl:114
namespace ns_NiParticlesData_GetTextureIndices {
struct NiParticlesData {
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
    void* m_pucTextureIndices;
    void* GetTextureIndices();
};

void* NiParticlesData::GetTextureIndices()
{
    return m_pucTextureIndices;
}
}   // namespace ns_NiParticlesData_GetTextureIndices

// @f4 0x141c63780  gamebryo/corelibs/niparticle/NiParticleSystem.h:125
// NiParticleSystem_QLODSizeScale: returns the float at +0x190.
// src: reasoned (name unknown)
struct NiParticleSystem {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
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
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t spSkinInstance;  // 140
    uint64_t pRendererData;  // 148
    uint64_t uiVertexDesc;  // 150
    uint64_t unk158;  // 158
    uint64_t m_spModelData;  // 160
    uint64_t unk168;  // 168
    uint64_t m_kModifierList_m_pkHead;  // 170
    uint64_t m_kModifierList_m_pkTail;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    float    fLODSizeScale;  // 190

    float NiParticleSystem_QLODSizeScale();
};

float NiParticleSystem::NiParticleSystem_QLODSizeScale()
{
    return fLODSizeScale;
}

// @f4 0x141c63790  gamebryo/corelibs/nimain/NiParticles.h:50
class NiParticlesData;

NiParticlesData* NiParticles::QModelData() { return m_spModelData; }

// @f4 0x141c637a0  gamebryo/corelibs/niparticle/NiParticleInfo.h:42
void* NiParticleInfo_QVelocityRef(void* value)
{
    return value;
}

// @f4 0x141c637b0  gamebryo/corelibs/niparticle/NiParticleInfo.h:59

// src: reasoned - float accessor at offset 0xc
void NiParticleInfo::SetAge(float value)
{
    m_fAge = value;
}

// @f4 0x141c637c0  gamebryo/corelibs/niparticle/NiParticleInfo.h:67

// src: reasoned - float accessor at offset 0x10
void NiParticleInfo::SetLifeSpan(float value)
{
    m_fLifeSpan = value;
}

// @f4 0x142af2800  gamebryo/corelibs/niparticle/NiPSysEmitter.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitter_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitter type by name.  src: STRING "NiPSysEmitter"
void init_NiPSysEmitter_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitter_ms_RTTI, "NiPSysEmitter", &NiPSysModifier_ms_RTTI);
}
