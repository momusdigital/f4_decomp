// Functions of gamebryo/corelibs/niparticle/NiPSysBoxEmitter in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "NiTransform.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "shared/NiColorA.h"
#include "NiAVObject.h"
#include "types/NiPSysVolumeEmitter.h"
#include "types/NiRTTI.h"
#include "types/NiPSysBoxEmitter.h"

// @f4 0x141c6ca80  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:67
namespace ns_NiPSysBoxEmitter_CopyMembers {
struct NiPSysBoxEmitter;
struct Arg1;

struct NiPSysBoxEmitter
{
	char pad00[0x78];
	unsigned int u78;
	unsigned int u7c;
	unsigned int m_fEmitterDepth;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x78];
	unsigned int u78;
	unsigned int u7c;
	unsigned int u80;
};

void NiPSysVolumeEmitter_CopyMembers();

void NiPSysBoxEmitter::CopyMembers(Arg1* pkDest)
{
	NiPSysVolumeEmitter_CopyMembers();
	pkDest->u78 = u78;
	pkDest->u7c = u7c;
	unsigned int u802 = m_fEmitterDepth;
	pkDest->u80 = u802;
}
}   // namespace ns_NiPSysBoxEmitter_CopyMembers

// @f4 0x141c6cac0  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:88
namespace ns_NiPSysBoxEmitter_LoadBinary {
// NiPSysBoxEmitter::LoadBinary (vtable slot 27): loads the base volume
// emitter data, then the width, height and depth.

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
struct NiPSysBoxEmitter
{
	char pad00[0x78];
	float width;   // +0x78
	float height;  // +0x7C
	float depth;   // +0x80
};

void NiPSysVolumeEmitter_LoadBinary(NiPSysBoxEmitter* self, NiStream* stream);

void NiPSysBoxEmitter_LoadBinary(NiPSysBoxEmitter* self, NiStream& kStream)
{
	NiPSysVolumeEmitter_LoadBinary(self, &kStream);
	StreamRead(&kStream, &self->width, 4);
	StreamRead(&kStream, &self->height, 4);
	StreamRead(&kStream, &self->depth, 4);
}
}   // namespace ns_NiPSysBoxEmitter_LoadBinary

// @f4 0x141c6cb50  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:97
void NiPSysVolumeEmitter_LinkObject();

void NiPSysBoxEmitter_LinkObject(void)
{
    NiPSysVolumeEmitter_LinkObject();
    return;
}

// @f4 0x141c6cb60  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:102
void NiPSysVolumeEmitter_RegisterStreamables();

void NiPSysBoxEmitter_RegisterStreamables(void)
{
    NiPSysVolumeEmitter_RegisterStreamables();
    return;
}

// @f4 0x141c6cb70  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:107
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

// src: RTTI (.?AVNiPSysBoxEmitter@@); the fields this function streams
struct NiPSysBoxEmitterStreamView {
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
    uint32_t value80;  // 80
};

void NiPSysVolumeEmitter_SaveBinary(NiPSysBoxEmitterStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiPSysBoxEmitter) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void SaveBinary(NiPSysBoxEmitterStreamView* object, PairStream& stream)
{
    NiPSysVolumeEmitter_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value78);
    PairSaveBinary(stream, object->value7C);
    PairSaveBinary(stream, object->value80);
}

// @f4 0x141c6cd10  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:34
namespace ns_NiPSysBoxEmitter_ctor_char {

class NiPSysVolumeEmitter
{
public:
    virtual void Anchor();
    unsigned __int64 m_uiUnknown08;
    unsigned __int64 m_uiUnknown10;
    unsigned __int64 m_uiUnknown18;
    unsigned __int64 m_uiUnknown20;
    unsigned __int64 m_uiUnknown28;
    unsigned __int64 m_uiUnknown30;
    unsigned __int64 m_uiUnknown38;
    unsigned __int64 m_uiUnknown40;
    unsigned __int64 m_uiUnknown48;
    unsigned __int64 m_uiUnknown50;
    unsigned __int64 m_uiUnknown58;
    unsigned __int64 m_uiUnknown60;
    unsigned __int64 m_uiUnknown68;
    unsigned __int64 m_uiUnknown70;
protected:
    NiPSysVolumeEmitter(char const* pcName, NiAVObject* pkEmitterObj,
        float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
        float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
        float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
};

class NiPSysBoxEmitter : public NiPSysVolumeEmitter
{
public:
    NiPSysBoxEmitter(char const* pcName, NiAVObject* pkEmitterObj,
        float fEmitterWidth, float fEmitterHeight, float fEmitterDepth,
        float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
        float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
        float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
    virtual void Anchor();
private:
    float m_fEmitterWidth;
    float m_fEmitterHeight;
    float m_fEmitterDepth;
};

// src: PC_PDB_2019 0x141c6cd10
NiPSysBoxEmitter::NiPSysBoxEmitter(char const* pcName, NiAVObject* pkEmitterObj,
    float fEmitterWidth, float fEmitterHeight, float fEmitterDepth,
    float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
    float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
    float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
    : NiPSysVolumeEmitter(pcName, pkEmitterObj, fSpeed, fSpeedVar, fDeclination,
        fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor,
        fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar),
      m_fEmitterWidth(fEmitterWidth), m_fEmitterHeight(fEmitterHeight),
      m_fEmitterDepth(fEmitterDepth)
{
}
}   // namespace ns_NiPSysBoxEmitter_ctor_char

// @f4 0x141c6ce20  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:76
void NiPSysVolumeEmitter_ProcessClone();

void NiPSysBoxEmitter_ProcessClone(void)
{
    NiPSysVolumeEmitter_ProcessClone();
    return;
}

// @f4 0x141c6ce30  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:39
namespace ns_NiPSysBoxEmitter_ctor {
struct NiPSysBoxEmitter
{
	void** pVtable;
	char pad08[0x70];
	unsigned __int64 u78;
	unsigned int m_fEmitterDepth;
};
extern void* NiPSysBoxEmitter_vftable[];
void NiPSysVolumeEmitter_ctor(NiPSysBoxEmitter* apThis);

NiPSysBoxEmitter* NiPSysBoxEmitter_ctor(NiPSysBoxEmitter* apThis)
{
	NiPSysVolumeEmitter_ctor(apThis);
	apThis->pVtable = NiPSysBoxEmitter_vftable;
	apThis->u78 = 0;
	apThis->m_fEmitterDepth = 0;
	return apThis;
}
}   // namespace ns_NiPSysBoxEmitter_ctor

// @f4 0x141c6ce70  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:44
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

namespace BSRandom {
float Float0To1();
}



// src: PC_PDB_2019 0x141c6ce70
void NiPSysBoxEmitter::ComputeVolumeInitialPositionAndVelocity(NiTransform &kEmitterToPSys, NiPoint3 &kPosition,
                                                               NiPoint3 &kVelocity) {
  const float depth = BSRandom::Float0To1();
  const float height = BSRandom::Float0To1();
  const float width = BSRandom::Float0To1();
  const float y = m_fEmitterHeight * (height - 0.5f);
  const float x = m_fEmitterWidth * (width - 0.5f);
  const float z = m_fEmitterDepth * (depth - 0.5f);
  kPosition.y = y;
  kPosition.x = x;
  kPosition.z = z;
  __declspec(align(16)) NiPoint3A translation(kEmitterToPSys.m_Translate);
  const NiPoint3 position(kPosition);
  const float rotatedX = position.x * kEmitterToPSys.m_Rotate.m_pEntry[0].v.x +
                         position.y * kEmitterToPSys.m_Rotate.m_pEntry[1].v.x +
                         position.z * kEmitterToPSys.m_Rotate.m_pEntry[2].v.x;
  const float rotatedY = position.x * kEmitterToPSys.m_Rotate.m_pEntry[0].v.y +
                         position.y * kEmitterToPSys.m_Rotate.m_pEntry[1].v.y +
                         position.z * kEmitterToPSys.m_Rotate.m_pEntry[2].v.y;
  const float rotatedZ = position.x * kEmitterToPSys.m_Rotate.m_pEntry[0].v.z +
                         position.y * kEmitterToPSys.m_Rotate.m_pEntry[1].v.z +
                         position.z * kEmitterToPSys.m_Rotate.m_pEntry[2].v.z;
  __declspec(align(16)) NiPoint3A rotated;
  rotated.x = rotatedX;
  rotated.y = rotatedY;
  rotated.z = rotatedZ;
  const __m128 scaled = _mm_mul_ps(_mm_set1_ps(kEmitterToPSys.m_fScale), _mm_load_ps(&rotated.x));
  translation += scaled;
  kPosition = translation;
  const NiPoint3 &velocity = kVelocity;
  NiPoint3 result;
  result.x = velocity.x * kEmitterToPSys.m_Rotate.m_pEntry[0].v.x +
             velocity.y * kEmitterToPSys.m_Rotate.m_pEntry[1].v.x +
             velocity.z * kEmitterToPSys.m_Rotate.m_pEntry[2].v.x;
  result.y = velocity.y * kEmitterToPSys.m_Rotate.m_pEntry[1].v.y;
  result.y += velocity.x * kEmitterToPSys.m_Rotate.m_pEntry[0].v.y;
  result.y += velocity.z * kEmitterToPSys.m_Rotate.m_pEntry[2].v.y;
  result.z = velocity.x * kEmitterToPSys.m_Rotate.m_pEntry[0].v.z +
             velocity.y * kEmitterToPSys.m_Rotate.m_pEntry[1].v.z +
             velocity.z * kEmitterToPSys.m_Rotate.m_pEntry[2].v.z;
  kVelocity = result;
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c6d040  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:85
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysBoxEmitter_CreateObject();

void CreateNS_NiPSysBoxEmitter_Create(void)
{
    NiPSysBoxEmitter_CreateObject();
    return;
}

// @f4 0x141c6d060
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysBoxEmitter_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c6d0c0  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.h:23
namespace ns_NiPSysBoxEmitter_GetRTTI {
extern const NiRTTI NiPSysBoxEmitter_ms_RTTI;

class NiPSysBoxEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysBoxEmitter::GetRTTI() const
{
    return &NiPSysBoxEmitter_ms_RTTI;
}
}   // namespace ns_NiPSysBoxEmitter_GetRTTI

// @f4 0x142af3060  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysBoxEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysBoxEmitter type by name.  src: STRING "NiPSysBoxEmitter"
void init_NiPSysBoxEmitter_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysBoxEmitter_ms_RTTI, "NiPSysBoxEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}
