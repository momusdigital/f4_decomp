// Functions of Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <math.h>
#include <stdint.h>
#include "havok_base.h"
#include "shared/hkbVariableBindingSet.h"

// @f4 0x141f739c0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:220
// Returns the square root of the value (a scalar SSE square root).
float hkMath_sqrt_BSReverseSpineTwistModifier(float value)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&value)));
}

// @f4 0x141f739e0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
// Clears the sign bit of each of the four lanes (absolute value of four floats held as integers).
__m128i hkMath_quadFabs_BSReverseSpineTwistModifier(__m128i a_value)
{
	return _mm_srli_epi32(_mm_slli_epi32(a_value, 1), 1);
}

// @f4 0x141f73a00  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:702
// Returns the absolute value of the float (its sign bit cleared with SSE integer shifts).
float hkMath_fabs_BSReverseSpineTwistModifier(float value)
{
    __m128i bits = _mm_castps_si128(_mm_load_ss(&value));
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1)));
}

// @f4 0x141f73a20  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:192
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0x41200000;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    return fields;
}

// @f4 0x141f73a40  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:198
// Returns its argument unchanged.
void* BSSpringState_ctor_hkFinishLoadedObjectFlag(void* object)
{
    return object;
}

// @f4 0x141f73a50  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:207
// A critically damped spring that smooths a value toward a target.  src: PC_PDB_2019 (layout)
class BSSpringState {
public:
    float Update(float timestep, float maxSmoothedValue, float maxAbsInputValue);

    float m_SpringConstant;               // 0x00
    float m_IN_ValueToSmooth;             // 0x04
    float m_Current;                      // 0x08
    float m_Equilibrium;                  // 0x0c
    float m_Velocity;                     // 0x10
};

// Scalar SSE helpers (reasoned): they load their arguments from memory, as the game's do.
inline float SSEClamp(float afValue, float afMin, float afMax)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&afValue), _mm_load_ss(&afMin)), _mm_load_ss(&afMax)));
}

inline float SSEAbs(float afValue)
{
    __m128i kBits = _mm_castps_si128(_mm_load_ss(&afValue));
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(kBits, 1), 1)));
}

inline float SSESqrt(float afValue)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&afValue)));
}

// Advances the spring by timestep: the input (clamped to +-maxAbsInputValue and scaled to maxSmoothedValue) is the
// equilibrium, and the exact critically damped solution moves the current value toward it.  src: PC_PDB_2019 0x141f73a50
float BSSpringState::Update(float timestep, float maxSmoothedValue, float maxAbsInputValue)
{
    float fScale = maxSmoothedValue / maxAbsInputValue;
    m_Equilibrium = SSEClamp(-m_IN_ValueToSmooth, -maxAbsInputValue, maxAbsInputValue) * fScale;
    float fOffset = m_Current - m_Equilibrium;
    if (SSEAbs(fOffset) > 0.0001f) {
        float fOmega = SSESqrt(m_SpringConstant);
        float fDecay = expf(-(fOmega * timestep));
        float fB = fOmega * fOffset + m_Velocity;
        float fDisplacement = (fB * timestep + fOffset) * fDecay;
        m_Current = m_Equilibrium + fDisplacement;
        m_Velocity = fB * fDecay - fDisplacement * fOmega;
    }
    return m_Current;
}

// @f4 0x141f73c50  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:58
namespace ns_BSReverseSpineTwistModifier_ctor_2 {
struct BSReverseSpineTwistModifier;
struct Arg1;

struct Member58_Object
{
	char data[0x78];
};

struct BSSpringState
{
	char data[0x18];
};

struct BSReverseSpineTwistModifier
{
	void** pVtable;
	char pad08[0x48];
	unsigned char u50;
	char pad51[0x7];
	Member58_Object k58;
	BSSpringState kd0;
	unsigned __int64 ue8;
	unsigned int uf0;
	unsigned int uf4;
};

struct hkBool
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	hkBool k58;
};

extern void* hkbModifier_vftable[];
extern void* BSReverseSpineTwistModifier_vftable[];
void hkbNode_ctor();
void BSSpringState_ctor_BSReverseSpineTwistModifier(void*);
void hkString_memCpy(void*, void*, unsigned int);

BSReverseSpineTwistModifier* BSReverseSpineTwistModifier_ctor(BSReverseSpineTwistModifier* apThis, Arg1* mod)
{
	hkbNode_ctor();
	apThis->pVtable = hkbModifier_vftable;
	apThis->u50 = (unsigned char)mod->u50;
	apThis->pVtable = BSReverseSpineTwistModifier_vftable;
	BSSpringState_ctor_BSReverseSpineTwistModifier(&apThis->kd0);
	apThis->ue8 = 0;
	apThis->uf0 = 0;
	apThis->uf4 = 0x80000000;
	hkString_memCpy(&apThis->k58, &mod->k58, 0x8c);
	return apThis;
}
}   // namespace ns_BSReverseSpineTwistModifier_ctor_2

// @f4 0x141f73f10  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:102
void BSReverseSpineTwistModifier_deactivate(void* self)
{
    *reinterpret_cast<uint32_t*>(static_cast<unsigned char*>(self) + 0xf0) = 0;
}

// @f4 0x141f73f30  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:111
namespace ns_BSReverseSpineTwistModifier_isValid {
class hkbCharacter;

// src: PC_PDB_2019 (class name and the bone index fields)
class BSReverseSpineTwistModifier {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    uint8_t unk08[0x10 - 0x08];
    hkbVariableBindingSet* m_variableBindingSet;   // hkRefPtr
    uint8_t unk18[0x5a - 0x18];
    short m_COMIndex;
    short m_Bone0Index;
    uint8_t unk5E[0x80 - 0x5e];
    short m_Bone1Index;
    uint8_t unk82[0xb0 - 0x82];
    short m_Bone2Index;
};

// src: PC_PDB_2019 0x141f73f30
bool BSReverseSpineTwistModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    const hkbVariableBindingSet* bindings = m_variableBindingSet;
    const hkBool comValid = m_COMIndex >= 0 || (bindings && bindings->findBindingByMemberPath("COMIndex"));
    const hkBool bone0Valid = m_Bone0Index >= 0 || (bindings && bindings->findBindingByMemberPath("Bone0Index"));
    const hkBool bone1Valid = m_Bone1Index >= 0 || (bindings && bindings->findBindingByMemberPath("Bone1Index"));
    const hkBool bone2Valid = m_Bone2Index >= 0 || (bindings && bindings->findBindingByMemberPath("Bone2Index"));
    const bool valid = comValid && bone0Valid && bone1Valid && bone2Valid;
    if (!valid) {
        if (!comValid) {
            errorString = "You must specify a COM bone.";
        } else if (!bone0Valid) {
            errorString = "You must specify a first bone.";
        } else if (!bone1Valid) {
            errorString = "You must specify a second bone.";
        } else if (!bone2Valid) {
            errorString = "You must specify a third bone.";
        }
    }
    return valid;
}
}   // namespace ns_BSReverseSpineTwistModifier_isValid

// @f4 0x141f74090  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:140
namespace ns_BSReverseSpineTwistModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSReverseSpineTwistModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x100);
    return mem ? BSReverseSpineTwistModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSReverseSpineTwistModifier_cloneNode

// @f4 0x141f742e0  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:181
namespace ns_BSReverseSpineTwistModifier_predictiveModify {
struct BSReverseSpineTwistModifier;

struct BSReverseSpineTwistModifier
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};


void BSReverseSpineTwistModifier_predictiveModify(BSReverseSpineTwistModifier* apArg1)
{
    apArg1->vf23();
}
}   // namespace ns_BSReverseSpineTwistModifier_predictiveModify

// @f4 0x141f742f0  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:66

class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void activate();

private:
    char m_beforeFlags[0x43 - 8];

protected:
    unsigned char m_nodeFlags;

private:
    char m_afterFlags[0xd0 - 0x44];
};

extern char* BSSpringState_ctor_BSReverseSpineTwistModifier(char* springState);

class BSReverseSpineTwistModifier : public hkbNode {
public:
    BSReverseSpineTwistModifier(hkFinishLoadedObjectFlag flag);

private:
    char m_springZ[0x18];
    short* m_parentOfBone0ToCOMIndicesData;
    int m_parentOfBone0ToCOMIndicesSize;
    int m_parentOfBone0ToCOMIndicesCapacity;
    char m_trailing[8];
};

// src: PC_PDB_2019 0x141f742f0
BSReverseSpineTwistModifier::BSReverseSpineTwistModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
    BSSpringState_ctor_BSReverseSpineTwistModifier(m_springZ);
    m_parentOfBone0ToCOMIndicesCapacity = static_cast<int>(0x80000000u);
    m_parentOfBone0ToCOMIndicesData = nullptr;
    m_parentOfBone0ToCOMIndicesSize = 0;
    if (flag.m_finishing)
        m_nodeFlags = 0x78;
}

// @f4 0x141f74370
namespace ns_BSReverseSpineTwistModifier_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkbNode_dtor(void* object);

struct BSReverseSpineTwistModifier {
    uint8_t field00[0xe8];
    void* m_parentOfBone0ToCOMIndices_m_data;
    uint32_t m_parentOfBone0ToCOMIndices_m_size;
    int32_t m_parentOfBone0ToCOMIndices_m_capacityAndFlags;
};

void BSReverseSpineTwistModifier_dtor(BSReverseSpineTwistModifier* object)
{
    int32_t count = object->m_parentOfBone0ToCOMIndices_m_capacityAndFlags;
    object->m_parentOfBone0ToCOMIndices_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(object->m_parentOfBone0ToCOMIndices_m_data, bytes);
    }
    object->m_parentOfBone0ToCOMIndices_m_data = 0;
    object->m_parentOfBone0ToCOMIndices_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    hkbNode_dtor(object);
}
}   // namespace ns_BSReverseSpineTwistModifier_dtor

// @f4 0x141f743e0  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.h:67
namespace ns_BSReverseSpineTwistModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSReverseSpineTwistModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSReverseSpineTwistModifier_operator_new

// @f4 0x141f74410  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.h:67
namespace ns_BSReverseSpineTwistModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSReverseSpineTwistModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSReverseSpineTwistModifier_operator_delete

// @f4 0x141f74460
namespace ns_BSReverseSpineTwistModifier_scalar_deleting_dtor {
// Reference: saved FNV hkawaveletcompressedanimationclass.cpp ClearAndNotify; sibling task-0850 TLS/callback binding reviewed read-only.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void ReturnMemory(void*,unsigned);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Array {unsigned short* data;int count;unsigned capacity;void Clear(hkMemoryAllocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->ReturnMemory(data,(cap&0x3fffffff)*2);data=0;capacity=0x80000000;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void slot0();virtual void blockAlloc();virtual void Notify(void*,unsigned);};
struct ThreadData{
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
Callback* callback;};
class hkbVariableBindingSet;
class hkbNodeInfo;
struct BSReverseSpineTwistModifier {void* vtable;unsigned short field8,size;unsigned fieldc;
hkbVariableBindingSet* m_variableBindingSet;
void* m_cachedBindables_m_data;
void* field20;
void* field28;
void* m_userData;
void* m_name;
void* field40;
hkbNodeInfo* m_nodeInfo;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
Array array;void hkbNode_dtor();BSReverseSpineTwistModifier* BSReverseSpineTwistModifier_scalar_deleting_dtor(unsigned);};
BSReverseSpineTwistModifier* BSReverseSpineTwistModifier::BSReverseSpineTwistModifier_scalar_deleting_dtor(unsigned flags){array.Clear(&hkContainerHeapAllocator_s_alloc);hkbNode_dtor();if(flags&1){unsigned bytes=size==0xffff?0x100:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_BSReverseSpineTwistModifier_scalar_deleting_dtor
