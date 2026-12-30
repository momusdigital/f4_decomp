// Functions of Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkRefObj.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "havok_base.h"
#include "types/hkLocalFrame.h"
#include "hkbContext.h"
#include "types/hkbHandle.h"
#include "enums/hkbNodeType.h"

// @f4 0x141ed2ad0  Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier.cpp:22
namespace ns_hkbEvaluateHandleModifier_ctor {
struct hkbEvaluateHandleModifier;

struct hkbEvaluateHandleModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m_enable; // +0x50
    uint8_t pad51[0x7];
    hkbHandle* m_handle; // +0x58
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    unsigned char m_isValidOut; // +0x80
    uint8_t pad81[0x3];
    int m_extrapolationTimeStep; // +0x84
    int m_handleChangeSpeed; // +0x88
    unsigned char m_handleChangeMode; // +0x8c
    uint8_t pad8d[0x3];
    void* m90; // +0x90
    unsigned int m_oldHandle_m_memSizeAndRefCount; // +0x98
    uint8_t pad9c[0xc];
    hkReferencedObject* m_oldHandle_m_rigidBody; // +0xa8
};


extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern unsigned char hkbHandle_vftable[];
extern unsigned char hkbEvaluateHandleModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbEvaluateHandleModifier_ctor(hkbEvaluateHandleModifier* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, HKB_NODE_TYPE_EVALUATE_HANDLE_MODIFIER);
    apArg1->m_enable = 1;
    apArg1->m0 = hkbEvaluateHandleModifier_vftable;
    (&apArg1->m_handle)[0] = 0;
    apArg1->m60 = g_vectorfConstants_2_m128_f32_0;
    (&apArg1->m70)[0] = g_vectorfConstants_32_m128_f32_0;
    apArg1->m_isValidOut = 0;
    (&apArg1->m_extrapolationTimeStep)[0] = 0;
    apArg1->m_handleChangeSpeed = 0x3f800000;
    apArg1->m_handleChangeMode = 0;
    (&apArg1->m90)[0] = hkbHandle_vftable;
    apArg1->m_oldHandle_m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_oldHandle_m_rigidBody = 0;
    return apArg1;
}
}   // namespace ns_hkbEvaluateHandleModifier_ctor

// @f4 0x141ed2b60  Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier.cpp:33
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbEvaluateHandleModifier_ctor_2 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<bool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkBool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<signed char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };


class hkbCharacter;
// A handle to a point on a character or in the world.  src: PC_PDB_2019 (class name)
class hkbHandle : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkbHandle() {}
    hkLocalFrame* m_frame;       // +10
    hkRefPtr<hkReferencedObject> m_rigidBody;  // +18  name and type src: reasoned
    hkbCharacter* m_character;   // +20
    short m_animationBoneIndex;  // +28
};


// Computes the position and rotation of a handle.  src: PC_PDB_2019 (class name, field names and types of 0x141ed2b60)
class hkbEvaluateHandleModifier : public hkbModifier {
public:
    enum HandleChangeMode { HANDLE_CHANGE_MODE_ABRUPT = 0, HANDLE_CHANGE_MODE_CONSTANT_VELOCITY = 1 };

    // src: PC_PDB_2019 0x141ed2b60
    hkbEvaluateHandleModifier(const hkbEvaluateHandleModifier& mod);

    hkRefPtr<hkbHandle> m_handle;               // +58
    hkVector4f m_handlePositionOut;             // +60
    hkQuaternionf m_handleRotationOut;          // +70
    hkBool m_isValidOut;                        // +80
    float m_extrapolationTimeStep;              // +84
    float m_handleChangeSpeed;                  // +88
    hkEnum<HandleChangeMode, signed char> m_handleChangeMode;  // +8C
    hkbHandle m_oldHandle;                      // +90
    hkVector4f m_oldHandlePosition;             // +C0
    hkQuaternionf m_oldHandleRotation;          // +D0
    float m_timeSinceLastModify;                // +E0
    hkBool m_smoothlyChangingHandles;           // +E4
};

// src: PC_PDB_2019 0x141ed2b60
hkbEvaluateHandleModifier::hkbEvaluateHandleModifier(const hkbEvaluateHandleModifier& mod) :
    hkbModifier(mod), m_handlePositionOut(mod.m_handlePositionOut), m_handleRotationOut(mod.m_handleRotationOut),
    m_isValidOut(false), m_extrapolationTimeStep(mod.m_extrapolationTimeStep), m_handleChangeSpeed(mod.m_handleChangeSpeed),
    m_handleChangeMode(mod.m_handleChangeMode)
{
}
}   // namespace ns_hkbEvaluateHandleModifier_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed2cf0  Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier.cpp:52
namespace ns_hkbEvaluateHandleModifier_activate {
extern const hkVector4f g_vectorfConstants_32_m128_f32_0;

class hkbContext;
class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject {
public:
  __forceinline void clear() {
    m_frame = 0;
    m_rigidBody = 0;
    m_character = 0;
    m_animationBoneIndex = -1;
  }
  const hkLocalFrame *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
};

class hkbEvaluateHandleModifier {
public:
  virtual void activate(const hkbContext &context);

private:
  char m_pad0[0x58];
  hkVector4f m_handlePositionOut;
  hkVector4f m_handleRotationOut;
  hkBool m_isValidOut;
  char m_pad1[0x90 - 0x81];
  hkbHandle m_oldHandle;
  char m_pad2[0xe0 - 0xc0];
  float m_timeSinceLastModify;
  hkBool m_smoothlyChangingHandles;
};

// src: PC_PDB_2019 0x141ed2cf0
void hkbEvaluateHandleModifier::activate(const hkbContext &context) {
  m_handlePositionOut.setZero();
  m_handleRotationOut = g_vectorfConstants_32_m128_f32_0;
  m_isValidOut = false;
  m_oldHandle.clear();
  m_smoothlyChangingHandles = false;
  m_timeSinceLastModify = 0.0f;
}
}   // namespace ns_hkbEvaluateHandleModifier_activate

// @f4 0x141ed2da0  Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier.cpp:198
namespace ns_hkbEvaluateHandleModifier_update {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class hkbEvaluateHandleModifier
{
public:
    uint8_t unknown008[0xd8];
    float m_timeSinceLastModify;
    virtual void update(const hkbContext& context, float seconds);
};

void hkbEvaluateHandleModifier_update(hkbEvaluateHandleModifier* object, const hkbContext& context, float timestep)
{
    object->m_timeSinceLastModify += timestep;
}
}   // namespace ns_hkbEvaluateHandleModifier_update

// @f4 0x141ed2dc0  Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier.cpp:63
namespace ns_hkbEvaluateHandleModifier_deactivate {
// src: PC_PDB_2019 0x141ed2dc0

struct hkbClipTrigger {
    uint8_t unk00[0x58];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_hkbEvaluateHandleModifier_deactivate

// @f4 0x141ed2e30  Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier.cpp:69
namespace ns_hkbEvaluateHandleModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbEvaluateHandleModifier_ctor_2(uint64_t, uint64_t);

void hkbEvaluateHandleModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xf0));
  if (value1 == 0) {
    return;
  }
  hkbEvaluateHandleModifier_ctor_2((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbEvaluateHandleModifier_cloneNode

// @f4 0x141ed3430  Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier.cpp:39
namespace ns_hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ed3430



class hkReferencedObject : public hkBaseObject
{
public:
    short m_referenceCount;
    unsigned short m_memSizeAndFlags;

    hkReferencedObject(hkFinishLoadedObjectFlag)
    {
        m_memSizeAndFlags = 0xffff;
        m_referenceCount = 1;
    }
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;
    hkRefPtr(hkFinishLoadedObjectFlag) {}
};

class hkpRigidBody;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    hkRefPtr<hkLocalFrame> m_frame;
    hkpRigidBody* m_rigidBody;
    hkbCharacter* m_character;
    int m_animationBoneIndex;

    hkbHandle(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
        , m_frame(flag)
    {
    }
};

class hkbBindable : public hkReferencedObject
{
public:
    unsigned char m_bindablePad[0x30];

    hkbBindable(hkFinishLoadedObjectFlag flag);
};

class hkbNode : public hkbBindable
{
public:
    unsigned char m_nodePad[0x03];
    unsigned char m_type;
    unsigned char m_nodeTail[0x04];

    hkbNode(hkFinishLoadedObjectFlag flag);
};

class hkbModifier : public hkbNode
{
public:
    unsigned char m_modifierPad[0x10];

    hkbModifier(hkFinishLoadedObjectFlag flag)
        : hkbNode(flag)
    {}
};

class hkbEvaluateHandleModifier : public hkbModifier
{
public:
    hkRefPtr<hkbHandle> m_handle;
    unsigned char m_midPad[0x30];
    hkbHandle m_oldHandle;
    unsigned char m_tail[0x30];

    hkbEvaluateHandleModifier(hkFinishLoadedObjectFlag flag);
};

hkbEvaluateHandleModifier::hkbEvaluateHandleModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
    , m_handle(flag)
    , m_oldHandle(flag)
{
    m_oldHandle.m_rigidBody = nullptr;
    if (flag.m_finishing)
    {
        m_type = 0x5d;
    }
}
}   // namespace ns_hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ed34d0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbHandle_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbHandle_dtor

// @f4 0x141ed3530  Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier.h:26
namespace ns_hkbEvaluateHandleModifier_operator_new {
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

void hkbEvaluateHandleModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbEvaluateHandleModifier_operator_new

// @f4 0x141ed3560  Havok/behavior/behavior/modifier/evaluatehandle/hkbEvaluateHandleModifier.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbEvaluateHandleModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ed35b0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbHandle_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ed35b0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbHandle_operator_assign

// @f4 0x141ed3670
namespace ns_hkbEvaluateHandleModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbEvaluateHandleModifier_dtor(void* self);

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
    hkbEvaluateHandleModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbEvaluateHandleModifier_scalar_deleting_dtor
