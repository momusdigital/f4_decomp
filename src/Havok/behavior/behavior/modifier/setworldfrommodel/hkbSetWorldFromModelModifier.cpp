// Functions of Havok/behavior/behavior/modifier/setworldfrommodel/hkbSetWorldFromModelModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ef5d20  Havok/behavior/behavior/modifier/setworldfrommodel/hkbSetWorldFromModelModifier.cpp:19
namespace ns_hkbSetWorldFromModelModifier_ctor {
class hkbNode_ctor_hkbNodeType_ {
public:
    explicit hkbNode_ctor_hkbNodeType_(int nodeType) throw();
    virtual void Update();
private:
    unsigned char nodeState[0x48];
};




extern const hkVector4f g_vectorfConstants_32_m128_f32_0;     // g_vectorfConstants[HK_QUADREAL_0001]
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;     // g_vectorfConstants[HK_QUADREAL_0]

// src: RTTI.
class hkbModifier : public hkbNode_ctor_hkbNodeType_ {
public:
    hkbModifier() throw() : hkbNode_ctor_hkbNodeType_(0x58), enabled(true) {}
    virtual void Update();
protected:
    hkBool enabled;               // 0x50
    char pad51[15];
};

// src: RTTI.
class hkbSetWorldFromModelModifier : public hkbModifier {
public:
    hkbSetWorldFromModelModifier() throw();
    virtual void Update();
private:
    hkVector4f m_translation;       // 0x60
    hkQuaternionf m_rotation;       // 0x70
    hkBool m_setTranslation;        // 0x80
    hkBool m_setRotation;           // 0x81
};

// src: PC_PDB_2019 0x141ef5d20
hkbSetWorldFromModelModifier::hkbSetWorldFromModelModifier() throw()
{
    m_translation = g_vectorfConstants_2_m128_f32_0;
    m_rotation.m_vec = g_vectorfConstants_32_m128_f32_0;
    m_setTranslation = true;
    m_setRotation = true;
}
}   // namespace ns_hkbSetWorldFromModelModifier_ctor

// @f4 0x141ef5d70  Havok/behavior/behavior/modifier/setworldfrommodel/hkbSetWorldFromModelModifier.cpp:24
namespace ns_hkbSetWorldFromModelModifier_ctor_2 {
struct hkbSetWorldFromModelModifier;
struct Object2;

struct hkbSetWorldFromModelModifier
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
};

extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbSetWorldFromModelModifier_vftable[];
void hkString_memCpy(void*, void*, int);
void hkbNode_ctor(void*, void*);

void* hkbSetWorldFromModelModifier_ctor(Object2* apArg1, hkbSetWorldFromModelModifier* that)
{
    hkbNode_ctor(apArg1, that);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m50 = that->m50;
    apArg1->m0 = hkbSetWorldFromModelModifier_vftable;
    hkString_memCpy(&apArg1->m60, &that->m60, 0x22);
    return apArg1;
}
}   // namespace ns_hkbSetWorldFromModelModifier_ctor_2

// @f4 0x141ef5dd0  Havok/behavior/behavior/modifier/setworldfrommodel/hkbSetWorldFromModelModifier.cpp:38
namespace ns_hkbSetWorldFromModelModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbSetWorldFromModelModifier_ctor(uint64_t, uint64_t);

void hkbSetWorldFromModelModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x90));
  if (value1 == 0) {
    return;
  }
  hkbSetWorldFromModelModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbSetWorldFromModelModifier_cloneNode

// @f4 0x141ef5e20  Havok/behavior/behavior/modifier/setworldfrommodel/hkbSetWorldFromModelModifier.cpp:43
namespace ns_hkbSetWorldFromModelModifier_modify {
struct hkbSetWorldFromModelModifier
{
    char pad00[0x60];
    __m128 unk60;
    __m128 unk70;
    uint8_t flag80;
    uint8_t flag81;
};

struct Target
{
    char pad00[0x14];
    int16_t offset;
};

void hkbSetWorldFromModelModifier_modify(hkbSetWorldFromModelModifier* obj, void* context, Target** inOut)
{
    if (obj->flag80 != 0)
    {
        Target* target = *inOut;
        __m128 value = obj->unk60;
        *(__m128*)((uint8_t*)target + target->offset) = value;
    }

    if (obj->flag81 != 0)
    {
        Target* target = *inOut;
        __m128 value = obj->unk70;
        *(__m128*)((uint8_t*)target + target->offset + 0x10) = value;
    }
}
}   // namespace ns_hkbSetWorldFromModelModifier_modify

// @f4 0x141ef5e60  Havok/behavior/behavior/modifier/setworldfrommodel/hkbSetWorldFromModelModifier.cpp:56
namespace ns_hkbSetWorldFromModelModifier_predictiveModify {
struct hkbSetWorldFromModelModifier;

struct hkbSetWorldFromModelModifier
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


void hkbSetWorldFromModelModifier_predictiveModify(hkbSetWorldFromModelModifier* apArg1)
{
    apArg1->vf23();
}
}   // namespace ns_hkbSetWorldFromModelModifier_predictiveModify

// @f4 0x141ef5e70  Havok/behavior/behavior/modifier/setworldfrommodel/hkbSetWorldFromModelModifier.cpp:30
// src: PC_PDB_2019 0x141ef5e70


// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_SET_WORLD_FROM_MODEL = 0x58
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

protected:
    char m_reserved[0x3B];
    unsigned char m_nodeType;   // +0x43
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbSetWorldFromModelModifier : public hkbModifier
{
public:
    hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

private:
    char m_reserved[8];                 // 0x58
    float m_translation[4];             // 0x60
    float m_rotation[4];                // 0x70
    bool m_setTranslation;              // 0x80
    bool m_setRotation;                 // 0x81
};

hkbSetWorldFromModelModifier::hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    // A loaded modifier has to be tagged with its type again.
    if (flag.m_finishing)
    {
        m_nodeType = HKB_NODE_TYPE_SET_WORLD_FROM_MODEL;
    }
}

// @f4 0x141ef5eb0  Havok/behavior/behavior/modifier/setworldfrommodel/hkbSetWorldFromModelModifier.h:21
namespace ns_hkbSetWorldFromModelModifier_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkbSetWorldFromModelModifier : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141ef5eb0 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkbSetWorldFromModelModifier::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbSetWorldFromModelModifier_operator_new

// @f4 0x141ef5ee0  Havok/behavior/behavior/modifier/setworldfrommodel/hkbSetWorldFromModelModifier.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbSetWorldFromModelModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef5f30
namespace ns_hkbSetWorldFromModelModifier_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbSetWorldFromModelModifier_scalar_deleting_dtor
