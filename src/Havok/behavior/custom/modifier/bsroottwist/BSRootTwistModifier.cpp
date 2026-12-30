// Functions of Havok/behavior/custom/modifier/bsroottwist/BSRootTwistModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f75420  Havok/behavior/custom/modifier/bsroottwist/BSRootTwistModifier.cpp:25
namespace ns_BSRootTwistModifier_ctor {
// src: PC_PDB_2019 0x141f75420 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

extern char BSRootTwistModifier_vftable[];

extern __m128 g_vectorfConstants_3_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
void* hkbNode_ctor_hkbNodeType(void* self, hkbNodeType);

class BSRootTwistModifier
{
public:
    BSRootTwistModifier();

    uint8_t base00[0x50];   // hkbNode (constructor 0x1418bb520)
    uint8_t m_enable_m_bool;   // 50
    uint8_t pad51[0x7];
    float m_rootTwistAngle;   // 58
    struct { uint8_t unk00; uint8_t pad01[0x3]; } m_twistType;   // 5C hkEnum<enum BSRootTwistModifier::SetTwistMethod,signed char>
    struct { __m128 unk00; __m128 unk10; __m128 unk20; } m_calculatedRotation;   // 60 hkQsTransformf
};

BSRootTwistModifier::BSRootTwistModifier()
{
    hkbNode_ctor_hkbNodeType(this, (hkbNodeType)0x79);
    m_enable_m_bool = (uint8_t)0x1;
    m_rootTwistAngle = 0.0f;
    ((void**)this)[0] = BSRootTwistModifier_vftable;
    m_twistType.unk00 = 0;
    m_calculatedRotation.unk00 = _mm_setzero_ps();
    m_calculatedRotation.unk10 = g_vectorfConstants_32_m128_f32_0;
    m_calculatedRotation.unk20 = g_vectorfConstants_3_m128_f32_0;
}
}   // namespace ns_BSRootTwistModifier_ctor

// @f4 0x141f75480  Havok/behavior/custom/modifier/bsroottwist/BSRootTwistModifier.cpp:33
// src: PC_PDB_2019 0x141f75480

extern const __m128 g_vectorfConstants_32_m128_f32_0;
extern const __m128 g_vectorfConstants_3_m128_f32_0;


class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    uint8_t unk08[0x43 - 0x08];
    uint8_t m_type;
    uint8_t unk44[0x58 - 0x44];
};


class BSRootTwistModifier : public hkbNode {
public:
    BSRootTwistModifier(hkFinishLoadedObjectFlag aFlag);
    virtual ~BSRootTwistModifier();

    float m_rootTwistAngle;
    signed char m_twistType;
    hkQsTransformf m_calculatedRotation;
};

// Rebuilds the runtime state of a loaded modifier: the twist starts at identity.
BSRootTwistModifier::BSRootTwistModifier(hkFinishLoadedObjectFlag aFlag) : hkbNode(aFlag)
{
    m_calculatedRotation.setIdentity();
    if (aFlag.m_finishing)
        m_type = 0x79;
}

// @f4 0x141f754e0  Havok/behavior/custom/modifier/bsroottwist/BSRootTwistModifier.cpp:53
namespace ns_BSRootTwistModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSRootTwistModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x90);
    return mem ? BSRootTwistModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSRootTwistModifier_cloneNode

// @f4 0x141f759a0  Havok/behavior/custom/modifier/bsroottwist/BSRootTwistModifier.cpp:101
struct Object;

struct Object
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


void BSRootTwistModifier_predictiveModify(Object* apArg1)
{
    apArg1->vf23();
}

// @f4 0x141f759b0  Havok/behavior/custom/modifier/bsroottwist/BSRootTwistModifier.cpp:47
namespace ns_BSRootTwistModifier_ctor_2 {
void hkbNode_ctor(void* self, const void* source);

extern const uint8_t hkbModifier_vftable[8];
extern const uint8_t BSRootTwistModifier_vftable[8];
extern const __m128 g_vectorfConstants_32_m128_f32_0;
extern const __m128 g_vectorfConstants_3_m128_f32_0;

class hkbModifier {
public:
	void* vtable;
	uint8_t data[72];
	uint8_t m_enable_m_bool;
	uint8_t pad51[7];
	hkbModifier(const hkbModifier& other);
};

inline hkbModifier::hkbModifier(const hkbModifier& other)
{
	hkbNode_ctor(this, &other);
	vtable = (void*)hkbModifier_vftable;
	m_enable_m_bool = other.m_enable_m_bool;
	vtable = (void*)BSRootTwistModifier_vftable;
}

class BSRootTwistModifier : public hkbModifier {
public:
	BSRootTwistModifier(const BSRootTwistModifier& arCopy);
	float m_rootTwistAngle;
	int8_t m_twistType;
	uint8_t pad5D[3];
	__m128 m_calculatedRotation[3];
};

// src: PC_PDB_2019 0x141f759b0
BSRootTwistModifier::BSRootTwistModifier(const BSRootTwistModifier& arCopy)
	: hkbModifier((const hkbModifier&)arCopy)
{
	m_rootTwistAngle = arCopy.m_rootTwistAngle;
	m_twistType = arCopy.m_twistType;
	m_calculatedRotation[0] = _mm_setzero_ps();
	m_calculatedRotation[1] = g_vectorfConstants_32_m128_f32_0;
	m_calculatedRotation[2] = g_vectorfConstants_3_m128_f32_0;
}
}   // namespace ns_BSRootTwistModifier_ctor_2

// @f4 0x141f75a50  Havok/behavior/custom/modifier/bsroottwist/BSRootTwistModifier.h:29
namespace ns_BSRootTwistModifier_operator_new {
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
void* BSRootTwistModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSRootTwistModifier_operator_new

// @f4 0x141f75a80  Havok/behavior/custom/modifier/bsroottwist/BSRootTwistModifier.h:29
namespace ns_BSRootTwistModifier_operator_delete {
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
void BSRootTwistModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSRootTwistModifier_operator_delete

// @f4 0x141f75ae0
namespace ns_BSRootTwistModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSRootTwistModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSRootTwistModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 144 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSRootTwistModifier_scalar_deleting_dtor
