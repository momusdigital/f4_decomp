// Functions of Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkbContext.h"

// @f4 0x141ecde70  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifier.cpp:24
namespace ns_hkbCombineTransformsModifier_ctor {

enum hkbNodeType
{
	HKB_NODE_TYPE_COMBINE_TRANSFORMS_MODIFIER = 0x43
};

class __declspec(novtable) hkbNode
{
public:
	hkbNode(hkbNodeType nodeType);
	virtual ~hkbNode();

	unsigned char pad08[0x50 - 8];
};

class __declspec(novtable) hkbModifier : public hkbNode
{
public:
	hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}

	hkBool m_enable;
	unsigned char pad51[0x58 - 0x51];
};


class hkQuaternionf
{
public:
	hkQuaternionf() {}
	hkQuaternionf(const hkVector4f& v) : m_vec(v) {}

	hkVector4f m_vec;
};

// Havok's vector constants (g_vectorfConstants entries, no symbols yet): zero, and (0, 0, 0, 1).
extern const hkVector4f g_vectorfConstants_2_m128_f32_0_global;
extern const hkVector4f g_vectorfConstants_32_m128_f32_0_global;

class hkbCombineTransformsModifier : public hkbModifier
{
public:
	hkbCombineTransformsModifier();

	hkVector4f m_translationOut;
	hkQuaternionf m_rotationOut;
	hkVector4f m_leftTranslation;
	hkQuaternionf m_leftRotation;
	hkVector4f m_rightTranslation;
	hkQuaternionf m_rightRotation;
	hkBool m_invertLeftTransform;
	hkBool m_invertRightTransform;
	hkBool m_invertResult;
};

// src: PC_PDB_2019 0x141ecde70
hkbCombineTransformsModifier::hkbCombineTransformsModifier() :
	hkbModifier(HKB_NODE_TYPE_COMBINE_TRANSFORMS_MODIFIER),
	m_translationOut(g_vectorfConstants_2_m128_f32_0_global),
	m_rotationOut(g_vectorfConstants_32_m128_f32_0_global),
	m_leftTranslation(g_vectorfConstants_2_m128_f32_0_global),
	m_leftRotation(g_vectorfConstants_32_m128_f32_0_global),
	m_rightTranslation(g_vectorfConstants_2_m128_f32_0_global),
	m_rightRotation(g_vectorfConstants_32_m128_f32_0_global),
	m_invertLeftTransform(false),
	m_invertRightTransform(false),
	m_invertResult(false)
{
}
}   // namespace ns_hkbCombineTransformsModifier_ctor

// @f4 0x141ecdf00  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifier.cpp:38
namespace ns_hkbCombineTransformsModifier_ctor_2 {
struct hkbCombineTransformsModifier;
struct Object2;

struct hkbCombineTransformsModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m_enable_m_bool; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char m_invertLeftTransform_m_bool; // +0xc0
    unsigned char m_invertRightTransform_m_bool; // +0xc1
    unsigned char m_invertResult_m_bool; // +0xc2
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char mc0; // +0xc0
    unsigned char mc1; // +0xc1
    unsigned char mc2; // +0xc2
};


extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbCombineTransformsModifier_vftable[];
void hkbNode_ctor(void*, void*);

void* hkbCombineTransformsModifier_ctor(hkbCombineTransformsModifier* apThis, Object2* mod)
{
    hkbNode_ctor(apThis, mod);
    apThis->m0 = hkbModifier_vftable;
    apThis->m_enable_m_bool = mod->m50;
    apThis->m0 = hkbCombineTransformsModifier_vftable;
    apThis->m60 = mod->m60;
    apThis->m70 = mod->m70;
    apThis->m80 = mod->m80;
    apThis->m90 = mod->m90;
    apThis->ma0 = mod->ma0;
    apThis->mb0 = mod->mb0;
    apThis->m_invertLeftTransform_m_bool = mod->mc0;
    apThis->m_invertRightTransform_m_bool = mod->mc1;
    apThis->m_invertResult_m_bool = mod->mc2;
    return apThis;
}
}   // namespace ns_hkbCombineTransformsModifier_ctor_2

// @f4 0x141ecdfc0  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifier.cpp:51
namespace ns_hkbCombineTransformsModifier_activate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


extern __m128 g_vectorfConstants_32_m128_f32_0;

struct hkbCombineTransformsModifier
{
    uint8_t unknown000[0x60];
    __m128 unknown060;
    __m128 unknown070;
};

void hkbCombineTransformsModifier_activate(hkbCombineTransformsModifier* object, const hkbContext& context)
{
    object->unknown060 = _mm_setzero_ps();
    object->unknown070 = g_vectorfConstants_32_m128_f32_0;
}
}   // namespace ns_hkbCombineTransformsModifier_activate

// @f4 0x141ecdfe0  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifier.cpp:58
namespace ns_hkbCombineTransformsModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbCombineTransformsModifier_ctor(uint64_t, uint64_t);

void hkbCombineTransformsModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  if (value1 == 0) {
    return;
  }
  hkbCombineTransformsModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbCombineTransformsModifier_cloneNode

// @f4 0x141ece030  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifier.cpp:63
void hkbCombineTransformsModifierUtils_modifyInternal();

void hkbCombineTransformsModifier_modify(void)
{
    hkbCombineTransformsModifierUtils_modifyInternal();
    return;
}

// @f4 0x141ece040  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifier.cpp:43
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbCombineTransformsModifier : public hkbModifier {
public:
  virtual ~hkbCombineTransformsModifier();
  hkbCombineTransformsModifier(hkFinishLoadedObjectFlag f);
};
hkbCombineTransformsModifier::hkbCombineTransformsModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x43;
}

// @f4 0x141ece080  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifier.h:25
namespace ns_hkbCombineTransformsModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbCombineTransformsModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbCombineTransformsModifier_operator_new

// @f4 0x141ece0b0  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifier.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCombineTransformsModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ece100
namespace ns_hkbCombineTransformsModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCombineTransformsModifier_scalar_deleting_dtor
