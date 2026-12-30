// Functions of gamebryo/corelibs/niparticle/NiPSysVolumeEmitter in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "shared/NiColorA.h"
#include "NiAVObject.h"

// @f4 0x141c7f600  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.cpp:71
void NiPSysEmitter_CopyMembers();

void NiPSysVolumeEmitter_CopyMembers(void)
{
    NiPSysEmitter_CopyMembers();
    return;
}

// @f4 0x141c7f610  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.cpp:105
// NiPSysVolumeEmitter::LoadBinary (vtable slot 27): loads the base emitter data, then reads
// the link id of the emitter object.

struct NiPSysVolumeEmitter;
struct NiStream;

void NiPSysEmitter_LoadBinary(NiPSysVolumeEmitter* self, NiStream* stream);
void NiStream_ReadLinkID(NiStream* stream);

void NiPSysVolumeEmitter_LoadBinary(NiPSysVolumeEmitter* self, NiStream* stream)
{
	NiPSysEmitter_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
}

// @f4 0x141c7f640  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.cpp:112
namespace ns_NiPSysVolumeEmitter_LinkObject {
struct NiPSysVolumeEmitter;

struct NiPSysVolumeEmitter
{
	char pad00[0x70];
	unsigned __int64 m_pkEmitterObj;
};

unsigned __int64 NiPSysEmitter_LinkObject();
unsigned __int64 NiStream_GetObjectFromLinkID(unsigned __int64);

void NiPSysVolumeEmitter_LinkObject(NiPSysVolumeEmitter* apThis, unsigned __int64 kStream)
{
	unsigned __int64 linkObject = NiPSysEmitter_LinkObject();
	unsigned __int64 v0 = linkObject;
	unsigned __int64 objectFromLinkID = NiStream_GetObjectFromLinkID(kStream);
	unsigned __int64 v1 = objectFromLinkID;
	apThis->m_pkEmitterObj = v1;
}
}   // namespace ns_NiPSysVolumeEmitter_LinkObject

// @f4 0x141c7f680  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.cpp:119
void NiPSysEmitter_RegisterStreamables();

void NiPSysVolumeEmitter_RegisterStreamables(void)
{
    NiPSysEmitter_RegisterStreamables();
    return;
}

// @f4 0x141c7f690  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.cpp:124
namespace ns_NiPSysVolumeEmitter_SaveBinary {
class NiStream;
struct NiPSysVolumeEmitter;

class NiStream
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void RegisterFixedString();
	virtual void RegisterSaveObject();
	virtual void ChangeObject();
	virtual void GetLinkIDFromObject();
	virtual void SaveLinkID(unsigned __int64);
};

struct NiPSysVolumeEmitter
{
	char pad00[0x70];
	unsigned __int64 m_pkEmitterObj;
};

void NiPSysEmitter_SaveBinary();

void NiPSysVolumeEmitter_SaveBinary(NiPSysVolumeEmitter* apThis, NiStream& kStream)
{
	NiPSysEmitter_SaveBinary();
	kStream.SaveLinkID(apThis->m_pkEmitterObj);
}
}   // namespace ns_NiPSysVolumeEmitter_SaveBinary

// @f4 0x141c7f6d0  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.cpp:131
namespace ns_NiPSysVolumeEmitter_IsEqual {
// NiPSysVolumeEmitter::IsEqual (vtable slot 31): equal when the base emitter
// data matches and both either have or lack an emitter object.

class NiAVObject;
struct NiPSysVolumeEmitter
{
	char pad00[0x70];
	NiAVObject* emitterObj;  // +0x70
};

bool NiPSysEmitter_IsEqual(NiPSysVolumeEmitter* self, NiPSysVolumeEmitter* other);

bool NiPSysVolumeEmitter_IsEqual(NiPSysVolumeEmitter* self, NiPSysVolumeEmitter* pkObject)
{
	if (!NiPSysEmitter_IsEqual(self, pkObject))
		return false;
	if (self->emitterObj && !pkObject->emitterObj || !self->emitterObj && pkObject->emitterObj)
		return false;
	return true;
}
}   // namespace ns_NiPSysVolumeEmitter_IsEqual

// @f4 0x141c7f730  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.cpp:76
// ProcessClone (vtable slot 32): the clone takes the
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

struct Owner {
    char pad00[0x70];
    NiObject* fieldObj; // +0x70
};

void NiPSysVolumeEmitter_ProcessClone(Owner* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner* dest = (Owner*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}

// @f4 0x141c7f840  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.cpp:33
namespace ns_NiPSysVolumeEmitter_ctor_char {


// src: RTTI
class NiPSysEmitter
{
public:
    virtual void Unk00();
    char pad[0x68];

protected:
    NiPSysEmitter(const char* name, uint32_t id, float f1, float f2, float f3, float f4, float f5, float f6,
                  NiColorA color, float g1, float g2, float g3, float g4);
};

// src: RTTI
class NiPSysVolumeEmitter : public NiPSysEmitter
{
public:
    NiPSysVolumeEmitter(const char* name, NiAVObject* emitterObject, float f1, float f2, float f3,
                        float f4, float f5, float f6, NiColorA color, float g1, float g2, float g3, float g4);
    virtual void DeleteThis();

    NiAVObject* emitterObject;    // 0x70
};

NiPSysVolumeEmitter::NiPSysVolumeEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fSpeed, float fSpeedVar,
                                         float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius,
                                         float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
    : NiPSysEmitter(pcName, 1000, fSpeed, fSpeedVar, fDeclination, fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor, fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar)
{
    emitterObject = pkEmitterObj;
}
}   // namespace ns_NiPSysVolumeEmitter_ctor_char

// @f4 0x141c7f930  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.cpp:37
namespace ns_NiPSysVolumeEmitter_ctor {
struct NiPSysVolumeEmitter
{
	void** pVtable;
	char pad08[0x68];
	unsigned __int64 m_pkEmitterObj;
};
extern void* NiPSysVolumeEmitter_vftable[];
void NiPSysEmitter_ctor(NiPSysVolumeEmitter* apThis);

NiPSysVolumeEmitter* NiPSysVolumeEmitter_ctor(NiPSysVolumeEmitter* apThis)
{
	NiPSysEmitter_ctor(apThis);
	apThis->pVtable = NiPSysVolumeEmitter_vftable;
	apThis->m_pkEmitterObj = 0;
	return apThis;
}
}   // namespace ns_NiPSysVolumeEmitter_ctor

// @f4 0x141c7f960  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.cpp:42
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysVolumeEmitter_ComputeInitialPositionAndVelocity {
#define NIPOINT3_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct __declspec(align(16)) PackedVector {
  float cells[4];
  PackedVector(__m128 v) { _mm_store_ps(cells, v); }
  operator __m128() const { return _mm_load_ps(cells); }
  PackedVector &operator+=(PackedVector rhs) {
    _mm_store_ps(cells, _mm_add_ps(*this, rhs));
    return *this;
  }
};

struct RotationRows {
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];

  RotationRows transpose() const {
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    PackedVector lowXY = _mm_shuffle_ps(row[0], row[1], 0x44);
    PackedVector highXY = _mm_shuffle_ps(row[0], row[1], 0xee);
    PackedVector lowZW = _mm_shuffle_ps(row[2], fourth, 0x44);
    PackedVector highZW = _mm_shuffle_ps(row[2], fourth, 0xee);
    RotationRows result;
    result.row[0] = _mm_shuffle_ps(lowXY, lowZW, 0x88);
    result.row[1] = _mm_shuffle_ps(lowXY, lowZW, 0xdd);
    result.row[2] = _mm_shuffle_ps(highXY, highZW, 0x88);
    return result;
  }

  PackedVector rotate(__m128 v) const {
    RotationRows weighted;
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(static_cast<__m128>(weighted.row[0]),
                                 static_cast<__m128>(weighted.row[1])),
                      static_cast<__m128>(weighted.row[2]));
  }
};

struct AffineMatrix {
  RotationRows rotation;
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
    PackedVector y =
        _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55),
                   static_cast<__m128>(rotation.row[1]));
    PackedVector z =
        _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa),
                   static_cast<__m128>(rotation.row[2]));
    PackedVector x = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0),
                                static_cast<__m128>(rotation.row[0]));
    PackedVector xy = x;
    xy += y;
    __m128 rotated = _mm_add_ps(xy, z);
    __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
    __m128 translation = _mm_and_ps(vector(), DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(rhs.vector(), DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    return result;
  }
};

struct PackedTransform {
  RotationRows rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  PackedTransform() : scale(1.0f) {}

  explicit PackedTransform(const NiTransform &src) {
    rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
    rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
    rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
    scale = 1.0f;
    setVector(_mm_load_ps(&src.m_Translate.x));
  }
  AffineMatrix load() const {
    AffineMatrix value;
    value.rotation.row[0] = static_cast<__m128>(rotation.row[0]);
    value.rotation.row[1] = static_cast<__m128>(rotation.row[1]);
    value.rotation.row[2] = static_cast<__m128>(rotation.row[2]);
    value.setVector(vector());
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation = value.rotation;
    setVector(value.vector());
  }
  void Invert(PackedTransform &result) const {
    result.store(load().inverse());
  }
  NiTransform operator*(const PackedTransform &rhs) const {
    AffineMatrix product = load() * rhs.load();
    NiTransform result;
    result.m_fScale = 1.0f;
    _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, product.rotation.row[0]);
    _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, product.rotation.row[1]);
    _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, product.rotation.row[2]);
    _mm_store_ps(&result.m_Translate.x, product.vector());
    return result;
  }
};

struct SceneObject {
  unsigned char objectState[0x30];
  NiTransform m_kLocal;
  NiTransform m_kWorld;
};

class NiPSysVolumeEmitter;
struct VolumeEmitterVTable {
  void *baseMethods[50];
  void (*emit)(NiPSysVolumeEmitter *, const NiTransform &, NiPoint3 &,
               NiPoint3 &);
};
class NiPSysVolumeEmitter {
public:
  virtual void ComputeInitialPositionAndVelocity(NiPoint3 &, NiPoint3 &);
  void Emit(const NiTransform &transform, NiPoint3 &position,
            NiPoint3 &velocity) {
    const VolumeEmitterVTable *table =
        *reinterpret_cast<const VolumeEmitterVTable *const *>(this);
    table->emit(this, transform, position, velocity);
  }
  char modifierState[0x18];
  SceneObject *m_pkTarget;
  char emitterState[0x48];
  SceneObject *m_pkEmitterObj;
};

// src: PC_PDB_2019 0x141c7f960
void NiPSysVolumeEmitter::ComputeInitialPositionAndVelocity(
    NiPoint3 &kPosition, NiPoint3 &kVelocity) {
  if (m_pkEmitterObj) {
    PackedTransform kEmitter(m_pkEmitterObj->m_kWorld);
    PackedTransform kPSys(m_pkTarget->m_kWorld);
    PackedTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kEmitterToPSys = kInvPSys * kEmitter;
    Emit(kEmitterToPSys, kPosition, kVelocity);
  } else {
    NiTransform identity;
    identity.m_fScale = 1.0f;
    identity.MakeIdentity();
    Emit(identity, kPosition, kVelocity);
  }
}
}   // namespace ns_NiPSysVolumeEmitter_ComputeInitialPositionAndVelocity
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c7fc00
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Particle-system volume emitter (NiPSysVolumeEmitter).
struct ParticleVolumeEmitter
{
    ParticleVolumeEmitter* NiPSysVolumeEmitter_scalar_deleting_dtor(uint32_t flags);
};

void NiPSysModifier_dtor(ParticleVolumeEmitter* controller);

// Deleting destructor: runs the base destructor and frees the object when asked to.
ParticleVolumeEmitter* ParticleVolumeEmitter::NiPSysVolumeEmitter_scalar_deleting_dtor(uint32_t flags)
{
    NiPSysModifier_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}

// @f4 0x141c7fc60  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.h:25
namespace ns_NiPSysVolumeEmitter_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysVolumeEmitter_ms_RTTI;

class NiPSysVolumeEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysVolumeEmitter::GetRTTI() const
{
    return &NiPSysVolumeEmitter_ms_RTTI;
}
}   // namespace ns_NiPSysVolumeEmitter_GetRTTI

// @f4 0x142af4000  gamebryo/corelibs/niparticle/NiPSysVolumeEmitter.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysVolumeEmitter_ms_RTTI;
extern TypeInfo NiPSysEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysVolumeEmitter type by name.  src: STRING "NiPSysVolumeEmitter"
void init_NiPSysVolumeEmitter_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysVolumeEmitter_ms_RTTI, "NiPSysVolumeEmitter", &NiPSysEmitter_ms_RTTI);
}
