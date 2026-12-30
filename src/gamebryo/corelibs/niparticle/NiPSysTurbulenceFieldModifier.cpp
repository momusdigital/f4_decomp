// Functions of gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <float.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "shared/SavedContext.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiParticleInfo.h"
#include "types/NiParticleSystem.h"
#include "NiAVObject.h"
#include "types/NiPSysFieldModifier.h"
#include "types/NiRTTI.h"

// @f4 0x141c7ad10  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:197
namespace ns_NiPSysTurbulenceFieldModifier_CreateClone {
// NiPSysTurbulenceFieldModifier::CreateClone (vtable slot 26): makes a new
// modifier on the game heap (memory context 0x3E), copies the base members,
// then copies the frequency and works out the frequency timer from it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysFieldModifier_ctor(void* self) throw();
void NiPSysFieldModifier_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern const float real_38d1b717;
extern const float real_3f800000;
extern void* NiPSysTurbulenceFieldModifier_vftable;  // NiPSysTurbulenceFieldModifier vtable


struct ContextSave_NiPSysTurbulenceFieldModifier_CreateClone
{
	explicit ContextSave_NiPSysTurbulenceFieldModifier_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysTurbulenceFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	float frequency;       // +0x50
	float frequencyTimer;  // +0x54
	float lastUpdateTime;  // +0x58
	uint32_t pad5C;
};

NiObject* NiPSysTurbulenceFieldModifier_CreateClone(NiPSysTurbulenceFieldModifier* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysTurbulenceFieldModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysTurbulenceFieldModifier), 0, false);
	NiPSysTurbulenceFieldModifier* clone;
	if (memory) {
		NiPSysFieldModifier_ctor(memory);
		clone = (NiPSysTurbulenceFieldModifier*)memory;
		clone->frequency = 0.0f;
		clone->vtbl = &NiPSysTurbulenceFieldModifier_vftable;
		clone->lastUpdateTime = -3.402823466e+38f;
		clone->frequencyTimer = 10000.0f;
	} else
		clone = 0;
	NiPSysFieldModifier_CopyMembers(self, clone, &kCloning);
	float frequency = self->frequency;
	if (!(frequency >= real_38d1b717)) {
		clone->frequency = frequency;
		clone->frequencyTimer = 10000.0f;
	} else {
		clone->frequency = frequency;
		clone->frequencyTimer = real_3f800000 / frequency;
	}
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_CreateClone

// @f4 0x141c7ae80  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:239
namespace ns_NiPSysTurbulenceFieldModifier_LoadBinary {
// NiPSysTurbulenceFieldModifier::LoadBinary (vtable slot 27): reads the base
// field-modifier data, then the frequency, and works out the frequency timer.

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
    char pad000[0x398];
    NiBinaryStream* istr;
};

struct NiPSysTurbulenceFieldModifier
{
    char pad00[0x50];
    float frequency;       // +0x50
    float frequencyTimer;  // +0x54
};

void NiPSysFieldModifier_LoadBinary(NiPSysTurbulenceFieldModifier* self, NiStream* stream);

extern const float real_38d1b717;
extern const float real_3f800000;

inline void StreamRead(NiStream* stream, float* value)
{
    NiBinaryStream* s = stream->istr;
    s->absolutePos += s->DoRead(value, 4);
}

void NiPSysTurbulenceFieldModifier_LoadBinary(NiPSysTurbulenceFieldModifier* self, NiStream& kStream)
{
    NiPSysFieldModifier_LoadBinary(self, &kStream);
    StreamRead(&kStream, &self->frequency);
    float frequency = self->frequency;
    if (!(frequency >= real_38d1b717))
        self->frequencyTimer = 10000.0f;
    else
        self->frequencyTimer = real_3f800000 / frequency;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_LoadBinary

// @f4 0x141c7af10  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:258
void NiPSysFieldModifier_LinkObject();

void NiPSysTurbulenceFieldModifier_LinkObject(void)
{
    NiPSysFieldModifier_LinkObject();
    return;
}

// @f4 0x141c7af20  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:263
void NiPSysFieldModifier_RegisterStreamables();

void NiPSysTurbulenceFieldModifier_RegisterStreamables(void)
{
    NiPSysFieldModifier_RegisterStreamables();
    return;
}

// @f4 0x141c7af30  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:268
namespace ns_NiPSysTurbulenceFieldModifier_SaveBinary {
struct NiBinaryStream
{
    virtual void Destroy();
    virtual bool IsValid() const;
    virtual void Seek(int32_t distance);
    virtual size_t Position() const;
    virtual void SetEndianSwap(bool enabled);
    virtual size_t Read(void* data, size_t size);
    virtual size_t Write(const void* data, size_t size);

    size_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    NiBinaryStream* Output() const
    {
        const size_t outputOffset = 0x3a0;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<NiBinaryStream* const*>(storage + outputOffset);
    }
};

struct NiPSysTurbulenceFieldModifier
{
    const float& Frequency() const
    {
        const size_t frequencyOffset = 0x50;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const float*>(storage + frequencyOffset);
    }

    void SaveBinary(NiStream& stream);
};

void NiPSysFieldModifier_SaveBinary(NiPSysTurbulenceFieldModifier* modifier, NiStream* stream);

void NiPSysTurbulenceFieldModifier::SaveBinary(NiStream& kStream)
{
    NiPSysFieldModifier_SaveBinary(this, &kStream);
    NiBinaryStream* output = kStream.Output();
    output->m_uiAbsoluteCurrentPos += output->Write(&Frequency(), sizeof(float));
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_SaveBinary

// @f4 0x141c7afd0  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:236
namespace ns_NiPSysTurbulenceFieldModifier_CreateObject {
extern __declspec(thread) uint32_t etMemContextS;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const void* NiPSysTurbulenceFieldModifier_vftable[];

// Particle-system turbulence field modifier (RTTI NiPSysTurbulenceFieldModifier).
struct NiPSysTurbulenceFieldModifier
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t unk18;
    uint64_t m_pkTarget;
    uint64_t unk28;
    uint64_t m_pkFieldObj;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t m_fFrequency;
    float m_fFrequencyUpdateTime;
    float m_fLastUpdateTime;
    uint32_t unk5C;

    NiPSysTurbulenceFieldModifier* NiPSysFieldModifier_ctor();
};

// Creates a turbulence field modifier in the particle-system memory context.
NiPSysTurbulenceFieldModifier* NiPSysTurbulenceFieldModifier_CreateObject()
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x3e;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x60, 0, false);
    NiPSysTurbulenceFieldModifier* object = static_cast<NiPSysTurbulenceFieldModifier*>(memory);
    if (object)
    {
        object->NiPSysFieldModifier_ctor();
        object->m_fFrequency = 0;
        object->vtable = NiPSysTurbulenceFieldModifier_vftable;
        object->m_fLastUpdateTime = -FLT_MAX;
        object->m_fFrequencyUpdateTime = 10000.0f;
    }
    etMemContextS = saved.value;
    return object;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_CreateObject

// @f4 0x141c7b090  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:29
uint64_t NiPSysFieldModifier_ctor_char(float, uint64_t, uint64_t, uint64_t, float, uint8_t, float);

extern unsigned char NiPSysTurbulenceFieldModifier_vftable[];

uint64_t NiPSysTurbulenceFieldModifier_ctor_char(uint64_t self, uint64_t pcName, uint64_t pkFieldObj, uint64_t fMagnitude, float fAttenuation, uint64_t bUseMaxDistance, float fMaxDistance, float fFrequency)
{
    NiPSysFieldModifier_ctor_char(fAttenuation, pcName, pkFieldObj, fMagnitude, fAttenuation, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(bUseMaxDistance))), fMaxDistance);
    *reinterpret_cast<uint32_t*>(self + 0x58) = 0xff7fffffu;
    const float value731 = 9.99999975e-05f;
    *reinterpret_cast<float*>(self + 0x50) = fFrequency;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiPSysTurbulenceFieldModifier_vftable);
    if (!(fFrequency >= value731)) {
        *reinterpret_cast<uint32_t*>(self + 0x54) = 0x461c4000;
    } else {
        const float value1061 = 1.0f;
        *reinterpret_cast<float*>(self + 0x54) = (value1061 / fFrequency);
    }
    return self;
}

// @f4 0x141c7b490  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:208
namespace ns_NiPSysTurbulenceFieldModifier_ProcessClone {
// NiPSysTurbulenceFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.


void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)k, 0);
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

struct NiPSysTurbulenceFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysTurbulenceFieldModifier_ProcessClone(NiPSysTurbulenceFieldModifier* self, NiCloningProcess& kCloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, &kCloning);
    NiObject* clone = 0;
    kCloning.cloneMap.Lookup((NiObject*)self, clone);
    NiPSysTurbulenceFieldModifier* dest = (NiPSysTurbulenceFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = kCloning.cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_ProcessClone

// @f4 0x141c7b5a0  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:46
namespace ns_NiPSysTurbulenceFieldModifier_ctor {
struct NiPSysTurbulenceFieldModifier;

void NiPSysFieldModifier_ctor(NiPSysTurbulenceFieldModifier* modifier); // base class constructor

// src: RTTI
struct NiPSysTurbulenceFieldModifier
{
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable.
    NiPSysTurbulenceFieldModifier() {}
    virtual void unk00();

    NiPSysTurbulenceFieldModifier* NiPSysTurbulenceFieldModifier_ctor();

    uint8_t unk08[0x48];
    float   frequency;      // 0x50
    float   updateInterval; // 0x54
    float   lastUpdate;     // 0x58
};

// Constructor, written out by hand: base class, vtable, then the members.
NiPSysTurbulenceFieldModifier* NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier_ctor()
{
    NiPSysFieldModifier_ctor(this);
    this->NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier();
    frequency = 0.0f;
    lastUpdate = -FLT_MAX;
    updateInterval = 10000.0f;
    return this;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_ctor

// @f4 0x141c7b5e0  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:138
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysTurbulenceFieldModifier_UpateNoAttenuationNoDistance {
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3& operator+=(NiPoint3& a, const NiPoint3& b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

namespace BSRandom { float Float(float afMin, float afMax); }


class NiParticlesData : public NiRefObject
{
public:
    unsigned int geometryGroup;
    unsigned short m_usVertices;
    unsigned char remainingParticleData[0x7a];
};

class NiPSysData : public NiParticlesData
{
public:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};


class NiPSysTurbulenceFieldModifier : public NiPSysFieldModifier
{
public:
    void UpateNoAttenuationNoDistance(float, NiPSysData* pkData);
    float m_fFrequency;
    float m_fFrequencyUpdateTime;
    float m_fLastUpdateTime;
};
// src: PC_PDB_2019 0x141c7b5e0
void NiPSysTurbulenceFieldModifier::UpateNoAttenuationNoDistance(float, NiPSysData* pkData)
{
    for (unsigned short us = 0; us < pkData->m_usVertices; us++)
    {
        NiParticleInfo* pkInfo = &pkData->m_pkParticleInfo[us];
        float fX = BSRandom::Float(-1.0f, 1.0f);
        float fY = BSRandom::Float(-1.0f, 1.0f);
        float fZ = BSRandom::Float(-1.0f, 1.0f);
        const float magnitude = m_fMagnitude;
        NiPoint3 delta(magnitude * fX, magnitude * fY, magnitude * fZ);
        delta += pkInfo->m_kVelocity;
        pkInfo->m_kVelocity = delta;
    }
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_UpateNoAttenuationNoDistance
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c7b6e0  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:159
namespace ns_NiPSysTurbulenceFieldModifier_UpateNoAttenuation {
extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
  NiPoint3 displacementTo(NiPoint3 point) const {
    return NiPoint3(point.x - x, point.y - y, point.z - z);
  }
  NiPoint3 operator+(const NiPoint3 &other) const {
    return NiPoint3(x + other.x, y + other.y, z + other.z);
  }

  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  float lengthSquared() const { return x * x + y * y + z * z; }
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
};

struct __declspec(align(16)) PackedVector {
  float cells[4];
  PackedVector(__m128 v) { _mm_store_ps(cells, v); }
  operator __m128() const { return _mm_load_ps(cells); }
  PackedVector &operator+=(PackedVector rhs) {
    _mm_store_ps(cells, _mm_add_ps(*this, rhs));
    return *this;
  }
};

struct NiMatrix3 {
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];

  NiMatrix3 transpose() const {
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    PackedVector ab = _mm_shuffle_ps(row[0], row[1], 0x44);
    PackedVector abHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    PackedVector cd = _mm_shuffle_ps(row[2], fourth, 0x44);
    PackedVector cdHigh = _mm_shuffle_ps(row[2], fourth, 0xee);
    NiMatrix3 result;
    result.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
    result.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
    result.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
    return result;
  }

  PackedVector rotate(__m128 v) const {
    NiMatrix3 weighted;
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(static_cast<__m128>(weighted.row[0]),
                                 static_cast<__m128>(weighted.row[1])),
                      static_cast<__m128>(weighted.row[2]));
  }
};

struct AffineMatrix {
  NiMatrix3 rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
  AffineMatrix inverse() const {
    AffineMatrix result;
    result.rotation = rotation.transpose();
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
    __m128 reciprocal =
        _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(vector(), vector(), 0xff));
    __m128 offset = result.rotation.rotate(negative);
    offset = _mm_mul_ps(offset, reciprocal);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
    return result;
  }

  AffineMatrix operator*(const AffineMatrix &rhs) const {
    AffineMatrix result;
    result.rotation.row[0] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[0]));
    result.rotation.row[1] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[1]));
    result.rotation.row[2] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[2]));
    PackedVector x(_mm_mul_ps(static_cast<__m128>(rotation.row[0]),
                              _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0)));
    PackedVector z(
        _mm_mul_ps(static_cast<__m128>(rotation.row[2]),
                   _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa)));
    PackedVector y(
        _mm_mul_ps(static_cast<__m128>(rotation.row[1]),
                   _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55)));
    x += y;
    z += x;
    __m128 rotated = z;
    __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
    __m128 translation = _mm_and_ps(vector(), DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(rhs.vector(), DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    return result;
  }
};

struct NiTransform {
  NiMatrix3 rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  NiTransform() : scale(1.0f) {}

  NiTransform &operator=(const NiTransform &src) {
    rotation.row[0] = static_cast<__m128>(src.rotation.row[0]);
    rotation.row[1] = static_cast<__m128>(src.rotation.row[1]);
    rotation.row[2] = static_cast<__m128>(src.rotation.row[2]);
    setVector(src.vector());
    return *this;
  }
  NiTransform(const NiTransform &src) { *this = src; }
  AffineMatrix load() const {
    AffineMatrix value;
    value.rotation = rotation;
    value.setVector(vector());
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation = value.rotation;
    setVector(value.vector());
  }
  NiTransform inverse() const {
    NiTransform result;
    result.store(load().inverse());
    return result;
  }
  NiTransform operator*(const NiTransform &rhs) const {
    NiTransform result;
    result.store(load() * rhs.load());
    return result;
  }
};

struct SceneObject {
  unsigned char objectState[0x30];
  NiTransform local;
  NiTransform world;
};

struct NiPSysTurbulenceFieldModifier {
  unsigned char modifierState[0x20];
  SceneObject *target;
  unsigned char modifierFlags[8];
  SceneObject *field;
  float magnitude;
  float attenuation;
  unsigned int fieldFlags;
  float maximumDistance;
  float maximumDistanceSquared;
};

struct NiParticleInfo {
  NiPoint3 m_kVelocity;
  float m_fAge;
  float m_fLifeSpan;
  float m_fLastUpdate;
  unsigned char particleState[8];
};

struct NiPSysData {
  unsigned char geometryState[0x14];
  unsigned short activeCount;
  unsigned char particleState[0x7a];
  NiParticleInfo *particles;
};

extern float BSRandom_Float(float minimum, float maximum);
// src: RTTI identifies the turbulence field modifier that calls this routine.
void ApplyTurbulenceWithinRadius(const NiPSysTurbulenceFieldModifier &modifier,
                                 float time, NiPSysData &pkData,
                                 const NiPoint3 *apVerts) {
  NiTransform field = modifier.field->world;
  const NiTransform &target = modifier.target->world;
  NiTransform inverse;
  inverse = target.inverse();
  NiTransform relative;
  relative = inverse * field;
  for (unsigned short i = 0; i < pkData.activeCount; ++i) {
    NiParticleInfo &particle = pkData.particles[i];
    if (relative.translation.displacementTo(apVerts[i]).lengthSquared() >
        modifier.maximumDistanceSquared)
      continue;
    NiPoint3 direction;
    direction.x = BSRandom_Float(-1.0f, 1.0f);
    direction.y = BSRandom_Float(-1.0f, 1.0f);
    direction.z = BSRandom_Float(-1.0f, 1.0f);
    particle.m_kVelocity = particle.m_kVelocity + direction * modifier.magnitude;
  }
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_UpateNoAttenuation

// @f4 0x141c7ba30  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:236
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysTurbulenceFieldModifier_CreateObject();

void CreateNS_NiPSysTurbulenceFieldModifier_Create(void)
{
    NiPSysTurbulenceFieldModifier_CreateObject();
    return;
}

// @f4 0x141c7ba50
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysTurbulenceFieldModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c7bab0  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.h:29
namespace ns_NiPSysTurbulenceFieldModifier_GetRTTI {
extern const NiRTTI NiPSysTurbulenceFieldModifier_ms_RTTI;

class NiPSysTurbulenceFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysTurbulenceFieldModifier::GetRTTI() const
{
    return &NiPSysTurbulenceFieldModifier_ms_RTTI;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_GetRTTI

// @f4 0x141c7bac0  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.inl:21
void NiPSysTurbulenceFieldModifier_SetFrequency(uint64_t self, float fFrequency)
{
    const float value1 = 9.99999975e-05f;
    *reinterpret_cast<float*>(self + 0x50) = fFrequency;
    if (!(fFrequency >= value1)) {
        *reinterpret_cast<uint32_t*>(self + 0x54) = 0x461c4000;
    } else {
        const float value221 = 1.0f;
        *reinterpret_cast<float*>(self + 0x54) = (value221 / fFrequency);
    }
}

// @f4 0x142af3e10  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysTurbulenceFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysTurbulenceFieldModifier type by name.  src: STRING "NiPSysTurbulenceFieldModifier"
void init_NiPSysTurbulenceFieldModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysTurbulenceFieldModifier_ms_RTTI, "NiPSysTurbulenceFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
