// Functions of gamebryo/corelibs/niparticle/NiPSysMeshEmitter in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiPoint3A.h"
#include <string.h>
#include <stddef.h>
#include "BSTArray.h"
#include <float.h>
#include <new>
#include "Setting.h"
#include "shared/OwnedRef.h"
#include "shared/VirtualObject.h"
#include "NiObject.h"
#include "shared/NiTNewInterface.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/BSTriShape.h"
#include "types/NiBinaryExtraData.h"
#include "types/NiPSysEmitter.h"

// @f4 0x141c588d0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:591
namespace ns_NiPSysMeshEmitter_CreateClone {
// NiPSysMeshEmitter::CreateClone (vtable slot 26): makes a new mesh emitter on
// the game heap (memory context 0x3E, 16-byte aligned), copies the base emitter
// members, the mesh array grow size, the emission settings and the emit axis.

extern __declspec(thread) uint32_t etMemContextS;

struct NiObject;
struct NiCloningProcess;

struct EmitterMeshArray_NiPSysMeshEmitter_CreateClone
{
	void* vtbl;             // +0x00
	void* data;             // +0x08
	uint16_t capacity;      // +0x10
	uint16_t freeIndex;     // +0x12
	uint16_t size;          // +0x14
	uint16_t growBy;        // +0x16
};

struct NiPSysMeshEmitter
{
	void* vtbl;
	char pad08[0x98];
	bool dirty;                             // +0xA0
	char padA1[0xF];
	EmitterMeshArray_NiPSysMeshEmitter_CreateClone meshes;  // +0xB0
	char padC8[0x18];
	uint32_t initVelocityType;              // +0xE0
	uint32_t emissionType;                  // +0xE4
	char padE8[8];
	__m128 emissionAxis;                    // +0xF0
};

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysMeshEmitter* NiPSysMeshEmitter_ctor(void* memory);
void NiPSysEmitter_CopyMembers(void* self, void* clone, void* cloning);
void NiTArray_SetSize_BSTriShape(EmitterMeshArray_NiPSysMeshEmitter_CreateClone* array, uint16_t growBy);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_NiPSysMeshEmitter_CreateClone
{
	explicit ContextSave_NiPSysMeshEmitter_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysMeshEmitter_CreateClone(NiPSysMeshEmitter* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysMeshEmitter_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysMeshEmitter), 0x10, true);
	NiPSysMeshEmitter* clone;
	if (memory)
		clone = NiPSysMeshEmitter_ctor(memory);
	else
		clone = 0;
	NiPSysEmitter_CopyMembers(self, clone, &kCloning);
	NiTArray_SetSize_BSTriShape(&clone->meshes, self->meshes.freeIndex);
	clone->initVelocityType = self->initVelocityType;
	clone->emissionType = self->emissionType;
	_mm_store_ps((float*)&clone->emissionAxis, _mm_load_ps((float*)&self->emissionAxis));
	clone->dirty = true;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysMeshEmitter_CreateClone

// @f4 0x141c589e0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:595
namespace ns_NiPSysMeshEmitter_CopyMembers {
uint64_t NiPSysEmitter_CopyMembers();
uint64_t NiTArray_SetSize_BSTriShape(uint64_t, uint32_t);

uint32_t NiPSysMeshEmitter_CopyMembers(uint64_t self, uint64_t pkDest)
{
    NiPSysEmitter_CopyMembers();
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(self + 0xc2);
    NiTArray_SetSize_BSTriShape(pkDest + 0xb0, static_cast<uint32_t>(value2));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(self + 0xe0);
    *reinterpret_cast<uint32_t*>(pkDest + 0xe0) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(self + 0xe4);
    *reinterpret_cast<uint32_t*>(pkDest + 0xe4) = value6;
    const __m128 value8 = _mm_load_ps(reinterpret_cast<const float*>(self + 0xf0));
    _mm_store_ps(reinterpret_cast<float*>(pkDest + 0xf0), value8);
    *reinterpret_cast<uint8_t*>(pkDest + 0xa0) = 1;
    return value6;
}
}   // namespace ns_NiPSysMeshEmitter_CopyMembers

// @f4 0x141c58a50  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:640
namespace ns_NiPSysMeshEmitter_LoadBinary {
// NiPSysMeshEmitter::LoadBinary (vtable slot 27): loads the base emitter
// data, the mesh link array, the initial velocity and emission types and the
// emission axis.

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
struct NiPSysMeshEmitter
{
	char pad00[0xE0];
	uint32_t velocityType;   // +0xE0
	uint32_t emissionType;   // +0xE4
	char padE8[8];
	NiPoint3 emissionAxis;   // +0xF0
};

void NiPSysEmitter_LoadBinary(NiPSysMeshEmitter* self, NiStream* stream);
void NiStream_ReadMultipleLinkIDs(NiStream* stream);

void NiPSysMeshEmitter_LoadBinary(NiPSysMeshEmitter* self, NiStream& kStream)
{
	NiPSysEmitter_LoadBinary(self, &kStream);
	NiStream_ReadMultipleLinkIDs(&kStream);
	StreamRead(&kStream, &self->velocityType, 4);
	StreamRead(&kStream, &self->emissionType, 4);
	NiPoint3_LoadBinary(&self->emissionAxis, &kStream);
}
}   // namespace ns_NiPSysMeshEmitter_LoadBinary

// @f4 0x141c58bd0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:679
namespace ns_NiPSysMeshEmitter_RegisterStreamables {
// src: PC_PDB_2019 0x141c58bd0
class NiStream;

class NiPSysMeshEmitter
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

extern bool NiPSysEmitter_RegisterStreamables(NiPSysMeshEmitter* emitter, NiStream& kStream);

// src: PC_PDB_2019 0x141c58bd0
bool NiPSysMeshEmitter::RegisterStreamables(NiStream& kStream)
{
    return NiPSysEmitter_RegisterStreamables(this, kStream);
}
}   // namespace ns_NiPSysMeshEmitter_RegisterStreamables

// @f4 0x141c58be0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:684
namespace ns_NiPSysMeshEmitter_SaveBinary {
class NiBinaryStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t position;
};


class NiStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void SaveLinkID(NiObject* object);

    uint8_t unk08[0x3a0 - 8];
    NiBinaryStream* output;
};

__forceinline void WriteValue(NiStream* stream, const void* value) {
    NiBinaryStream* output = stream->output;
    output->position += output->Write(value, 4);
}

struct NiPoint3A {
    void NiPoint3_SaveBinary(NiStream* stream);
};

struct NiPSysMeshEmitter {
    void NiPSysEmitter_SaveBinary(NiStream* stream);
    void NiPSysMeshEmitter_SaveBinary(NiStream& stream);

    uint8_t unk00[0xb8];
    NiObject** m_kGeomEmitterArray_m_pBase;
    uint8_t unkc0[2];
    uint16_t m_kGeomEmitterArray_m_usSize;
    uint8_t unkc4[0x1c];
    uint32_t m_eInitVelocityType;
    uint32_t m_eEmissionType;
    uint8_t unke8[8];
    NiPoint3A bound;
};

// Saves the holder to the stream.
void NiPSysMeshEmitter::NiPSysMeshEmitter_SaveBinary(NiStream& kStream) {
    NiPSysEmitter_SaveBinary(&kStream);
    uint32_t uiGeomEmittersSize = m_kGeomEmitterArray_m_usSize;
    WriteValue(&kStream, &uiGeomEmittersSize);
    for (uint32_t i = 0; i < uiGeomEmittersSize; ++i) {
        kStream.SaveLinkID(m_kGeomEmitterArray_m_pBase[i]);
    }
    WriteValue(&kStream, &m_eInitVelocityType);
    WriteValue(&kStream, &m_eEmissionType);
    bound.NiPoint3_SaveBinary(&kStream);
}
}   // namespace ns_NiPSysMeshEmitter_SaveBinary

// @f4 0x141c590b0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:565
namespace ns_NiPSysMeshEmitter_AddGeometryEmitter {
// src: PC_PDB_2019 0x141c590b0

class BSTriShape {
public:
    virtual ~BSTriShape();
    virtual void Delete();

    void IncRefCount() {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            Delete();
    }

private:
    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_object(object) {}

    T* m_object;
};


template <class T, class Alloc>
class NiTArray {
public:
    unsigned int AddFirstEmpty(const T& element);
};

class NiPSysMeshEmitter {
public:
    void AddGeometryEmitter(BSTriShape* pkGeomEmitter);

private:
    char reservedBeforeChanged[0xa0];
    bool bGeomListChanged;
    char reservedBeforeEmitters[0xf];
    NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > > m_kGeomEmitterArray;
};

void NiPSysMeshEmitter::AddGeometryEmitter(BSTriShape* pkGeomEmitter) {
    if (!pkGeomEmitter)
        return;

    NiPointer<BSTriShape> emitter(pkGeomEmitter);
    pkGeomEmitter->IncRefCount();
    m_kGeomEmitterArray.AddFirstEmpty(emitter);
    pkGeomEmitter->DecRefCount();
    bGeomListChanged = true;
}
}   // namespace ns_NiPSysMeshEmitter_AddGeometryEmitter

// @f4 0x141c59110  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:577
namespace ns_NiPSysMeshEmitter_AddNiGeometryEmitter {
struct NiGeometry
{
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;

    long m_uiRefCount;
};

struct NiPSysMeshEmitter
{
    uint8_t unk00[0xc8];
    void* listener;
    void AddNiGeometryEmitter(NiGeometry* object);
};

void NiTArray_AddFirstEmpty_NiGeometry(void* self, NiGeometry** object);

void NiPSysMeshEmitter::AddNiGeometryEmitter(NiGeometry* object)
{
    if (object != 0)
    {
        NiGeometry* current = object;
        _InterlockedIncrement(&object->m_uiRefCount);
        NiTArray_AddFirstEmpty_NiGeometry((uint8_t*)this + 0xc8, &current);
        if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_NiPSysMeshEmitter_AddNiGeometryEmitter

// @f4 0x141c593e0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:198
namespace ns_NiPSysMeshEmitter_QEmitRateMultiplier {
struct NiPSysMeshEmitter {
    char pad[0xa0];
    bool bGeomListChanged;
    float fSurfaceArea;
    bool bUseEmitterSizeAdjustments;
};

void NiPSysMeshEmitter_RecomputeCDFs(NiPSysMeshEmitter* self);

float NiPSysMeshEmitter_QEmitRateMultiplier(NiPSysMeshEmitter* self)
{
    if (self->bUseEmitterSizeAdjustments) {
        if (self->bGeomListChanged) {
            NiPSysMeshEmitter_RecomputeCDFs(self);
            self->bGeomListChanged = false;
        }
        return powf(self->fSurfaceArea * 0.00004f, 0.33333f);
    }
    return 1.0f;
}
}   // namespace ns_NiPSysMeshEmitter_QEmitRateMultiplier

// @f4 0x141c59440  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:212
namespace ns_NiPSysMeshEmitter_QRadiusMultiplier {
extern "C" float powf(float, float);

class NiPSysMeshEmitter
{
    char pad0[0x98];
protected:
    bool bGeomListChanged;            // 0xA0
    float fSurfaceArea;               // 0xA4
    bool bUseEmitterSizeAdjustments;  // 0xA8
    void RecomputeCDFs();
    virtual float QRadiusMultiplier();
};

// src: PC_PDB_2019 0x141c59440
float NiPSysMeshEmitter::QRadiusMultiplier()
{
    if (bUseEmitterSizeAdjustments)
    {
        if (bGeomListChanged)
        {
            RecomputeCDFs();
            bGeomListChanged = false;
        }

        return powf(fSurfaceArea * 4e-5f, 0.33333f);
    }

    return 1.0f;
}
}   // namespace ns_NiPSysMeshEmitter_QRadiusMultiplier

// @f4 0x141c594a0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:227
namespace ns_NiPSysMeshEmitter_ComputeInitialPositionAndVelocity {
struct Mesh
{
    char pad000[0x140];
    void* data;                 // 0x140
};

struct Slot
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

class NiPSysMeshEmitter
{
public:
    void NiPSysMeshEmitter_ComputeInitialPositionAndVelocity(void* a, void* b);

    void NiPSysMeshEmitter_EmitFromFace(Mesh* mesh, Slot* slot, void* a, void* b);
    void NiPSysMeshEmitter_EmitFromSkinnedVertex(Mesh* mesh, void* a, void* b);
    void NiPSysMeshEmitter_EmitFromSkinnedFace(Mesh* mesh, Slot* slot, void* a, void* b);
    void NiPSysMeshEmitter_RecomputeCDFs();

    char pad000[0x70];
    void* source;               // 0x70
    char pad078[0x10];
    Slot* slots;      // 0x88
    char pad090[0x10];
    uint8_t dirty;              // 0xa0
    char pad0a1[0x17];
    Mesh** meshes;    // 0xb8
    char pad0c0[4];
    uint16_t meshCount;         // 0xc4
    char pad0c6[0x1e];
    uint32_t mode;              // 0xe4
};

uint32_t WeightedRandom_BinarySearch(void* source, uint32_t count);

void NiPSysMeshEmitter::NiPSysMeshEmitter_ComputeInitialPositionAndVelocity(void* kPosition, void* kVelocity)
{
    uint32_t count = meshCount;
    if (count)
    {
        if (dirty)
        {
            NiPSysMeshEmitter_RecomputeCDFs();
            dirty = 0;
        }
        uint32_t index = WeightedRandom_BinarySearch(source, count);
        if (index < meshCount)
        {
            Mesh* mesh = meshes[index];
            if (mesh)
            {
                void* data = mesh->data;
                switch (mode)
                {
                case 1:
                case 3:
                    if (data)
                        NiPSysMeshEmitter_EmitFromSkinnedFace(mesh, &slots[index], kPosition, kVelocity);
                    else
                        NiPSysMeshEmitter_EmitFromFace(mesh, &slots[index], kPosition, kVelocity);
                    break;
                case 2:
                case 4:
                    break;
                default:
                    if (data)
                        NiPSysMeshEmitter_EmitFromSkinnedVertex(mesh, kPosition, kVelocity);
                    break;
                }
            }
        }
    }
}
}   // namespace ns_NiPSysMeshEmitter_ComputeInitialPositionAndVelocity

// @f4 0x141c595a0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:304
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_NiPSysMeshEmitter_EmitFromFace {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


namespace DirectX {
namespace PackedVector {
float XMConvertHalfToFloat(unsigned short Value);
}
}
namespace BSRandom {
float Float0To1();
}
// The key passed to GetExtraData is the address of a global string handle.
extern const BSFixedString BSPositionData_TagS;
extern const __m128 DirectX_g_XMQNaN;
extern const __m128 DirectX_g_XMInfinity;
// WeightedRandom_BinarySearch lives in an anonymous namespace, so it is declared by address.
extern unsigned int WeightedRandom_BinarySearch(float const *apCDF, unsigned int auiCount);






class NiPSysMeshEmitter : public NiPSysEmitter {
public:
  enum InitialVelocityType { VELOCITY_USE_NORMALS = 0 };
  enum MeshEmissionType { EMIT_FROM_FACE_SURFACE = 3 };
  char geometryLists[0x70];
  InitialVelocityType m_eInitVelocityType;
  MeshEmissionType m_eEmissionType;

protected:
  void TransformIntoCoordinateSpace(NiAVObject *pkObj, NiPoint3A &kPosition,
                                    NiPoint3A &kVelocity);
  bool EmitFromFace(BSTriShape *pkGeomEmitter,
                    const BSTArray<float, BSTArrayHeapAllocator> &TriangleCDF,
                    NiPoint3 &kPosition, NiPoint3 &kVelocity);
};

// The half-float streams expand into aligned SIMD vectors.
typedef __declspec(align(16)) NiPoint3A MeshPoint;

static inline void GetHalf3(NiPoint3A &out, const unsigned short *base,
                            unsigned index) {
  const unsigned short *h = base + 3u * index;
  out.x = DirectX::PackedVector::XMConvertHalfToFloat(h[0]);
  out.y = DirectX::PackedVector::XMConvertHalfToFloat(h[1]);
  out.z = DirectX::PackedVector::XMConvertHalfToFloat(h[2]);
}

static inline __m128 Normalize(__m128 V) {
  __m128 vLengthSq = _mm_mul_ps(V, V);
  __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x99);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
  __m128 vResult = _mm_mul_ps(_mm_rsqrt_ps(vLengthSq), V);
  return _mm_and_ps(vResult, _mm_cmpneq_ps(vResult, DirectX_g_XMQNaN));
}

static inline float Length(const NiPoint3A &V) {
  __m128 vLengthSq = _mm_mul_ps(V, V);
  __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x66);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
  __m128 vResult = _mm_sqrt_ps(vLengthSq);
  vResult = _mm_and_ps(vResult, _mm_cmpneq_ps(vResult, DirectX_g_XMInfinity));
  return _mm_cvtss_f32(vResult);
}

static inline float FastSqrt(float x) {
  float half = x * 0.5f;
  int i;
  memcpy(&i, &x, sizeof(i));
  i = 0x5f3759df - (i >> 1);
  float y;
  memcpy(&y, &i, sizeof(y));
  return (1.5f - half * y * y) * y * x;
}

// src: PC_PDB_2019 0x141c595a0
bool NiPSysMeshEmitter::EmitFromFace(
    BSTriShape *pkGeomEmitter,
    const BSTArray<float, BSTArrayHeapAllocator> &TriangleCDF,
    NiPoint3 &kPosition, NiPoint3 &kVelocity) {
  bool emitted;
  if (pkGeomEmitter) {
    NiBinaryExtraData *pData = static_cast<NiBinaryExtraData *>(
        pkGeomEmitter->GetExtraData(BSPositionData_TagS));
    if (pData) {
      MeshPoint position(kPosition);
      MeshPoint velocity(kVelocity);

      unsigned count = pkGeomEmitter->VertexCount;
      const unsigned short *positions =
          reinterpret_cast<const unsigned short *>(pData->m_pcBinaryData);
      const unsigned short *normals = positions + 3u * count;
      const unsigned short *triangles = normals + 3u * count;

      unsigned int uiTriangle =
          WeightedRandom_BinarySearch(static_cast<const float *>(TriangleCDF.data),
                        pkGeomEmitter->TriangleCount);
      const size_t offset = uiTriangle + uiTriangle + uiTriangle;
      unsigned i0 = triangles[offset];
      unsigned i1 = triangles[offset + 1];
      unsigned i2 = triangles[offset + 2];

      MeshPoint vertex0;
      GetHalf3(vertex0, positions, i0);
      MeshPoint vertex1;
      GetHalf3(vertex1, positions, i1);
      MeshPoint vertex2;
      GetHalf3(vertex2, positions, i2);

      position = _mm_mul_ps(_mm_add_ps(_mm_add_ps(vertex0, vertex1), vertex2),
                            _mm_set1_ps(1.0f / 3.0f));

      if (m_eInitVelocityType == VELOCITY_USE_NORMALS) {
        MeshPoint normal0;
        GetHalf3(normal0, normals, i0);
        MeshPoint normal1;
        GetHalf3(normal1, normals, i1);
        MeshPoint normal2;
        GetHalf3(normal2, normals, i2);
        normal0 = _mm_mul_ps(
            _mm_add_ps(_mm_add_ps(normal0, normal1), normal2),
            _mm_set1_ps(1.0f / 3.0f));
        normal0 = Normalize(normal0);
        float speed = Length(velocity);
        const __m128 &magnitude = _mm_set1_ps(speed);
        velocity = _mm_mul_ps(normal0, magnitude);
      }

      if (m_eEmissionType == EMIT_FROM_FACE_SURFACE) {
        float r1 = FastSqrt(BSRandom::Float0To1());
        float r2 = BSRandom::Float0To1();
        float weight0 = 1.0f - r1;
        float complement = 1.0f - r2;
        float weight2 = r2 * r1;
        float weight1 = complement * r1;
        const NiPoint3A &term2 = _mm_mul_ps(vertex2, _mm_set1_ps(weight2));
        const NiPoint3A &term1 = _mm_mul_ps(vertex1, _mm_set1_ps(weight1));
        const __m128 &term0 = _mm_mul_ps(vertex0, _mm_set1_ps(weight0));
        const __m128 &edge = _mm_add_ps(term0, term1);
        position = _mm_add_ps(edge, term2);
      }

      TransformIntoCoordinateSpace(pkGeomEmitter, position, velocity);
      kPosition = position;
      kVelocity = velocity;
      emitted = true;
    } else {
      emitted = false;
    }
  } else {
    emitted = false;
  }
  return emitted;
}
}   // namespace ns_NiPSysMeshEmitter_EmitFromFace
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141c5ab70  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:82
namespace ns_WeightedRandom_BinarySearch {
extern "C" float BSRandom_Float0To1();

// Locates a generated value within a sorted array of floats, returning the
// index of a match or the position at which the value belongs.
int WeightedRandom_BinarySearch(float* apCDF, int auiCount)
{
    if (auiCount == 1)
        return 0;

    float value = BSRandom_Float0To1();
    int low = 0;
    int high = auiCount - 1;
    if (high < 0)
        return 0;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        float x = apCDF[mid];

        // A gap immediately before this element fixes the insertion point.
        if (x > value && (mid == 0 || value > apCDF[mid - 1]))
            return mid;

        if (!(x >= value))
            low = mid + 1;
        else if (x > value)
            high = mid - 1;
        else
            return mid;
    }
    return 0;
}
}   // namespace ns_WeightedRandom_BinarySearch

// @f4 0x141c5aeb0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:637
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysMeshEmitter_CreateObject();

void CreateNS_NiPSysMeshEmitter_Create(void)
{
    NiPSysMeshEmitter_CreateObject();
    return;
}

// @f4 0x141c5aec0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
namespace ns_NiBinaryStreamLoadEnum_NiPSysMeshEmitter_InitialVelocityType {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoadEnum_NiPSysMeshEmitter_InitialVelocityType(NiBinaryStream* is, void* pValue)
{
	is->m_uiAbsoluteCurrentPos += is->Read(pValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiPSysMeshEmitter_InitialVelocityType

// @f4 0x141c5aee0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
// Data stream with a running position; reads go through its sixth virtual function.
class DataStream
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual uint64_t ReadBytes(void* buffer, uint32_t size);

    uint64_t position;  // 0x08

    void NiBinaryStreamLoadEnum_NiPSysMeshEmitter_MeshEmissionType(uint32_t* value);
};

// Reads a 32-bit value and advances the position by the bytes read.
void DataStream::NiBinaryStreamLoadEnum_NiPSysMeshEmitter_MeshEmissionType(uint32_t* value)
{
    position += ReadBytes(value, sizeof(*value));
}

// @f4 0x141c5af00  gamebryo/corelibs/nisystem/nibinaryloadsave.h:130
namespace ns_NiBinaryStreamSaveEnum_NiPSysMeshEmitter_InitialVelocityType {
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* os, void* value)
{
    const size_t transferred = os->dispatch[6](os, value, 4);
    os->position += transferred;
}
}   // namespace ns_NiBinaryStreamSaveEnum_NiPSysMeshEmitter_InitialVelocityType

// @f4 0x141c5af20  gamebryo/corelibs/nisystem/nibinaryloadsave.h:130
namespace ns_NiBinaryStreamSaveEnum_NiPSysMeshEmitter_MeshEmissionType {
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* os, void* value)
{
    const size_t transferred = os->dispatch[6](os, value, 4);
    os->position += transferred;
}
}   // namespace ns_NiBinaryStreamSaveEnum_NiPSysMeshEmitter_MeshEmissionType

// @f4 0x141c5af40  gamebryo/corelibs/nimain/NiStream.inl:42
namespace ns_NiStreamLoadEnum_NiPSysMeshEmitter_InitialVelocityType {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiStreamLoadEnum_NiPSysMeshEmitter_InitialVelocityType(char* kStream, void* value)
{
	NiBinaryStream* pStream = *reinterpret_cast<NiBinaryStream**>(kStream + 0x398);
	pStream->m_uiAbsoluteCurrentPos += pStream->Read(value, 4);
}
}   // namespace ns_NiStreamLoadEnum_NiPSysMeshEmitter_InitialVelocityType

// @f4 0x141c5af70  gamebryo/corelibs/nimain/NiStream.inl:42
namespace ns_NiStreamLoadEnum_NiPSysMeshEmitter_MeshEmissionType {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiStreamLoadEnum_NiPSysMeshEmitter_MeshEmissionType(char* kStream, void* value)
{
	NiBinaryStream* pStream = *reinterpret_cast<NiBinaryStream**>(kStream + 0x398);
	pStream->m_uiAbsoluteCurrentPos += pStream->Read(value, 4);
}
}   // namespace ns_NiStreamLoadEnum_NiPSysMeshEmitter_MeshEmissionType

// @f4 0x141c5afa0  gamebryo/corelibs/nimain/NiStream.inl:69
namespace ns_NiStreamSaveEnum_NiPSysMeshEmitter_InitialVelocityType {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveEnum_NiPSysMeshEmitter_InitialVelocityType(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveEnum_NiPSysMeshEmitter_InitialVelocityType

// @f4 0x141c5afd0  gamebryo/corelibs/nimain/NiStream.inl:69
namespace ns_NiStreamSaveEnum_NiPSysMeshEmitter_MeshEmissionType {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveEnum_NiPSysMeshEmitter_MeshEmissionType(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveEnum_NiPSysMeshEmitter_MeshEmissionType

// @f4 0x141c5b000  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_ctor {
// Constructor helper calls.  src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>
// constructor: initializes the allocator base and the element-count base.  src: PDB 1.10.155
struct FloatArrayArray {
    BSTArrayHeapAllocator allocator; // offset 0
    BSTArrayBase base;               // offset 0x10
};

FloatArrayArray* BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_ctor(FloatArrayArray* self) {
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_ctor

// @f4 0x141c5b050  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_ctor {
// NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_BSTriShape {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>> (src: RTTI)
extern const void* const NiTArray_vftable_BSTriShape[];
// NiTNewInterface allocation (count elements)
void* NiTNewInterface_NiPointer_BSTriShape_Allocate(size_t count);

// src: RTTI: constructor of NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>(maxSize, growBy)
NiTArray_NiPointer_BSTriShape* ConstructNiTArray_NiPointer_BSTriShape(NiTArray_NiPointer_BSTriShape* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_vftable_BSTriShape;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiTNewInterface_NiPointer_BSTriShape_Allocate(uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_ctor

// @f4 0x141c5b0a0  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_NiPointer_NiGeometry_NiTNewInterface_NiPointer_NiGeometry_ctor {
// NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_NiGeometry {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>> (src: RTTI)
extern const void* const NiTArray_vftable_NiGeometry[];
// NiTNewInterface allocation (count elements)
void* NiTNewInterface_NiPointer_NiGeometry_Allocate(size_t count);

// src: RTTI: constructor of NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>>(maxSize, growBy)
NiTArray_NiPointer_NiGeometry* ConstructNiTArray_NiPointer_NiGeometry(NiTArray_NiPointer_NiGeometry* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_vftable_NiGeometry;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiTNewInterface_NiPointer_NiGeometry_Allocate(uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_NiPointer_NiGeometry_NiTNewInterface_NiPointer_NiGeometry_ctor

// @f4 0x141c5b0f0  gamebryo/corelibs/nimain/NiTArray.inl:464

// Allocates and zero-fills the element block for the requested capacity.
void* NiTNewInterface_NiPointer_BSTriShape_Allocate(uint32_t count);

#pragma pack(push, 2)
// src: RTTI (vftable of NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>)
template <class T, class Alloc>
class NiTArray {
public:
    NiTArray(uint16_t count, uint16_t growBy);
    virtual void Unk00() {}
    T* m_pBase;
    uint16_t m_uiSize;
    uint32_t m_uiAllocated;
    uint16_t m_uiGrowBy;
};

// src: RTTI (vftable of NiTObjectArray<NiPointer<BSTriShape>>)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
public:
    NiTObjectArray(uint16_t count, uint16_t growBy)
        : NiTArray<T, NiTNewInterface<T> >(count, growBy) {}
};
#pragma pack(pop)

template <class T, class Alloc>
NiTArray<T, Alloc>::NiTArray(uint16_t count, uint16_t growBy)
{
    m_uiSize = count;
    m_uiGrowBy = growBy;
    m_uiAllocated = 0;
    if (count)
        m_pBase = static_cast<T*>(NiTNewInterface_NiPointer_BSTriShape_Allocate(count));
    else
        m_pBase = nullptr;
}

template class NiTObjectArray<NiPointer<BSTriShape> >;

// @f4 0x141c5b150  gamebryo/corelibs/nimain/NiTArray.inl:464
namespace ns_NiTObjectArray_NiPointer_NiGeometry_ctor {
struct NiTArray_NiGeometry { const void* const* vtable; void** m_pBase; uint16_t m_usMaxSize; uint16_t m_usSize; uint16_t m_usESize; uint16_t m_usGrowBy; };
extern const void* const NiTArray_vftable_NiGeometry[]; extern const void* const NiTObjectArray_NiPointer_NiGeometry_vftable[];
void* NiTNewInterface_NiPointer_NiGeometry_Allocate(size_t count);
NiTArray_NiGeometry* ConstructNiTObjectArray_NiPointer_NiGeometry(NiTArray_NiGeometry* a, uint16_t uiMaxSize, uint16_t uiGrowBy) { a->vtable = NiTArray_vftable_NiGeometry; a->m_usMaxSize = uiMaxSize; a->m_usGrowBy = uiGrowBy; a->m_usSize = 0; a->m_usESize = 0; if (uiMaxSize) a->m_pBase = (void**)NiTNewInterface_NiPointer_NiGeometry_Allocate(uiMaxSize); else a->m_pBase = nullptr; a->vtable = NiTObjectArray_NiPointer_NiGeometry_vftable; return a; }
}   // namespace ns_NiTObjectArray_NiPointer_NiGeometry_ctor

// @f4 0x141c5b1b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_dtor {
// One BSTArray as laid out in memory: the heap block, then the element count.
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys an array whose elements are themselves arrays.
void BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_dtor(ArrayStorage* array)
{
    ArrayStorage* items = static_cast<ArrayStorage*>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            ArrayStorage* item = &items[i];
            if (item->allocator.data) {
                item->allocator.Deallocate();
                item->base.size = 0;
            }
            BSTArrayBase_dtor(&item->base);
            BSTArrayHeapAllocator_dtor(&item->allocator);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_dtor

// @f4 0x141c5b2f0
namespace ns_NiPSysMeshEmitter_dtor {
class NiGeometry;
class BSTriShape;


void NiTNewInterface_NiPointer_NiGeometry_Deallocate(NiPointer<NiGeometry>* items);
void NiTNewInterface_NiPointer_BSTriShape_Deallocate(NiPointer<BSTriShape>* items);

template<class T> class NiTNewInterface {
public:
    static void Deallocate(T* items);
};

template<> inline void NiTNewInterface<NiPointer<NiGeometry> >::Deallocate(NiPointer<NiGeometry>* items) {
    NiTNewInterface_NiPointer_NiGeometry_Deallocate(items);
}

template<> inline void NiTNewInterface<NiPointer<BSTriShape> >::Deallocate(NiPointer<BSTriShape>* items) {
    NiTNewInterface_NiPointer_BSTriShape_Deallocate(items);
}

template<class T, class Alloc> class NiTArray {
public:
    __forceinline virtual ~NiTArray() {
        Alloc::Deallocate(base);
    }

    T* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t escapeSize;
    uint16_t growBy;
};

typedef NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > > GeometryArray;
typedef NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > > TriShapeArray;

struct ShapeGroup;
void BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_dtor(ShapeGroup* group);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ShapeGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct NiPSysMeshEmitter;
void NiPSysModifier_dtor(NiPSysMeshEmitter* collector);

struct ShapeArray {
    __forceinline void Destroy() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct NiPSysMeshEmitter {
    void NiPSysMeshEmitter_dtor();

    uint8_t unk00[0x70];
    ShapeArray array;
    ShapeGroup TriangleAreaCDF;
    TriShapeArray shapes;
    GeometryArray geometries;
};

// Destroys the members, then the base.
void NiPSysMeshEmitter::NiPSysMeshEmitter_dtor() {
    geometries.GeometryArray::~GeometryArray();
    shapes.TriShapeArray::~TriShapeArray();
    BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_dtor(&TriangleAreaCDF);
    array.Destroy();
    NiPSysModifier_dtor(this);
}
}   // namespace ns_NiPSysMeshEmitter_dtor

// @f4 0x141c5b380  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.h:38
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiPSysMeshEmitter_operator_new(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 16, true);
}

// @f4 0x141c5b3d0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.h:38
namespace ns_NiPSysMeshEmitter_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void NiPSysMeshEmitter_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_NiPSysMeshEmitter_operator_delete

// @f4 0x141c5b410  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiGeometry_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x141c5b4a0
namespace ns_NiPointer_BSTriShape_vector_deleting_dtor {
// src: PC_PDB_2019 0x141c5b4a0

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct BSTriShape
{
    void** vtbl;
    volatile long m_uiRefCount;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct NiPointerArrayCookie
{
    int count;
    uint32_t alignment;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(BSTriShape* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(BSTriShape*))vt[1])(o);
        }
    }
}

void* DestroyBSTriShapePointers(NiPointer<BSTriShape>* self, unsigned int flags)
{
    if (flags & 2)
    {
        NiPointerArrayCookie* header = reinterpret_cast<NiPointerArrayCookie*>(self) - 1;
        int count = header->count;
        NiPointer<BSTriShape>* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_BSTriShape_vector_deleting_dtor

// @f4 0x141c5b590
namespace ns_NiPointer_NiGeometry_vector_deleting_dtor {
// src: PC_PDB_2019 0x14282c700

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_NiGeometry_vector_deleting_dtor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_NiGeometry_vector_deleting_dtor

// @f4 0x141c5b680
namespace ns_NiTArray_scalar_deleting_dtor_BSTriShape {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_BSTriShape;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_BSTriShape_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_dtor_BSTriShape(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_BSTriShape;
    NiTNewInterface_NiPointer_BSTriShape_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_BSTriShape

// @f4 0x141c5b6f0
namespace ns_NiTArray_scalar_deleting_dtor_NiGeometry {
// The NiTArray vtable address installed by the deleting destructor.  src: RTTI (class key) via the shared symbol map
extern "C" uint8_t NiTArray_vftable_NiGeometry[];

// Releases the array's elements and its backing block.  src: reasoned name
extern "C" void NiTNewInterface_NiPointer_NiGeometry_Deallocate(void* elements);

extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// The array object being destroyed: the vtable and the element block pointer.  src: reasoned name
struct NiGeometryArray {
    void* vtable;       // 0x00
    void* elements;     // 0x08
};

// Tears down the array, releases its elements and returns the block to the engine heap when the low flag bit is
// set.  src: reasoned name
void* NiGeometryArray_Delete(NiGeometryArray* self, uint32_t flags)
{
    *(void**)self = NiTArray_vftable_NiGeometry;
    NiTNewInterface_NiPointer_NiGeometry_Deallocate(self->elements);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(self, false);
    }

    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiGeometry

// @f4 0x141c5b760
namespace ns_NiTObjectArray_NiPointer_BSTriShape_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_BSTriShape;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_BSTriShape_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTObjectArray_NiPointer_BSTriShape_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_BSTriShape;
    NiTNewInterface_NiPointer_BSTriShape_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTObjectArray_NiPointer_BSTriShape_scalar_deleting_dtor

// @f4 0x141c5b7d0
namespace ns_NiTObjectArray_NiPointer_NiGeometry_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_NiGeometry;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_NiGeometry_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTObjectArray_NiPointer_NiGeometry_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_NiGeometry;
    NiTNewInterface_NiPointer_NiGeometry_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTObjectArray_NiPointer_NiGeometry_scalar_deleting_dtor

// @f4 0x141c5b840
namespace ns_NiPSysMeshEmitter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;      // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void NiPSysMeshEmitter_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

// Scalar deleting destructor: destroys the object and frees it through the game heap when asked.
void* NiPSysMeshEmitter_scalar_deleting_dtor(void* object, uint32_t flags)
{
    NiPSysMeshEmitter_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_NiPSysMeshEmitter_scalar_deleting_dtor

// @f4 0x141c5b8b0  gamebryo/corelibs/nimain/NiTArray.inl:203
namespace ns_NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_Add {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void NiTArray_SetSize_BSTriShape(Object* object, uint32_t count, uint16_t capacity);
void NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt(Object* object, uint32_t count, void* source);

uint32_t NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_Add(Object* object, void* element)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        NiTArray_SetSize_BSTriShape(object, count + object->unknown016, capacity);
    NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt(object, count, element);
    return count;
}
}   // namespace ns_NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_Add

// @f4 0x141c5b900  gamebryo/corelibs/nimain/NiTArray.inl:209
namespace ns_NiTArray_AddFirstEmpty_BSTriShape {

// src: RTTI (class key)
class BSTriShape : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator==(const NiPointer& other) const { return object == other.object; }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);
    unsigned int AddFirstEmpty(const T& element);
    T RemoveAt(unsigned int index);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Puts the element in the first empty slot, or at the end (growing the block); returns its index.
// src: PC_PDB_2019 0x141c5b900
template <>
unsigned int NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >::AddFirstEmpty(const NiPointer<BSTriShape>& element)
{
    if (element == NiPointer<BSTriShape>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<BSTriShape>(0)) {
            base[i] = element;
            emptyCount++;
            return i;
        }
    }
    unsigned int index = size;
    if (index >= maxSize) {
        SetSize(index + growBy);
    }
    SetAt(index, element);
    return index;
}
}   // namespace ns_NiTArray_AddFirstEmpty_BSTriShape

// @f4 0x141c5b9e0  gamebryo/corelibs/nimain/NiTArray.inl:209
namespace ns_NiTArray_AddFirstEmpty_NiGeometry {

// src: RTTI (class key)
class NiGeometry : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator==(const NiPointer& other) const { return object == other.object; }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);
    unsigned int AddFirstEmpty(const T& element);
    T RemoveAt(unsigned int index);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Puts the element in the first empty slot, or at the end (growing the block); returns its index.
// src: PC_PDB_2019 0x141c5b9e0
template <>
unsigned int NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >::AddFirstEmpty(const NiPointer<NiGeometry>& element)
{
    if (element == NiPointer<NiGeometry>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<NiGeometry>(0)) {
            base[i] = element;
            emptyCount++;
            return i;
        }
    }
    unsigned int index = size;
    if (index >= maxSize) {
        SetSize(index + growBy);
    }
    SetAt(index, element);
    return index;
}
}   // namespace ns_NiTArray_AddFirstEmpty_NiGeometry

// @f4 0x141c5bca0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_float {
// A BSTArray laid out as its heap block followed by the array base.
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys every inner array, frees the outer storage when asked to and empties it.
void BSTArray_Clear_float(Array* array, bool abFreeMemory)
{
    Array* inner = static_cast<Array*>(array->allocator.data);
    if (inner) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            if (inner->allocator.data) {
                inner->allocator.Deallocate();
                inner->base.size = 0;
            }
            BSTArrayBase_dtor(&inner->base);
            BSTArrayHeapAllocator_dtor(&inner->allocator);
            ++inner;
        }
        if (abFreeMemory)
            array->allocator.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_float

// @f4 0x141c5bd30  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_float {
struct ArraySlot24 { char bytes[0x18]; };
void BSTArrayHeapAllocator_ctor(void* p); void BSTArrayBase_ctor(void* p);
struct ArraySlotArray { ArraySlot24* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray::ConstructRange(uint32_t aiStartIndex, uint32_t aiCount) { ArraySlot24* p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) { ArraySlot24* e = &p[i]; if (e) { BSTArrayHeapAllocator_ctor(e); BSTArrayBase_ctor(e->bytes + 0x10); } } }
}   // namespace ns_BSTArray_ConstructDefaultItems_float

// @f4 0x141c5bd80  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:73
float DirectX_PackedVector_XMConvertHalfToFloat(uint32_t);

float ConvertHALFToNiPoint3(uint64_t aPoint, uint64_t apHalfs)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(apHalfs);
    const float callResult1 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value1));
    *reinterpret_cast<float*>(aPoint) = callResult1;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(apHalfs + 0x2);
    const float callResult2 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value4));
    *reinterpret_cast<float*>(aPoint + 0x4) = callResult2;
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(apHalfs + 0x4);
    const float callResult3 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value7));
    *reinterpret_cast<float*>(aPoint + 0x8) = callResult3;
    return callResult3;
}

// @f4 0x141c5bdd0  gamebryo/corelibs/nimain/NiTCollection.h:42
namespace ns_NiTNewInterface_NiPointer_BSTriShape_Deallocate {
struct NiRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_NiPointer_BSTriShape_Deallocate(NiRefObject** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        NiRefObject** cursor = items + count;
        while (--count >= 0) {
            NiRefObject* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, header, false);
    }
}
}   // namespace ns_NiTNewInterface_NiPointer_BSTriShape_Deallocate

// @f4 0x141c5be70  gamebryo/corelibs/nimain/NiTCollection.h:42
namespace ns_NiTNewInterface_NiPointer_NiGeometry_Deallocate {
struct NiRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_NiPointer_NiGeometry_Deallocate(NiRefObject** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        NiRefObject** cursor = items + count;
        while (--count >= 0) {
            NiRefObject* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, header, false);
    }
}
}   // namespace ns_NiTNewInterface_NiPointer_NiGeometry_Deallocate

// @f4 0x141c5bf10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_float {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct InnerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct InnerArrayArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_DestructItems_float(uint32_t index, uint32_t count);
};

// Destroys count inner arrays starting at index.
void InnerArrayArray::BSTArray_DestructItems_float(uint32_t aiStartIndex, uint32_t aiCount)
{
    InnerArray* item = static_cast<InnerArray*>(data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        item->Destroy();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_float

// @f4 0x141c5bfb0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.h:32
namespace ns_NiPSysMeshEmitter_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysMeshEmitter_ms_RTTI;

class NiPSysMeshEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysMeshEmitter::GetRTTI() const
{
    return &NiPSysMeshEmitter_ms_RTTI;
}
}   // namespace ns_NiPSysMeshEmitter_GetRTTI

// @f4 0x141c5bfc0  gamebryo/corelibs/nimain/NiTArray.inl:53
// The owner class of this getter is not in the shared headers yet; declare the
// fields the function touches, by name, at their offsets.
class Struct
{
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t NiTArray_GetSize_BSTriShape();
};

// src: unknown (no class binding in the pack); placeholder name
uint16_t Struct::NiTArray_GetSize_BSTriShape()
{
    return unk12;
}

// @f4 0x141c5bfd0  gamebryo/corelibs/nimain/win32/NiMath.inl:200
void BSRandom_Float(float, float);

void NiSymmetricRandom()
{
    BSRandom_Float(-1.0f, 1.0f);
}

// @f4 0x141c5bff0  gamebryo/corelibs/nimain/win32/NiMath.inl:195
namespace ns_NiUnitRandom {
void BSRandom_Float0To1();

void NiUnitRandom(void)
{
    BSRandom_Float0To1();
    return;
}
}   // namespace ns_NiUnitRandom

// @f4 0x141c5c000  gamebryo/corelibs/nimain/BSPositionData.h:68
struct Self {
    long long unk00, unk08, unk10;
    long long value;
};

// src: reasoned - trivial 8-byte field getter at offset 0x18
long long BSPositionData_QData(Self* self)
{
    return self->value;
}

// @f4 0x141c5c010  gamebryo/corelibs/nimain/BSPositionData.h:72
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * BSPositionData_QSkinningData();
};

// BSPositionData_QSkinningData: returns the pointer stored at offset 0x20 of the object.
void * Object20::BSPositionData_QSkinningData()
{
    return this->unk20;
}

// @f4 0x141c5c020  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_NiGeometry_Release {
// NiPointer_NiGeometry_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiGeometry {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiGeometry_Release(NiGeometry* a_object);
};

void Object::NiPointer_NiGeometry_Release(NiGeometry* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_NiGeometry_Release

// @f4 0x141c5c040  gamebryo/corelibs/niparticle/NiPSysModifier.inl:47
namespace ns_NiPSysModifier_SetActive {
struct NiPSysModifier
{
    uint8_t unk00[0x28];
    uint8_t m_bActive; // 0x28
};

// Sets the 8-bit field at offset 0x28.
void NiPSysModifier_SetActive(NiPSysModifier* object, bool bActive)
{
    object->m_bActive = bActive;
}
}   // namespace ns_NiPSysModifier_SetActive

// @f4 0x141c5c050  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class BSTriShape : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int NiTArray_local_static_guard_BSTriShape;
    extern NiPointer<BSTriShape> NiTArray_tcmp_BSTriShape;
    void atexit_NiTArray_tcmp_BSTriShape();
    int atexit_atonexit(void (*)());
}

template <class Element> class NiTNewInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >
{
public:
    virtual ~NiTArray();
    NiPointer<BSTriShape>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<BSTriShape>& element);
};

// src: PC_PDB_2019 0x141c5c050
void NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >::SetAt(unsigned int uiIndex, const NiPointer<BSTriShape>& element)
{
    if (!(NiTArray_local_static_guard_BSTriShape & 1)) {
        NiTArray_local_static_guard_BSTriShape |= 1;
        NiTArray_tcmp_BSTriShape.m_pObject = 0;
        atexit_atonexit(atexit_NiTArray_tcmp_BSTriShape);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != NiTArray_tcmp_BSTriShape)
            ++m_usESize;
    } else if (element != NiTArray_tcmp_BSTriShape) {
        if (m_pBase[uiIndex] == NiTArray_tcmp_BSTriShape)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != NiTArray_tcmp_BSTriShape) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace ns_NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt

// @f4 0x141c5c120  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_NiPointer_NiGeometry_NiTNewInterface_NiPointer_NiGeometry_SetAt {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class NiGeometry : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int NiTArray_local_static_guard_NiGeometry;
    extern NiPointer<NiGeometry> NiTArray_tcmp_NiGeometry;
    void atexit_NiTArray_tcmp_NiGeometry();
    int atexit_atonexit(void (*)());
}

template <class Element> class NiTNewInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >
{
public:
    virtual ~NiTArray();
    NiPointer<NiGeometry>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<NiGeometry>& element);
};

// src: PC_PDB_2019 0x141c5c120
void NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >::SetAt(unsigned int uiIndex, const NiPointer<NiGeometry>& element)
{
    if (!(NiTArray_local_static_guard_NiGeometry & 1)) {
        NiTArray_local_static_guard_NiGeometry |= 1;
        NiTArray_tcmp_NiGeometry.m_pObject = 0;
        atexit_atonexit(atexit_NiTArray_tcmp_NiGeometry);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != NiTArray_tcmp_NiGeometry)
            ++m_usESize;
    } else if (element != NiTArray_tcmp_NiGeometry) {
        if (m_pBase[uiIndex] == NiTArray_tcmp_NiGeometry)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != NiTArray_tcmp_NiGeometry) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace ns_NiTArray_NiPointer_NiGeometry_NiTNewInterface_NiPointer_NiGeometry_SetAt

// @f4 0x141c5c1f0  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_SetAtGrow_BSTriShape {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize_BSTriShape(Object* object, uint32_t index);
void NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow_BSTriShape(Object* object, uint32_t uiIndex, void* element)
{
    if (uiIndex >= object->count)
    {
        NiTArray_SetSize_BSTriShape(object, object->offset + uiIndex);
    }
    NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt(object, uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_SetAtGrow_BSTriShape

// @f4 0x141c5c240  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_SetAtGrow_NiGeometry {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize_NiGeometry(Object* object, uint32_t index);
void NiTArray_NiPointer_NiGeometry_NiTNewInterface_NiPointer_NiGeometry_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow_NiGeometry(Object* object, uint32_t uiIndex, void* element)
{
    if (uiIndex >= object->count)
    {
        NiTArray_SetSize_NiGeometry(object, object->offset + uiIndex);
    }
    NiTArray_NiPointer_NiGeometry_NiTNewInterface_NiPointer_NiGeometry_SetAt(object, uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_SetAtGrow_NiGeometry

// @f4 0x141c5c290  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_float {
// src: PC_PDB_2019 0x141c5c290 (Gamebryo/CoreLibs/NiParticle/NiPSysMeshEmitter.cpp)
// BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::SetSize: size 0 destroys every element;
// growing past the capacity allocates or reallocates (returning false when that fails), then constructs the new
// elements; shrinking destroys the extra ones.

// BSTArrayBase::~BSTArrayBase / BSTArrayHeapAllocator::~BSTArrayHeapAllocator (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// BSTArrayHeapAllocator::Allocate / Reallocate (bound members; the shared header does not declare them yet).
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
    uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// BSTArray<float, BSTArrayHeapAllocator> (the element; only its destructor is used here)
class NiPSysFloatArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~NiPSysFloatArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>
class NiPSysFloatArrayArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_SetSize_float(uint32_t aiNewSize);

    // ConstructDefaultItems / DestructItems
    void BSTArray_ConstructDefaultItems_float(uint32_t auiStart, uint32_t auiCount);
    void BSTArray_DestructItems_float(uint32_t auiStart, uint32_t auiCount);
};

bool NiPSysFloatArrayArray::BSTArray_SetSize_float(uint32_t aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        NiPSysFloatArray* pData = (NiPSysFloatArray*)data;
        if (pData)
        {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~NiPSysFloatArray();
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        uint32_t uiCapacity = capacity;
        if (aiNewSize > uiCapacity)
        {
            if (uiCapacity == 0)
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(NiPSysFloatArray));
            else
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(NiPSysFloatArray));
            if (bResult)
                BSTArray_ConstructDefaultItems_float(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            BSTArray_DestructItems_float(aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems_float(size, aiNewSize - size);
        }
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace ns_BSTArray_SetSize_float

// @f4 0x142af2400  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:33
namespace ns_init_NiPSysMeshEmitter_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysMeshEmitter_ms_RTTI;
extern TypeInfo NiPSysEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysMeshEmitter type by name.  src: STRING "NiPSysMeshEmitter"
void init_NiPSysMeshEmitter_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysMeshEmitter_ms_RTTI, "NiPSysMeshEmitter", &NiPSysEmitter_ms_RTTI);
}
}   // namespace ns_init_NiPSysMeshEmitter_ms_RTTI

// @f4 0x142bfe240
namespace ns_atexit_NiTArray_tcmp_BSTriShape {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* NiTArray_tcmp_BSTriShape;

void atexit_NiTArray_tcmp_BSTriShape()
{
    NiRefObject* object = NiTArray_tcmp_BSTriShape;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiTArray_tcmp_BSTriShape

// @f4 0x142bfe260
namespace ns_atexit_NiTArray_tcmp_NiGeometry {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* NiTArray_tcmp_NiGeometry;

void atexit_NiTArray_tcmp_NiGeometry()
{
    NiRefObject* object = NiTArray_tcmp_NiGeometry;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiTArray_tcmp_NiGeometry
