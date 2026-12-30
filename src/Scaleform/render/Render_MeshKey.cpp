// Functions of Scaleform/render/Render_MeshKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <immintrin.h>
#include <stdint.h>
#include <windows.h>
#include <atomic>
#include <string.h>
#include "shared/Matrix3x4.h"

// @f4 0x14236d700  Scaleform/kernel/sf_simd_sse.h:109
extern __declspec(align(16)) __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_v_2;

__m128 Scaleform_SIMD_SSE_InstructionSet_Constant_2()
{
	return Scaleform_SIMD_SSE_InstructionSet_Constant_v_2;
}

// @f4 0x14236d710  Scaleform/kernel/sf_simd_sse.h:109
extern const __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0_0_0_v;

// Returns the shared constant vector.
__m128 Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0_0_0() {
    return Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0_0_0_v;
}

// @f4 0x14236d720  Scaleform/kernel/sf_allocator.h:67
// Constructs a record in the given memory (null stays null): clears its two pointers and count and sets its
// reference count to one.

struct CountedRecord
{
	CountedRecord() :
		first(0),
		second(0),
		count(0),
		refCount(1)
	{
	}

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	void* first;        // 10
	void* second;       // 18
	uint32_t count;     // 20
	uint32_t refCount;  // 24
};

CountedRecord* Scaleform_Construct_Scaleform_Render_MeshKey(void* a_memory)
{
	return new (a_memory) CountedRecord();
}

// @f4 0x14236d740  Scaleform/kernel/sf_simd_sse.h:280
namespace ns_Scaleform_SIMD_SSE_InstructionSet_PrefetchObj_Scaleform_Render_MeshBase {
struct MeshBase {
    char unknown000[0x20];
    char unknown020[0x20];
    char unknown040[0x20];
    char unknown060[0x20];
    char unknown080[0x20];
};

void Scaleform_SIMD_SSE_InstructionSet_PrefetchObj_Scaleform_Render_MeshBase(MeshBase* obj)
{
    _mm_prefetch(obj->unknown080, _MM_HINT_T1);
    _mm_prefetch(obj->unknown060, _MM_HINT_T1);
    _mm_prefetch(obj->unknown040, _MM_HINT_T1);
    _mm_prefetch(obj->unknown020, _MM_HINT_T1);
    _mm_prefetch(obj->unknown000, _MM_HINT_T1);
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_PrefetchObj_Scaleform_Render_MeshBase

// @f4 0x14236d760  Scaleform/kernel/sf_simd_sse.h:280
// Prefetch the second cache line of an object, then its first, ahead of use.
void PrefetchObject(const char* data) // src: reasoned
{
    _mm_prefetch(data + 0x20, _MM_HINT_T1);
    _mm_prefetch(data, _MM_HINT_T1);
}

// @f4 0x14236d770  Scaleform/kernel/sf_simd_sse.h:141
// Scaleform_SIMD_SSE_InstructionSet_Shuffle_1_0_2_3: 8 bytes.

__m128 Scaleform_SIMD_SSE_InstructionSet_Shuffle_1_0_2_3(__m128* a, __m128* b)
{
    return _mm_shuffle_ps(*a, *b, 0xE1);
}

// @f4 0x14236d780  Scaleform/kernel/sf_simd_sse.h:141
// Builds (a.z, a.z, b.x, b.x) from two aligned four-float vectors.
__m128 Scaleform_SIMD_SSE_InstructionSet_Shuffle_2_2_0_0(const float* a, const float* b)
{
    return _mm_shuffle_ps(_mm_load_ps(a), _mm_load_ps(b), 0x0A);
}

// @f4 0x14236d790  Scaleform/kernel/sf_simd_sse.h:141
// Builds (a.w, a.w, b.x, b.w) from two aligned four-float vectors.
__m128 Scaleform_SIMD_SSE_InstructionSet_Shuffle_3_3_0_3(const float* a, const float* b)
{
    return _mm_shuffle_ps(_mm_load_ps(a), _mm_load_ps(b), _MM_SHUFFLE(3, 0, 3, 3));
}

// @f4 0x14236d7a0  Scaleform/kernel/sf_simd_sse.h:141
// Builds a four-float vector from two inputs: x and z of the first,
// x and y of the second.
__m128 Scaleform_SIMD_SSE_InstructionSet_Shuffle_0_2_0_1(const float* a, const float* b)
{
    return _mm_shuffle_ps(_mm_load_ps(a), _mm_load_ps(b), 0x48);
}

// @f4 0x14236d7b0  Scaleform/kernel/sf_list.h:133
namespace ns_Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_ctor {
struct Object
{
    Object* Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_ctor();

    Object* next; // 0x00
    Object* prev; // 0x08
};

// Constructor: an empty circular list (the head points at itself).
Object* Object::Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_ctor()
{
    next = this;
    prev = this;
    return this;
}
}   // namespace ns_Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_ctor

// @f4 0x14236d7c0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_MeshKeyManager_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_MeshKeyManager_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_MeshKeyManager_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MeshKeyManager_ctor

// @f4 0x14236d820  Scaleform/render/Render_MeshKey.h:307
namespace ns_Scaleform_Render_MeshKeySet_ctor {
struct MeshKeySet;
struct Object2;

struct MeshKeySet
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char Scaleform_Render_MeshKeySet_vftable[];
void Scaleform_RefCountImpl_AddRef(void*, void*, void*);

void* Scaleform_Render_MeshKeySet_ctor(MeshKeySet* apArg1, void* manager, void* provider)
{
    apArg1->m0 = Scaleform_Render_MeshKeySet_vftable;
    if (manager != 0)
    {
        Scaleform_RefCountImpl_AddRef(manager, manager, provider);
    }
    (&apArg1->m18)[0] = manager;
    apArg1->m20 = provider;
    Object2* sub = (Object2*)&apArg1->m28;
    sub->m0 = &apArg1->m28;
    sub->m8 = sub;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MeshKeySet_ctor

// @f4 0x14236d880  Scaleform/render/Render_MeshKey.h:311
uint64_t Scaleform_Render_MeshKeySet_DestroyAllKeys();
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

extern unsigned char Scaleform_Render_MeshKeySet_vftable[];
extern unsigned char Scaleform_Render_MeshProvider_vftable[];

uint64_t Scaleform_Render_MeshKeySet_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_Render_MeshKeySet_vftable);
    Scaleform_Render_MeshKeySet_DestroyAllKeys();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (value3 == 0) {
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_Render_MeshProvider_vftable);
        return reinterpret_cast<uintptr_t>(Scaleform_Render_MeshProvider_vftable);
    }
    Scaleform_RefCountImpl_Release(value3);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_Render_MeshProvider_vftable);
    return reinterpret_cast<uintptr_t>(Scaleform_Render_MeshProvider_vftable);
}

// @f4 0x14236d900
namespace ns_Scaleform_Render_MeshKeySet_scalar_deleting_dtor {
struct MeshKeySet;
class MemoryHeap;

struct MeshKeySet
{
	char* p0;
	char pad08[0x10];
	unsigned __int64 u18;
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(MeshKeySet*);
};

extern char Scaleform_Render_MeshKeySet_vftable[];
extern char Scaleform_Render_MeshProvider_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_MeshKeySet_DestroyAllKeys();
void Scaleform_RefCountImpl_Release(unsigned __int64);

MeshKeySet* Scaleform_Render_MeshKeySet_scalar_deleting_dtor(MeshKeySet* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_Render_MeshKeySet_vftable;
	Scaleform_Render_MeshKeySet_DestroyAllKeys();
	unsigned __int64 u182 = apThis->u18;
	if (u182)
	{
	Scaleform_RefCountImpl_Release(u182);
	}
	apThis->p0 = Scaleform_Render_MeshProvider_vftable;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_Render_MeshKeySet_scalar_deleting_dtor

// @f4 0x14236d970  Scaleform/render/Render_MeshKey.cpp:170
namespace ns_Scaleform_Render_MeshKey_CalcMatrixKey {
// src: PC_PDB_2019 0x14236d970
// Recovered from RetiredSDK/scaleform_sdk Src/Render/Render_MeshKey.cpp (SF_ENABLE_SIMD path).

extern "C" {
extern const __m128i Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_0_v;   // Constant<0,0,0,0>()   -> { 0, 0, 0, 0 }
extern const __m128  Scaleform_SIMD_SSE_InstructionSet_Constant_v_2;   // Constant<0x7fffffff x4> (Abs mask)
extern const __m128  Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0_0_0_v;   // Constant<0xffffffff,0,0,0>
extern const __m128  c0100;   // c0100 = { 0, 1.0f, 0, 0 }
}

namespace Scaleform {
namespace Render {

template <typename T> class Matrix2x4Data {
public:
    T M[2][4];
};

template <typename T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    using Matrix2x4Data<T>::M;
};

typedef Matrix2x4<float> Matrix2F;

// Scaleform::SIMD::SSE::InstructionSet helpers (Src/Kernel/SF_SIMD_SSE.h).
namespace IS {
typedef __m128 Vector4f;

inline Vector4f Shuffle0(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x00); }
inline Vector4f Shuffle55(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x55); }
inline Vector4f ShuffleA(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x0a); }
inline Vector4f Shuffle04(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x04); }
inline Vector4f ShuffleCF(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0xcf); }
inline Vector4f Shuffle48(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x48); }
inline Vector4f ShuffleE1(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0xe1); }
inline Vector4f Shuffle0E(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x0e); }

inline Vector4f UnpackLo(Vector4f a, Vector4f b) { return _mm_unpacklo_ps(a, b); }
inline Vector4f Multiply(Vector4f a, Vector4f b) { return _mm_mul_ps(a, b); }
inline Vector4f Subtract(Vector4f a, Vector4f b) { return _mm_sub_ps(a, b); }
inline Vector4f Add(Vector4f a, Vector4f b) { return _mm_add_ps(a, b); }
inline Vector4f MultiplyAdd(Vector4f a, Vector4f b, Vector4f c) { return Add(Multiply(a, b), c); }
inline Vector4f And(Vector4f a, Vector4f b) { return _mm_and_ps(a, b); }
inline Vector4f ReciprocalSqrt(Vector4f a) { return _mm_rsqrt_ps(a); }
inline Vector4f Reciprocal(Vector4f a) { return _mm_rcp_ps(a); }
inline bool CompareEQ_Any(Vector4f a, Vector4f b)
{
    Vector4f result = _mm_cmpneq_ps(a, b);
    return (_mm_movemask_ps(result) & 0xF) != 0xF;
}
inline Vector4f CompareGE(Vector4f a, Vector4f b) { return _mm_cmpge_ps(a, b); }
inline Vector4f Zero() { return _mm_castsi128_ps(Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_0_v); }
inline Vector4f Select(Vector4f r0, Vector4f r1, Vector4f mask)
{
    return _mm_xor_ps(r0, _mm_and_ps(mask, _mm_xor_ps(r1, r0)));
}
} // namespace IS

class MeshKey {
public:
    static bool CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2);
    static bool CalcMatrixKey_NonOpt(const Matrix2F& m, float* key, Matrix2F* m2);
};

bool MeshKey::CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2)
{
    if (m2)
        return CalcMatrixKey_NonOpt(m, key, m2);

    IS::Vector4f vx = _mm_load_ps(m.M[0]);
    IS::Vector4f t0 = IS::Multiply(vx, vx);
    IS::Vector4f vy = _mm_load_ps(m.M[1]);
    IS::Vector4f x2x2y2y2 = IS::Shuffle0(vx, vy);
    IS::Vector4f x3x3y3y3 = IS::Shuffle55(vx, vy);
    IS::Vector4f y2y2x2x2 = IS::Shuffle0(vy, vx);

    IS::Vector4f dxdxdydy = IS::Subtract(x3x3y3y3, x2x2y2y2);
    IS::Vector4f pxpxpypy = IS::Multiply(x3x3y3y3, x2x2y2y2);
    IS::Vector4f d = IS::MultiplyAdd(vy, vy, t0);
    IS::Vector4f pypypxpx = IS::ShuffleA(pxpxpypy, pxpxpypy);

    IS::Vector4f dxy2_dxy2_dyx2_dyx2 = IS::Multiply(dxdxdydy, y2y2x2x2);
    IS::Vector4f rsqrt = IS::ReciprocalSqrt(d);
    IS::Vector4f dyx2_dyx2_dxy2_dxy2 = IS::ShuffleA(dxy2_dxy2_dyx2_dyx2, dxy2_dxy2_dyx2_dyx2);
    IS::Vector4f t1 = IS::And(IS::Subtract(dyx2_dyx2_dxy2_dxy2, dxy2_dxy2_dyx2_dyx2), Scaleform_SIMD_SSE_InstructionSet_Constant_v_2);
    IS::Vector4f t2 = IS::Add(pxpxpypy, pypypxpx);

    IS::Vector4f h_w_h_w = IS::Multiply(IS::UnpackLo(t1, t2), IS::Shuffle0(rsqrt, rsqrt));
    bool degenerate = IS::CompareEQ_Any(IS::Shuffle04(d, h_w_h_w), IS::Zero());
    IS::Vector4f w_w_h_w = IS::ShuffleCF(h_w_h_w, h_w_h_w);

    IS::Vector4f dhw_w_h_w = IS::Subtract(h_w_h_w, IS::And(w_w_h_w, Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0_0_0_v));
    IS::Vector4f dhw_h_d3_d2 = IS::Shuffle48(dhw_w_h_w, rsqrt);
    IS::Vector4f rsp_dhw_h_d3_d2 = IS::Reciprocal(dhw_h_d3_d2);

    IS::Vector4f key_2a_2b_1_0 = IS::MultiplyAdd(h_w_h_w, rsp_dhw_h_d3_d2, c0100);
    IS::Vector4f key_2b_2a_1_0 = IS::ShuffleE1(key_2a_2b_1_0, key_2a_2b_1_0);
    IS::Vector4f key_0 = IS::Select(key_2a_2b_1_0, key_2b_2a_1_0, IS::CompareGE(w_w_h_w, IS::Zero()));
    IS::Vector4f keydata = IS::Shuffle0E(rsp_dhw_h_d3_d2, key_0);

    _mm_store_ps(key, keydata);
    return !degenerate;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MeshKey_CalcMatrixKey

// @f4 0x14236dd90  Scaleform/kernel/SF_RefCount.h:521
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_Ptr_Scaleform_Render_MeshBase_Clear(void** param) {
    void* sub_ptr = *param;
    if (sub_ptr != nullptr) {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    *param = nullptr;
}

// @f4 0x14236ddc0  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_Scaleform_Render_MeshProvider_Clear {
// Scaleform_Ptr_Scaleform_Render_MeshProvider_Clear: tells the object it holds to release itself (virtual function 2) and clears the pointer.
// src: reasoned (name unknown)
class MeshProvider {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object {
    MeshProvider* object;  // 00

    void Scaleform_Ptr_Scaleform_Render_MeshProvider_Clear();
};

void Object::Scaleform_Ptr_Scaleform_Render_MeshProvider_Clear()
{
    if (object) {
        object->Unk02();
    }
    object = 0;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MeshProvider_Clear

// @f4 0x14236ddf0  Scaleform/render/Render_Primitive.h:283
class DispatchInterface_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

void Scaleform_Render_MeshBase_ClearProvider(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x58) = 0;
        return;
    }
    reinterpret_cast<DispatchInterface_15*>(value1)->Invoke();
    *reinterpret_cast<uint64_t*>(self + 0x58) = 0;
    return;
}

// @f4 0x14236de40  Scaleform/render/Render_MeshKey.cpp:344
namespace ns_Scaleform_Render_MeshKeySet_CreateKey {
// memcpy_0  // src: PDB 1.10.155
extern "C" void* memcpy_2(void* dest, const void* src, __int64 count);

namespace Scaleform {
namespace Render {

struct MeshBase;
struct MeshKey;

// Scaleform::Ptr<T>  // src: PDB 1.10.155
template <class T>
struct Ptr {
    T* pObject;
};

// Scaleform::ListNode<T> / List<T>  // src: PDB 1.10.155
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T>
struct List {
    ListNode<T> Root;
};

// Scaleform::Render::MemoryHeap's vtable; Alloc_2 lives at offset 0x50.  // src: PDB 1.10.155
struct RenderHeapVtable {
    void* reserved[10];
    void* (*Alloc_2)(void* self, unsigned __int64 size, int flags);
};

struct RenderHeap {
    RenderHeapVtable* vtable;
};

// Scaleform::Render::MeshKeyManager  // src: PDB 1.10.155
struct MeshKeyManager {
    unsigned char reserved[0x58];
    RenderHeap* pRenderHeap;
};

struct MeshKeySet;

// Scaleform::Render::MeshKey  // src: PDB 1.10.155
struct MeshKey {
    MeshKey* pPrev;        // 0x00
    MeshKey* pNext;        // 0x08
    MeshKeySet* pKeySet;   // 0x10
    Ptr<MeshBase> pMesh;   // 0x18
    unsigned short Size;   // 0x20
    unsigned short Flags;  // 0x22
    unsigned int UseCount; // 0x24
    float Data;            // 0x28

    MeshKey() : pMesh(), Size(0), Flags(0), UseCount(1) {}
};

// Scaleform::Render::MeshKeySet  // src: PDB 1.10.155
struct MeshKeySet {
    unsigned char reserved[0x18];  // 0x00
    Ptr<MeshKeyManager> pManager;  // 0x18
    void* pDelegate;               // 0x20
    List<MeshKey> Meshes;          // 0x28

    MeshKey* CreateKey(const float* keyData, unsigned int flags);
};

// Scaleform::Render::MeshKeySet::CreateKey  // src: PC_PDB_2019 0x14236de40
MeshKey* MeshKeySet::CreateKey(const float* keyData, unsigned int flags)
{
    int keyWords = 3;
    if ((flags & 0x10) != 0)
        keyWords = 13;
    unsigned int dataWords = keyWords + 1;

    RenderHeap* heap = pManager.pObject->pRenderHeap;
    void* mem = heap->vtable->Alloc_2(heap, 4LL * (dataWords - 1) + 48, 0);
    if (mem == nullptr)
        return nullptr;
    MeshKey* key = new (mem) MeshKey();
    key->pKeySet = this;
    key->Size = (unsigned short)dataWords;
    key->Flags = (unsigned short)flags;
    memcpy_2(&key->Data, keyData, 4LL * dataWords);
    key->pPrev = Meshes.Root.pPrev;
    key->pNext = (MeshKey*)&Meshes;
    Meshes.Root.pPrev->pNext = key;
    Meshes.Root.pPrev = key;
    return key;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MeshKeySet_CreateKey

// @f4 0x14236df10  Scaleform/render/Render_MeshKey.cpp:523
struct Result0;

struct Result0
{
	char pad00[0x24];
	unsigned int u24;
};

Result0* Scaleform_Render_MeshKeySet_findMatchingKey(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned __int64);
void Scaleform_Render_MeshKeySet_CreateKey(unsigned __int64, unsigned __int64, unsigned int);

void Scaleform_Render_MeshKeyManager_CreateMatchingKey(void*, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	Result0* findMatchingKey = Scaleform_Render_MeshKeySet_findMatchingKey(auiArg1, (unsigned int)auiArg2, (unsigned int)auiArg3, auiArg4, auiArg5);
	Result0* v0 = findMatchingKey;
	if (v0)
	{
	++v0->u24;
	return;
	}
	Scaleform_Render_MeshKeySet_CreateKey(auiArg1, auiArg4, (unsigned int)auiArg3);
}

// @f4 0x14236e190  Scaleform/render/Render_MeshKey.cpp:386
namespace ns_Scaleform_Render_MeshKeySet_DestroyAllKeys {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshKey.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14236e190
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
          ValueType* GetFirst()       { return Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Scaleform_RefCountImpl_Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Scaleform_RefCountImpl_Release();
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline void    Clear()
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
        pObject = 0;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
    UPInt       StagingBufferSize;
    UPInt       StagingBufferOffset;
    UPInt       StagingBufferIndexOffset;
    unsigned    PinCount;
    unsigned    VertexCount;
    unsigned    IndexCount;
    virtual ~MeshStagingNode() ;
};
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
    virtual void    AddRef() ;
    virtual void    Scaleform_RefCountImpl_Release() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
    Renderer2DImpl* pRenderer2D;
    Ptr<MeshProvider>   pProvider;
public:
    void            ClearProvider()         { pProvider.Clear(); }
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKey : public ListNode<MeshKey>
{
public:
    MeshKeySet* pKeySet;
    Ptr<MeshBase> pMesh;
};
class MeshKeySetHandle
{
    friend class MeshKeyManager;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
class MeshKeySet : public ListNode<MeshKeySet>, public MeshProvider,
                   public NewOverrideBase<StatRender_Mem>
{
public:
    void     DestroyAllKeys();
private:
    Ptr<MeshKeyManager>       pManager;
    MeshProvider_KeySupport*  pDelegate;
    List<MeshKey>             Meshes;
};
}}
namespace Scaleform { namespace Render {
void MeshKeySet::DestroyAllKeys()
{
    MeshKey *key = Meshes.GetFirst();
    MeshKey *temp;
    while(!Meshes.IsNull(key))
    {
        if (key->pMesh)
            key->pMesh->ClearProvider();
        key = key->pNext;
    }
    key = Meshes.GetFirst();
    while(!Meshes.IsNull(key))
    {
        temp = key->pNext;
        if (key->pMesh)
            key->pMesh.Clear();
        Scaleform::Memory::Free((key));
        key = temp;
    }
    Meshes.Clear();
}
}}
}   // namespace ns_Scaleform_Render_MeshKeySet_DestroyAllKeys

// @f4 0x14236e240  Scaleform/render/Render_MeshKey.cpp:364
namespace ns_Scaleform_Render_MeshKeySet_DestroyKey {
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountVImpl
{
public:
    virtual void v0();
    void Scaleform_RefCountImpl_Release();       // Release
};

namespace Render {

class MeshKeySet;

class MeshKeyManager
{
    friend class MeshKeySet;
    void destroyKeySet(MeshKeySet* apKeySet);
};

class GpuBuffer
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Release();
};

class MeshBase : public RefCountVImpl
{
public:
    char pad08[0x58 - 8];
    GpuBuffer* pBuffer;           // 0x58
};

class MeshKey
{
public:
    MeshKey* pPrev;                         // 0x00
    MeshKey* pNext;                         // 0x08
    MeshKeySet* pKeySet;                    // 0x10
    MeshBase* pMesh;                        // 0x18
};

class MeshKeySet
{
public:
    void DestroyKey(MeshKey* key);

    char pad00[0x18];
    MeshKeyManager* pManager;               // 0x18
    char pad20[8];
    struct MeshList
    {
        MeshKey* pRootPrev;                 // 0x28
        MeshKey* pFirst;                    // 0x30
        bool IsEmpty() const { return pFirst == (const MeshKey*)this; }
    } Meshes;
};

// src: PC_PDB_2019 0x14236e240
void MeshKeySet::DestroyKey(MeshKey* key)
{
    key->pPrev->pNext = key->pNext;
    key->pNext->pPrev = key->pPrev;
    key->pPrev = (MeshKey*)-1;
    key->pNext = (MeshKey*)-1;
    MeshBase* mesh = key->pMesh;
    if (mesh)
    {
        if (mesh->pBuffer)
            mesh->pBuffer->Release();
        mesh->pBuffer = 0;
        if (key->pMesh)
            key->pMesh->Scaleform_RefCountImpl_Release();
        key->pMesh = 0;
    }
    Scaleform_Memory_pGlobalHeap->Free(key);
    if (Meshes.IsEmpty())
        pManager->destroyKeySet(this);
}

}
}
}   // namespace ns_Scaleform_Render_MeshKeySet_DestroyKey

// @f4 0x14236e310  Scaleform/render/Render_MeshKey.h:194
namespace ns_Scaleform_Render_MeshKeySet_GetBounds {
struct MeshProvider
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
};

struct MeshProvider_KeySupport
{
    uint8_t unknown000[0x10];
    MeshProvider unknown010;
};

struct MeshKeySet
{
    uint8_t unknown000[0x20];
    MeshProvider_KeySupport* unknown020;
};

void* Scaleform_Render_MeshKeySet_GetBounds(MeshKeySet* object, void* result)
{
    MeshProvider_KeySupport* inner = object->unknown020;
    inner->unknown010.unknown030();
    return result;
}
}   // namespace ns_Scaleform_Render_MeshKeySet_GetBounds

// @f4 0x14236e340  Scaleform/render/Render_MeshKey.h:198
namespace ns_Scaleform_Render_MeshKeySet_GetCorrectBounds {
namespace Scaleform
{
namespace Render
{

template <class T>
struct RectData
{
    T x1, y1, x2, y2;
};

// src: RTTI
template <class T>
class Rect : public RectData<T>
{
};

template <class T>
struct Matrix2x4Data
{
    T M[2][4];
};

// src: RTTI
template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

struct StrokeGenerator;
struct ToleranceParams;

class MeshProvider
{
public:
    virtual ~MeshProvider();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual Rect<float> GetCorrectBounds(const Matrix2x4<float>& m, float morphRatio,
                                         StrokeGenerator* gen, const ToleranceParams* tol) const = 0;
};

class RefCounted
{
public:
    virtual ~RefCounted();
    int32_t RefCount;
};

class MeshProvider_KeySupport : public RefCounted, public MeshProvider
{
};

class MeshKeySet : public MeshProvider
{
public:
    virtual Rect<float> GetCorrectBounds(const Matrix2x4<float>& m, float morphRatio,
                                         StrokeGenerator* gen, const ToleranceParams* tol) const;

    void* pPrev;
    void* pNext;
    void* pManager;
    MeshProvider_KeySupport* pDelegate;
};

// src: PC_PDB_2019 0x14236e340
Rect<float> MeshKeySet::GetCorrectBounds(const Matrix2x4<float>& m, float morphRatio,
                                         StrokeGenerator* gen, const ToleranceParams* tol) const
{
    return pDelegate->GetCorrectBounds(m, morphRatio, gen, tol);
}

}
}
}   // namespace ns_Scaleform_Render_MeshKeySet_GetCorrectBounds

// @f4 0x14236e380  Scaleform/render/Render_MeshKey.h:190
// Scaleform_Render_MeshKeySet_GetData: forward a virtual call to the held object.
void Scaleform_Render_MeshKeySet_GetData(void* self)
{
    void* obj = *(void**)((char*)self + 0x20);
    void** vt = *(void***)((char*)obj + 0x10);
    ((void(__fastcall*)(void*))vt[3])((char*)obj + 0x10);
}

// @f4 0x14236e390  Scaleform/render/Render_MeshKey.h:207
namespace ns_Scaleform_Render_MeshKeySet_GetFillCount {
// The interface held at +0x10 of the shared part; only the slots called here are named.
class MeshProvider
{
public:
	virtual void Slot00();  // 00
	virtual void Slot01();  // 08
	virtual void Slot02();  // 10
	virtual void Slot03();  // 18
	virtual void Slot04();  // 20
	virtual void Slot05();  // 28
	virtual void Slot06();  // 30
	virtual void Slot07();  // 38
	virtual void Slot08();  // 40
	virtual void Slot09();  // 48
	virtual void Slot10();  // 50
};

// The shared part the owner points to.
struct MeshProvider_KeySupport
{
	void* m_first;                    // 00
	void* m_second;                   // 08
	MeshProvider m_interface;  // 10
};

// The owner: the shared part's pointer at +0x20.
struct MeshKeySet
{
	void* m_00;                  // 00
	void* m_08;                  // 08
	void* m_10;                  // 10
	void* m_18;                  // 18
	MeshProvider_KeySupport* m_shared;  // 20

	void Scaleform_Render_MeshKeySet_GetFillCount();
};

// Forwards to slot 10 of the shared part's interface.
void MeshKeySet::Scaleform_Render_MeshKeySet_GetFillCount()
{
	m_shared->m_interface.Slot10();
}
}   // namespace ns_Scaleform_Render_MeshKeySet_GetFillCount

// @f4 0x14236e3a0  Scaleform/render/Render_MeshKey.h:211
namespace ns_Scaleform_Render_MeshKeySet_GetFillData {
// The interface held at +0x10 of the shared part; only the slots called here are named.
class MeshProvider
{
public:
	virtual void Slot00();  // 00
	virtual void AddRef();  // 08
	virtual void Release();  // 10
	virtual void GetData();  // 18
	virtual void OnEvict();  // 20
	virtual void GetIdentityBounds();  // 28
	virtual void GetBounds();  // 30
	virtual void GetCorrectBounds();  // 38
	virtual void HitTestShape();  // 40
	virtual void GetLayerCount();  // 48
	virtual void GetFillCount();  // 50
	virtual void Slot11(void* a_first, void* a_second, void* a_third, void* a_fourth);  // 58
};

// The shared part the owner points to.
struct MeshProvider_KeySupport
{
	void* m_first;                    // 00
	void* m_second;                   // 08
	MeshProvider m_interface;  // 10
};

// The owner: the shared part's pointer at +0x20.
struct MeshKeySet
{
	void* m_00;                  // 00
	void* m_08;                  // 08
	void* m_10;                  // 10
	void* m_18;                  // 18
	MeshProvider_KeySupport* m_shared;  // 20

	void Scaleform_Render_MeshKeySet_GetFillData(void* a_first, void* a_second, void* a_third, void* a_fourth);
};

// Forwards to slot 11 of the shared part's interface.
void MeshKeySet::Scaleform_Render_MeshKeySet_GetFillData(void* data, void* layer, void* fillIndex, void* meshGenFlags)
{
	m_shared->m_interface.Slot11(data, layer, fillIndex, meshGenFlags);
}
}   // namespace ns_Scaleform_Render_MeshKeySet_GetFillData

// @f4 0x14236e3b0  Scaleform/render/Render_MeshKey.h:215
namespace ns_Scaleform_Render_MeshKeySet_GetFillMatrix {
// The interface held at +0x10 of the shared part; only the slots called here are named.
class MeshProvider
{
public:
	virtual void Slot00();  // 00
	virtual void Slot01();  // 08
	virtual void Slot02();  // 10
	virtual void Slot03();  // 18
	virtual void Slot04();  // 20
	virtual void Slot05();  // 28
	virtual void Slot06();  // 30
	virtual void Slot07();  // 38
	virtual void Slot08();  // 40
	virtual void Slot09();  // 48
	virtual void Slot10();  // 50
	virtual void Slot11();  // 58
	virtual void Slot12(void* a_first, void* a_second, void* a_third, void* a_fourth);  // 60
};

// The shared part the owner points to.
struct MeshProvider_KeySupport
{
	void* m_first;                    // 00
	void* m_second;                   // 08
	MeshProvider m_interface;  // 10
};

// The owner: the shared part's pointer at +0x20.
struct MeshKeySet
{
	void* m_00;                  // 00
	void* m_08;                  // 08
	void* m_10;                  // 10
	void* m_18;                  // 18
	MeshProvider_KeySupport* m_shared;  // 20

	void Scaleform_Render_MeshKeySet_GetFillMatrix(void* a_first, void* a_second, void* a_third, void* a_fourth);
};

// Forwards to slot 12 of the shared part's interface.
void MeshKeySet::Scaleform_Render_MeshKeySet_GetFillMatrix(void* mesh, void* matrix, void* layer, void* fillIndex)
{
	m_shared->m_interface.Slot12(mesh, matrix, layer, fillIndex);
}
}   // namespace ns_Scaleform_Render_MeshKeySet_GetFillMatrix

// @f4 0x14236e3c0  Scaleform/kernel/sf_list.h:145
// Returns the pointer field at offset 8. Name unknown.
struct Scaleform_List_GetFirst_MeshKey_Object
{
    void* pField00;  // 00
    void* pField08;  // 08
};

void* Scaleform_List_GetFirst_MeshKey(const Scaleform_List_GetFirst_MeshKey_Object* apObject)
{
    return apObject->pField08;
}

// @f4 0x14236e3d0  Scaleform/kernel/sf_list.h:145
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_List_GetFirst_MeshKeySet(Getter* self) {
    return self->value08;
}

// @f4 0x14236e3e0  Scaleform/render/Render_MeshKey.h:192
namespace ns_Scaleform_Render_MeshKeySet_GetIdentityBounds {
struct MeshProvider
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
};

struct Inner
{
    uint8_t unknown000[0x10];
    MeshProvider unknown010;
};

struct Object
{
    uint8_t unknown000[0x20];
    Inner* unknown020;
};

Object* Scaleform_Render_MeshKeySet_GetIdentityBounds(Object* object, Object* source)
{
    object->unknown020->unknown010.unknown028();
    return source;
}
}   // namespace ns_Scaleform_Render_MeshKeySet_GetIdentityBounds

// @f4 0x14236e410  Scaleform/render/Render_MeshKey.cpp:29
uint32_t Scaleform_Render_MeshKey_GetKeySize(uint8_t flags)
{
    uint32_t result = 3;
    if ((flags & 0x10) != 0)
        result = 0xd;
    return result + 1;
}

// @f4 0x14236e430  Scaleform/kernel/sf_list.h:146
namespace ns_Scaleform_List_GetLast_MeshKeySet {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_List_GetLast_MeshKeySet(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_List_GetLast_MeshKeySet

// @f4 0x14236e440  Scaleform/render/Render_MeshKey.h:204
namespace ns_Scaleform_Render_MeshKeySet_GetLayerCount {
// The interface held at +0x10 of the shared part; only the slots called here are named.
class MeshProvider
{
public:
	virtual void Slot00();  // 00
	virtual void Slot01();  // 08
	virtual void Slot02();  // 10
	virtual void Slot03();  // 18
	virtual void Slot04();  // 20
	virtual void Slot05();  // 28
	virtual void Slot06();  // 30
	virtual void Slot07();  // 38
	virtual void Slot08();  // 40
	virtual void Slot09();  // 48
	virtual void Slot10();  // 50
};

// The shared part the owner points to.
struct MeshProvider_KeySupport
{
	void* m_first;                    // 00
	void* m_second;                   // 08
	MeshProvider m_interface;  // 10
};

// The owner: the shared part's pointer at +0x20.
struct MeshKeySet
{
	void* m_00;                  // 00
	void* m_08;                  // 08
	void* m_10;                  // 10
	void* m_18;                  // 18
	MeshProvider_KeySupport* m_shared;  // 20

	void Scaleform_Render_MeshKeySet_GetLayerCount();
};

// Forwards to slot 9 of the shared part's interface.
void MeshKeySet::Scaleform_Render_MeshKeySet_GetLayerCount()
{
	m_shared->m_interface.Slot09();
}
}   // namespace ns_Scaleform_Render_MeshKeySet_GetLayerCount

// @f4 0x14236e450  Scaleform/render/Render_MeshKey.h:202
namespace ns_Scaleform_Render_MeshKeySet_HitTestShape {
// Scaleform's own RefCountImplCore (SF_RefCount.h: a virtual destructor above AddRef and Release, then the count) is not
// in include/ yet; the stand-ins below carry the layout the vtables and the constructors show.

// Render::MeshKeySet (vtable 0x142f00450, constructor 0x14236d820) is the mesh provider that holds the keys of one
// shape provider. Its MeshProvider queries are forwarded to that provider's key-support object, a
// MeshProvider_KeySupport, whose MeshProvider base sits at +0x10 (after the RefCountImplCore at +0: vtable, count).
// The target is slot 8 of MeshKeySet's table, MeshProvider::HitTestShape's slot.

namespace Scaleform
{
    template <class T>
    class Matrix2x4
    {
    public:
        T M[8];
    };

    typedef Matrix2x4<float> Matrix2x4F;

    template <class T>
    class Rect
    {
    public:
        T x1, y1, x2, y2;
    };

    typedef Rect<float> RectF;

    // The first base of MeshProvider_KeySupport (its destructor restores ??_7RefCountImplCore at +0): vtable, count.
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();
        virtual void AddRef();
        virtual void Release();
        unsigned int refCount;
    };

    namespace Render
    {
        class MeshBase;
        class VertexOutput;
        class StrokeGenerator;
        struct ToleranceParams;
        class MeshKeyManager;

        // Which of Scaleform's reference-count cores MeshProvider builds on is not established; its table starts with
        // the destructor, AddRef and Release, like this stand-in (it is not RefCountImplCore: no diamond warning).
        class MeshProviderRefCountCore
        {
        public:
            virtual ~MeshProviderRefCountCore();
            virtual void AddRef();
            virtual void Release();
            unsigned int refCount;
        };

        class MeshProvider : public MeshProviderRefCountCore
        {
        public:
            virtual ~MeshProvider();
            virtual bool GetData(MeshBase* mesh, VertexOutput* output, unsigned int count) = 0;
            virtual bool unkSlot4() const;                 // false in the base (0x1421d8680)
            virtual RectF GetIdentityBounds() const;
            virtual RectF GetBounds(const Matrix2x4F& matrix) const;
            virtual RectF GetCorrectBounds(const Matrix2x4F& matrix, float scale, StrokeGenerator* stroke, const ToleranceParams* toleranceParams) const;
            virtual bool HitTestShape(const Matrix2x4F& matrix, float x, float y, float tolerance, StrokeGenerator* stroke, const ToleranceParams* toleranceParams) const;
            virtual unsigned int GetLayerCount() const;
            virtual bool unkSlot10() const;                // false in the base (0x1421d73d0)
            virtual bool unkSlot11() const;                // false in the base (0x1421d73f0)
            virtual void GetFillMatrix(MeshBase* mesh, Matrix2x4F* matrix, unsigned int fill, unsigned int layer, unsigned int count) const;
            virtual bool unkSlot13() const;                // true in the base (0x1421d84b0)
        };

        class MeshProvider_KeySupport : public RefCountImplCore, public MeshProvider
        {
        public:
            virtual ~MeshProvider_KeySupport();
        };

        class MeshKeySet : public MeshProvider
        {
        public:
            virtual bool HitTestShape(const Matrix2x4F& matrix, float x, float y, float tolerance, StrokeGenerator* stroke, const ToleranceParams* toleranceParams) const;

            void* unknown10;
            MeshKeyManager* pManager;            // +0x18
            MeshProvider_KeySupport* pProvider;  // +0x20
            void* keysPrev;                      // +0x28: the list of this set's keys
            void* keysNext;
        };
    }
}

// src: reasoned: slot 8 of MeshProvider's table (0x142ec9630) is MeshProvider::HitTestShape in the symbol map, the
// entry forwards to slot 8 of the provider's MeshProvider base, and its siblings forward slot for slot.
bool Scaleform::Render::MeshKeySet::HitTestShape(const Scaleform::Matrix2x4F& m, float x, float y, float morphRatio,
                                                 StrokeGenerator* gen, const ToleranceParams* tol) const
{
    return pProvider->HitTestShape(m, x, y, morphRatio, gen, tol);
}
}   // namespace ns_Scaleform_Render_MeshKeySet_HitTestShape

// @f4 0x14236e460  Scaleform/kernel/sf_list.h:151
// True when the link at offset 8 points back at the node itself
// (the usual empty test of an intrusive circular list head). Name unknown.
struct Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_IsEmpty_Node
{
    Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_IsEmpty_Node* pPrev;  // 00
    Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_IsEmpty_Node* pNext;  // 08
};

bool Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_IsEmpty(const Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_IsEmpty_Node* apNode)
{
    return apNode->pNext == apNode;
}

// @f4 0x14236e470  Scaleform/kernel/sf_list.h:151
// Checks whether the object's owner field points at its container.
// src: reasoned name
bool Scaleform_List_IsEmpty_MeshKeySet(void* p)
{
    void* expected = p != NULL ? (char*)p - 8 : NULL;
    return *(void**)((char*)p + 8) == expected;
}

// @f4 0x14236e490  Scaleform/kernel/sf_list.h:154
bool Scaleform_List_Scaleform_Render_MeshKey_Scaleform_Render_MeshKey_IsNull(const void* left, const void* right)
{
    return right == left;
}

// @f4 0x14236e4a0  Scaleform/render/Render_MeshKey.h:217
namespace ns_Scaleform_Render_MeshKeySet_IsValid {
struct MeshKeySet
{
    bool Scaleform_Render_MeshKeySet_IsValid() const;

    uint8_t unk00[0x20];
    void* value; // 0x20
};

// Compares the field with zero.
bool MeshKeySet::Scaleform_Render_MeshKeySet_IsValid() const
{
    return value != NULL;
}
}   // namespace ns_Scaleform_Render_MeshKeySet_IsValid

// @f4 0x14236e4b0  Scaleform/kernel/SF_Atomic.h:722
__int64 Scaleform_AtomicOps_Scaleform_Render_MeshKeyManager_Load_Acquire(const __int64* value)
{
    return *value;
}

// @f4 0x14236e4c0  Scaleform/kernel/SF_Atomic.h:755
__int64 Scaleform_AtomicValueBase_Scaleform_Render_MeshKeyManager_Load_Acquire(const __int64* value)
{
    return *value;
}

// @f4 0x14236e4d0  Scaleform/render/Render_MeshKey.cpp:51
namespace ns_Scaleform_Render_MeshKey_Match {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshKey.cpp, MeshKey::Match
// src: PC_PDB_2019 0x14236e4d0

namespace Scaleform {

template<class C> class ListNode
{
public:
    C* pPrev;
    C* pNext;
};

template<class C> class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
};

namespace Render {

struct ToleranceParams
{
    float Epsilon, CurveTolerance, CollinearityTolerance, IntersectionEpsilon;
    float FillLowerScale, FillUpperScale, FillAliasedLowerScale, FillAliasedUpperScale;
    float StrokeLowerScale, StrokeUpperScale, HintedStrokeLowerScale, HintedStrokeUpperScale;
    float Scale9LowerScale, Scale9UpperScale, EdgeAAScale, MorphTolerance;
    float MinDet3D, MinScale3D;
};

class MeshBase
{
public:
    unsigned GetLayer() const { return Layer; }
private:
    char     pad[0x94];
    unsigned Layer;
};

class MeshKeySet;

class MeshKey : public ListNode<MeshKey>
{
public:
    enum KeyFlags
    {
        KF_Fill          = 0x0001,
        KF_Stroke        = 0x0002,
        KF_StrokeHinted  = 0x0003,
        KF_KeyTypeMask   = 0x0007,
        KF_Scale9Grid    = 0x0010,
        KF_NormalStroke  = 0x0020,
        KF_EdgeAA        = 0x0040,
        KF_Mask          = 0x0080,
        KF_GradientMorph = 0x0100,
        KF_Degenerate    = 0x8000
    };

    bool Match(unsigned layer, unsigned flags,
               const float* keyData, const ToleranceParams& cfg) const;

    MeshKeySet*   pKeySet;
    Ptr<MeshBase> pMesh;
    unsigned short Size;
    unsigned short Flags;
    unsigned      UseCount;
    float         Data[1];
};

bool MeshKey::Match(unsigned layer, unsigned flags,
                    const float* keyData, const ToleranceParams& cfg) const
{
    if (flags != Flags || layer != pMesh->GetLayer() )
        return false;

    if (flags & KF_Degenerate)
        return true;

    unsigned i;

    if (flags & KF_Scale9Grid)
    {
        for(i = 0; i < 8; ++i)
        {
            if (keyData[i] != Data[i])
            {
                return false;
            }
        }

        for(i = 0; i < 3; ++i)
        {
            if (keyData[i+8] < Data[i+8] * cfg.Scale9LowerScale ||
                keyData[i+8] > Data[i+8] * cfg.Scale9UpperScale)
            {
                return false;
            }
        }

        for(i = 0; i < 2; ++i)
        {
            if (keyData[i+11] != Data[i+11])
            {
                return false;
            }
        }
    }
    else
    {
        unsigned s = 3;
        float lowerScale = cfg.FillLowerScale;
        float upperScale = cfg.FillUpperScale;
        if ((flags & KF_EdgeAA) == 0 || (flags & KF_Mask) != 0)
        {
            lowerScale = cfg.FillAliasedLowerScale;
            upperScale = cfg.FillAliasedUpperScale;
        }

        switch(flags & KF_KeyTypeMask)
        {
        case KF_Fill:
            for(i = 0; i < s; ++i)
            {
                if (keyData[i] < Data[i] * lowerScale ||
                    keyData[i] > Data[i] * upperScale)
                {
                    return false;
                }
            }
            break;

        case KF_Stroke:
            lowerScale = cfg.StrokeLowerScale;
            upperScale = cfg.StrokeUpperScale;
            if (flags & KF_NormalStroke)
            {
                float sx = keyData[0] * *(Data+1);
                float sy = keyData[1] * Data[0];
                if (keyData[2] >= *(Data+2) * 0.999f &&
                    keyData[2] <= *(Data+2) * 1.001f &&
                    sx >= sy * 0.999f && sx <= sy * 1.001f)
                {
                    lowerScale = cfg.FillLowerScale;
                    upperScale = cfg.FillUpperScale;
                }
            }
            for(i = 0; i < s; ++i)
            {
                if (keyData[i] < Data[i] * lowerScale ||
                    keyData[i] > Data[i] * upperScale)
                {
                    return false;
                }
            }
            break;

        case KF_StrokeHinted:
            for(i = 0; i < s; ++i)
            {
                if (keyData[i] < Data[i] * cfg.HintedStrokeLowerScale ||
                    keyData[i] > Data[i] * cfg.HintedStrokeUpperScale)
                {
                    return false;
                }
            }
            break;
        }
    }

    if (keyData[Size-1] < Data[Size-1] * (1-cfg.MorphTolerance) ||
        keyData[Size-1] > Data[Size-1] * (1+cfg.MorphTolerance))
    {
        return false;
    }
    return true;
}

}}
}   // namespace ns_Scaleform_Render_MeshKey_Match

// @f4 0x14236e7b0  Scaleform/render/Render_MeshKey.cpp:416
namespace ns_Scaleform_Render_MeshKeySet_OnEvict {
struct Node {
    Node* prev;   // 00
    Node* next;   // 08
    char pad10[8];
    void* key;             // 18
    char pad20[4];
    int32_t count;         // 24
};

struct MeshKeySet {
    char pad00[0x28];
    Node anchor;  // 28
    void Scaleform_Render_MeshKeySet_OnEvict(void* key);
};

void Scaleform_Render_MeshKeySet_DestroyKey(MeshKeySet* self, Node* node, void* key);

void MeshKeySet::Scaleform_Render_MeshKeySet_OnEvict(void* pmesh)
{
    for (Node* n = anchor.next; n != &anchor; n = n->next) {
        if (pmesh == n->key) {
            if (n->count == 0)
                Scaleform_Render_MeshKeySet_DestroyKey(this, n, pmesh);
            return;
        }
    }
}
}   // namespace ns_Scaleform_Render_MeshKeySet_OnEvict

// @f4 0x14236e970  Scaleform/render/Render_MeshKey.cpp:310
namespace ns_Scaleform_Render_MeshKey_Release {
extern "C" void Scaleform_Render_MeshKeySet_DestroyKey(void* self, void* obj);

struct Vtbl {
    void* unk00;
    uint8_t (*unk08)(void*);
};

struct MeshKey {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    uint16_t unk20;
    uint16_t unk22;
    uint32_t unk24;
};

extern "C" void Scaleform_Render_MeshKey_Release(MeshKey* self)
{
    if (--self->unk24 != 0) {
        return;
    }
    void* p = self->unk18;
    if (p != nullptr) {
        Vtbl* vtbl = *reinterpret_cast<Vtbl**>(p);
        if (!vtbl->unk08(p) && (self->unk22 & 0x110) == 0) {
            return;
        }
    }
    Scaleform_Render_MeshKeySet_DestroyKey(self->unk10, self);
}
}   // namespace ns_Scaleform_Render_MeshKey_Release

// @f4 0x14236ec10  Scaleform/render/Render_MeshKey.cpp:575
namespace ns_Scaleform_Render_MeshKeyManager_destroyKeySetList_NTS {
namespace Scaleform
{
	// Scaleform::RefCountVImpl::Release
	void Scaleform_RefCountImpl_Release(void* object);

	namespace Render
	{
		struct MeshKeySet;

		// Links embedded in every list element.
		struct MeshKeySetNode
		{
			MeshKeySet* pPrev;
			MeshKeySet* pNext;
		};

		// Object that owns a key set; detached when the set is destroyed.
		struct MeshKeySetOwner
		{
			char pad00[0x18];
			void* pRefHolder;	// 18, reference released on detach
			MeshKeySet* pKeySet;	// 20
		};

		// src: RTTI (MeshKeySet)
		struct MeshKeySet : public MeshKeySetNode
		{
			virtual ~MeshKeySet();

			char pad18[0x08];
			MeshKeySetOwner* pDelegate;	// 20
		};

		// Intrusive circular list; the root acts as a sentinel element.
		struct MeshKeySetList
		{
			MeshKeySetNode Root;

			MeshKeySetList()
			{
				Root.pNext = Root.pPrev = sentinel();
			}

			MeshKeySet* sentinel()
			{
				return static_cast<MeshKeySet*>(&Root);
			}

			bool IsEmpty() const
			{
				return Root.pNext == static_cast<const MeshKeySet*>(&Root);
			}

			MeshKeySet* GetFirst()
			{
				return Root.pNext;
			}

			MeshKeySet* GetLast()
			{
				return Root.pPrev;
			}

			// Moves every element of src to the front of this list.
			void PushListToFront(MeshKeySetList& src)
			{
				if (!src.IsEmpty())
				{
					MeshKeySet* first = src.GetFirst();
					MeshKeySet* last = src.GetLast();
					src.Root.pNext = src.Root.pPrev = src.sentinel();
					last->pNext = Root.pNext;
					first->pPrev = sentinel();
					Root.pNext->pPrev = last;
					Root.pNext = first;
				}
			}
		};

		// Scaleform::List<Scaleform::Render::MeshKeySet,Scaleform::Render::MeshKeySet>::IsEmpty
		bool Scaleform_List_IsEmpty_MeshKeySet(const MeshKeySetList* list);

		class MeshKeyManager
		{
		public:
			enum KeySetListType
			{
				KeySetList_Active,
				KeySetList_Killed,
			};

			void destroyKeySetList_NTS(KeySetListType type);

			char pad00[0x38];
			MeshKeySetList KeySets[2];	// 38
		};

		// Destroys every key set on one of the manager's lists. Sets on lists other than the killed one
		// first detach from their owner. Caller holds the manager's lock.
		// src: PC_PDB_2019 0x14236ec10
		void MeshKeyManager::destroyKeySetList_NTS(KeySetListType type)
		{
			if (KeySets[type].IsEmpty())
			{
				return;
			}

			MeshKeySetList list;
			list.PushListToFront(KeySets[type]);
			do
			{
				MeshKeySet* keySet = list.GetFirst();
				if (type != KeySetList_Killed && keySet->pDelegate)
				{
					MeshKeySetOwner* owner = keySet->pDelegate;
					owner->pKeySet = 0;
					void* ref = _InterlockedExchangePointer(&owner->pRefHolder, 0);
					if (ref)
					{
						Scaleform_RefCountImpl_Release(ref);
					}
					keySet->pDelegate = 0;
				}
				keySet->pPrev->pNext = keySet->pNext;
				keySet->pNext->pPrev = keySet->pPrev;
				keySet->pPrev = reinterpret_cast<MeshKeySet*>(-1);
				keySet->pNext = reinterpret_cast<MeshKeySet*>(-1);
				delete keySet;
			} while (!Scaleform_List_IsEmpty_MeshKeySet(&list));
		}
	}
}
}   // namespace ns_Scaleform_Render_MeshKeyManager_destroyKeySetList_NTS

// @f4 0x14236ed20  Scaleform/render/Render_MeshKey.cpp:434
namespace ns_Scaleform_Render_MeshKeySet_findMatchingKey {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshKey.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14236ed20
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
          ValueType* GetFirst()       { return Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace SIMD {
namespace SSE {
class InstructionSet
{
public:
    static void Prefetch(const void * p, int offset)
    {
        return _mm_prefetch( (const char*)p + offset, 2 );
    }
    template<class T>
    static void PrefetchObj( const T * obj )
    {
        static const int cacheLineSize = 32;
        switch((sizeof(T)-1)/cacheLineSize)
        {
            default:
            case 7: Prefetch(obj, 7*cacheLineSize);
            case 6: Prefetch(obj, 6*cacheLineSize);
            case 5: Prefetch(obj, 5*cacheLineSize);
            case 4: Prefetch(obj, 4*cacheLineSize);
            case 3: Prefetch(obj, 3*cacheLineSize);
            case 2: Prefetch(obj, 2*cacheLineSize);
            case 1: Prefetch(obj, 1*cacheLineSize);
            case 0: Prefetch(obj, 0*cacheLineSize);
        }
    }
};
}
typedef SSE::InstructionSet IS;
}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
    float      FillLowerScale;
    float      FillUpperScale;
    float      FillAliasedLowerScale;
    float      FillAliasedUpperScale;
    float      StrokeLowerScale;
    float      StrokeUpperScale;
    float      HintedStrokeLowerScale;
    float      HintedStrokeUpperScale;
    float      Scale9LowerScale;
    float      Scale9UpperScale;
    float      MorphTolerance;
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
    UPInt       StagingBufferSize;
    UPInt       StagingBufferOffset;
    UPInt       StagingBufferIndexOffset;
    unsigned    PinCount;
    unsigned    VertexCount;
    unsigned    IndexCount;
};
struct Scale9GridData : public RefCountBase<Scale9GridData, Stat_Default_Mem>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
    Renderer2DImpl* pRenderer2D;
    Ptr<MeshProvider>   pProvider;
    Ptr<Scale9GridData> pScale9Grid;
    Matrix2F    ViewMatrix;
    float       MorphRatio;
    unsigned    Layer;
    unsigned    MGFlags;
public:
    unsigned        GetLayer()        const { return Layer; }
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKey : public ListNode<MeshKey>
{
public:
    enum KeyFlags
    {
        KF_Fill          = 0x0001,
        KF_Stroke        = 0x0002,
        KF_StrokeHinted  = 0x0003,
        KF_KeyTypeMask   = 0x0007,
        KF_Scale9Grid    = 0x0010,
        KF_NormalStroke  = 0x0020,
        KF_EdgeAA        = 0x0040,
        KF_Mask          = 0x0080,
        KF_GradientMorph = 0x0100,
        KF_Degenerate    = 0x8000
    };
    bool Match(unsigned layer, unsigned flags,
               const float* keyData, const ToleranceParams& cfg) const;
public:
    MeshKeySet* pKeySet;
    Ptr<MeshBase> pMesh;
    UInt16      Size;
    UInt16      Flags;
    float       Data[1];
};
class MeshKeySetHandle
{
    friend class MeshKeyManager;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
class MeshKeySet : public ListNode<MeshKeySet>, public MeshProvider,
                   public NewOverrideBase<StatRender_Mem>
{
private:
    Ptr<MeshKeyManager>       pManager;
    MeshProvider_KeySupport*  pDelegate;
    List<MeshKey>             Meshes;
    MeshKey* findMatchingKey(unsigned layer, unsigned flags,
                             const float* keyData, const ToleranceParams& cfg);
};
}}
namespace Scaleform { namespace Render {
bool MeshKey::Match(unsigned layer, unsigned flags,
                    const float* keyData, const ToleranceParams& cfg) const
{
    if (flags != Flags || layer != pMesh->GetLayer() )
        return false;
    if (flags & KF_Degenerate)
        return true;
    unsigned i;
    if (flags & KF_Scale9Grid)
    {
        for(i = 0; i < 8; ++i)
        {
            if (keyData[i] != Data[i])
            {
                return false;
            }
        }
        for(i = 0; i < 3; ++i)
        {
            if (keyData[i+8] < Data[i+8] * cfg.Scale9LowerScale ||
                keyData[i+8] > Data[i+8] * cfg.Scale9UpperScale)
            {
                return false;
            }
        }
        for(i = 0; i < 2; ++i)
        {
            if (keyData[i+11] != Data[i+11])
            {
                return false;
            }
        }
    }
    else
    {
        unsigned s = 3;
        float lowerScale = cfg.FillLowerScale;
        float upperScale = cfg.FillUpperScale;
        if ((flags & KF_EdgeAA) == 0 || (flags & KF_Mask) != 0)
        {
            lowerScale = cfg.FillAliasedLowerScale;
            upperScale = cfg.FillAliasedUpperScale;
        }
        switch(flags & KF_KeyTypeMask)
        {
        case KF_Fill:
            for(i = 0; i < s; ++i)
            {
                if (keyData[i] < Data[i] * lowerScale ||
                    keyData[i] > Data[i] * upperScale)
                {
                    return false;
                }
            }
            break;
        case KF_Stroke:
            lowerScale = cfg.StrokeLowerScale;
            upperScale = cfg.StrokeUpperScale;
            if (flags & KF_NormalStroke)
            {
                float sx = keyData[0] * *(Data+1);
                float sy = keyData[1] * Data[0];
                if (keyData[2] >= *(Data+2) * 0.999f &&
                    keyData[2] <= *(Data+2) * 1.001f &&
                    sx >= sy * 0.999f && sx <= sy * 1.001f)
                {
                    lowerScale = cfg.FillLowerScale;
                    upperScale = cfg.FillUpperScale;
                }
            }
            for(i = 0; i < s; ++i)
            {
                if (keyData[i] < Data[i] * lowerScale ||
                    keyData[i] > Data[i] * upperScale)
                {
                    return false;
                }
            }
            break;
        case KF_StrokeHinted:
            for(i = 0; i < s; ++i)
            {
                if (keyData[i] < Data[i] * cfg.HintedStrokeLowerScale ||
                    keyData[i] > Data[i] * cfg.HintedStrokeUpperScale)
                {
                    return false;
                }
            }
            break;
        }
    }
    if (keyData[Size-1] < Data[Size-1] * (1-cfg.MorphTolerance) ||
        keyData[Size-1] > Data[Size-1] * (1+cfg.MorphTolerance))
    {
        return false;
    }
    return true;
}
MeshKey* MeshKeySet::findMatchingKey(unsigned layer, unsigned flags,
                                     const float* keyData, const ToleranceParams& cfg)
{
    MeshKey* key = Meshes.GetFirst();
    while (!Meshes.IsNull(key))
    {
        SIMD::IS::PrefetchObj(key->pMesh.GetPtr());
        SIMD::IS::PrefetchObj(key->pNext);
        if (key->Match(layer, flags, keyData, cfg))
        {
            return key;
        }
        key = key->pNext;
    }
    return 0;
}
}}
}   // namespace ns_Scaleform_Render_MeshKeySet_findMatchingKey

// @f4 0x14236edd0  Scaleform/render/Render_MeshKey.cpp:537
namespace ns_Scaleform_Render_MeshKeyManager_providerLost {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshKey.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14236edd0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class VertexOutput;
class MeshBase;
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
class MeshKeySet : public ListNode<MeshKeySet>, public MeshProvider,
                   public NewOverrideBase<StatRender_Mem>
{
    friend class MeshKeyManager;
public:
    virtual bool    GetData(MeshBase *mesh, VertexOutput* out, unsigned meshGenFlags);
private:
    MeshProvider_KeySupport*  pDelegate;
};
class MeshKeyManager : public RefCountBase<MeshKeyManager, StatRender_Mem>
{
private:
    enum KeySetListType
    {
        KeySet_LiveList,
        KeySet_KillList,
        KeySet_List_Count
    };
    Lock              KeySetLock;
    List<MeshKeySet>  KeySets[KeySet_List_Count];
    Lock* getLock() { return &KeySetLock; }
    void  providerLost(MeshKeySetHandle& handle);
};
}}
namespace Scaleform { namespace Render {
void MeshKeyManager::providerLost(MeshKeySetHandle& handle)
{
    Lock::Locker scopeLock(getLock());
    MeshKeySet* keySet = handle.pKeySet;
    if (!keySet)
        return;
    keySet->RemoveNode();
    KeySets[KeySet_KillList].PushBack(keySet);
    keySet->pDelegate = 0;
    handle.pKeySet = 0;
}
}}
}   // namespace ns_Scaleform_Render_MeshKeyManager_providerLost

// @f4 0x14236ee60  Scaleform/render/Render_MeshKey.cpp:324
void Scaleform_Render_MeshKeyManager_providerLost(void* object, void** slot);
void Scaleform_RefCountImpl_Release(void* object);

void Scaleform_Render_MeshKeySetHandle_releaseCache(void** slot)
{
    void* object = InterlockedExchangePointer(slot, NULL);
    if (object != NULL)
    {
        Scaleform_Render_MeshKeyManager_providerLost(object, slot);
        Scaleform_RefCountImpl_Release(object);
    }
}

// @f4 0x14236eeb0  Scaleform/render/Render_MeshKey.cpp:456
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

void Scaleform_Render_MeshKeySet_releaseDelegate_RenderThread(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(value1 + 0x20) = 0;
    const uint64_t atomicValue3 = static_cast<uint64_t>(reinterpret_cast<std::atomic<uint64_t>*>(value1 + 0x18)->exchange(static_cast<uint64_t>(0)));
    if (atomicValue3 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x20) = 0;
        return;
    }
    Scaleform_RefCountImpl_Release(atomicValue3);
    *reinterpret_cast<uint64_t*>(self + 0x20) = 0;
    return;
}

// @f4 0x142b31850  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
