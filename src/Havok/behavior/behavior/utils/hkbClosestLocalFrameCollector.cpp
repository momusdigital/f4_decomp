// Functions of Havok/behavior/behavior/utils/hkbClosestLocalFrameCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "types/hkLocalFrameCollector.h"

// @f4 0x1419f7220  Havok/behavior/behavior/utils/hkbClosestLocalFrameCollector.cpp:17
namespace ns_hkbClosestLocalFrameCollector_ctor {
extern unsigned char hkbClosestLocalFrameCollector_vftable[];
extern unsigned char hkbHandle_vftable[];

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

static __forceinline void HkAssignZero(void*& ref)
{
    if (ref != 0)
    {
        HkRemoveReference(ref);
    }
    (&ref)[0] = 0;
}

class hkLocalFrame;
class hkReferencedObject;
class hkbCharacter;
class hkLocalFrameGroup;
struct hkbClosestLocalFrameCollector
{
    void* m0;
    unsigned int m_memSizeAndRefCount;
    uint8_t padc[0x4];
    void* m10;
    unsigned int m_handle_m_memSizeAndRefCount;
    uint8_t pad1c[0x4];
    void* m_handle_m_frame;
    void* m_handle_m_rigidBody;
    void* m_handle_m_character;
    short m_handle_m_animationBoneIndex;
    uint8_t pad3a[0x6];
    unsigned int m_closestDist;
    uint8_t pad44[0x4];
    void* m48;
    unsigned int m_defaultHandle_m_memSizeAndRefCount;
    uint8_t pad54[0x4];
    void* m_defaultHandle_m_frame;
    void* m_defaultHandle_m_rigidBody;
    void* m_defaultHandle_m_character;
    short m_defaultHandle_m_animationBoneIndex;
    uint8_t pad72[0x6];
    unsigned int m_minDistance;
    uint8_t pad7c[0x4];
    const char* m_localFrameName;
    void* m_group;
};

hkbClosestLocalFrameCollector* hkbClosestLocalFrameCollector_ctor(hkbClosestLocalFrameCollector* collector, const char* localFrameName)
{
    collector->m_memSizeAndRefCount = 0xffff0001;
    void* zero = 0;
    (&collector->m0)[0] = hkbClosestLocalFrameCollector_vftable;
    collector->m_handle_m_memSizeAndRefCount = 0xffff0001;
    collector->m10 = hkbHandle_vftable;
    (&collector->m_handle_m_rigidBody)[0] = zero;
    collector->m_closestDist = 0x7f7fffee;
    collector->m_defaultHandle_m_memSizeAndRefCount = 0xffff0001;
    collector->m48 = hkbHandle_vftable;
    (&collector->m_defaultHandle_m_rigidBody)[0] = zero;
    collector->m_minDistance = 0;
    (&collector->m_localFrameName)[0] = localFrameName;
    (&collector->m_group)[0] = zero;
    (&collector->m_handle_m_frame)[0] = zero;
    HkAssignZero(collector->m_handle_m_rigidBody);
    collector->m_handle_m_character = zero;
    collector->m_handle_m_animationBoneIndex = -1;
    collector->m_defaultHandle_m_frame = zero;
    HkAssignZero(collector->m_defaultHandle_m_rigidBody);
    collector->m_defaultHandle_m_character = zero;
    collector->m_defaultHandle_m_animationBoneIndex = -1;
    return collector;
}
}   // namespace ns_hkbClosestLocalFrameCollector_ctor

// @f4 0x1419f7340  Havok/behavior/behavior/utils/hkbClosestLocalFrameCollector.cpp:23
namespace ns_hkbClosestLocalFrameCollector_addFrame {
// src: PC_PDB_2019 0x1419f7340
// Havok/Behavior/Behavior/Utils/hkbClosestLocalFrameCollector.cpp

class hkLocalFrameGroup;
class hkbCharacter;

class hkLocalFrame : public hkReferencedObject
{
public:
    virtual void getLocalTransform(hkTransform& transform) const = 0;
    virtual void setLocalTransform(const hkTransform& transform) = 0;
    virtual void getLocalPosition(hkVector4& position) const = 0;
    virtual void getNearbyFrames(const hkVector4& target, hkReal maxDistance, hkLocalFrameCollector& collector) const = 0;
    virtual const char* getName() const = 0;
    virtual const hkLocalFrame* getParentFrame() const = 0;
    virtual void setParentFrame(const hkLocalFrame* parentFrame) = 0;
    virtual int getNumChildFrames() const = 0;
    virtual hkLocalFrame* getChildFrame(int i) const = 0;
    virtual const hkLocalFrameGroup* getGroup() const = 0;
    virtual void setGroup(const hkLocalFrameGroup* localFrameGroup) = 0;
};


class hkbHandle : public hkReferencedObject
{
public:
    const hkLocalFrame* m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter* m_character;
    hkInt16 m_animationBoneIndex;

    __forceinline hkbHandle& operator=(const hkbHandle& other)
    {
        m_frame = other.m_frame;
        m_rigidBody = other.m_rigidBody;
        m_character = other.m_character;
        m_animationBoneIndex = other.m_animationBoneIndex;
        return *this;
    }
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector
{
public:
    virtual void addFrame(const hkLocalFrame* frame, hkReal distance);

    hkbHandle m_handle;
    hkReal m_closestDist;
    hkbHandle m_defaultHandle;
    hkReal m_minDistance;
    const char* m_localFrameName;
    const hkLocalFrameGroup* m_group;
};

void hkbClosestLocalFrameCollector::addFrame(const hkLocalFrame* frame, hkReal distance)
{
    const char* name = frame->getName();

    // An empty name or "*" accepts every frame; a leading or trailing '*' matches a suffix or a prefix.
    if (m_localFrameName && m_localFrameName[0] && !(m_localFrameName[0] == '*' && m_localFrameName[1] == 0))
    {
        if (!name)
            return;

        int len = hkString::strLen(m_localFrameName);
        int result;
        if (m_localFrameName[0] == '*' || m_localFrameName[len - 1] == '*')
        {
            int nameLen = hkString::strLen(name);
            if (nameLen < len - 1)
                return;

            if (m_localFrameName[0] == '*')
                result = hkString::strCmp(name + (nameLen - len + 1), m_localFrameName + 1);
            else
                result = hkString::strNcmp(name, m_localFrameName, len - 1);
        }
        else
        {
            result = hkString::strCmp(m_localFrameName, name);
        }
        if (result != 0)
            return;
    }

    if (m_group && m_group != frame->getGroup())
        return;

    if (distance >= m_closestDist)
        return;

    if (distance >= m_minDistance)
    {
        m_handle = m_defaultHandle;
        m_handle.m_frame = frame;
        m_closestDist = distance;
    }
}
}   // namespace ns_hkbClosestLocalFrameCollector_addFrame

// @f4 0x1419f7500  Havok/behavior/behavior/utils/hkbClosestLocalFrameCollector.cpp:102
namespace ns_hkbClosestLocalFrameCollector_setRigidBody {
struct hkbClosestLocalFrameCollector;

class hkLocalFrame;
class hkReferencedObject;
class hkbCharacter;
struct hkbClosestLocalFrameCollector
{
    int8_t pad0[88];
    hkLocalFrame* m_defaultHandle_m_frame; // +0x58
    void* m_defaultHandle_m_rigidBody; // +0x60
    hkbCharacter* m_defaultHandle_m_character; // +0x68
    int16_t m_defaultHandle_m_animationBoneIndex; // +0x70
    void setRigidBody(void* __restrict apArg2);
};


static inline void HkAddReference(void* p)
{
    HkReferencedObject* o;
    o = (HkReferencedObject*)p;
    if (((o->m8 >> 16u) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 4294901760) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        uint32_t oldVal, newVal;
        long* word = (long*)&o->m8;
        do
        {
            oldVal = *word;
            newVal = (4294901760 & oldVal) | ((oldVal - 0x1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((0xffff & newVal) == 0)
        {
            o->vf3();
        }
    }
}

void hkbClosestLocalFrameCollector::setRigidBody(void* __restrict rigidBody)
{
    m_defaultHandle_m_frame = 0;
    if ((&m_defaultHandle_m_rigidBody)[0])
    {
        HkRemoveReference((m_defaultHandle_m_rigidBody));
    }
    m_defaultHandle_m_rigidBody = 0;
    m_defaultHandle_m_character = 0;
    m_defaultHandle_m_animationBoneIndex = 0xffffu;
    if (rigidBody != nullptr)
    {
        HkAddReference(rigidBody);
    }
    if ((&m_defaultHandle_m_rigidBody)[0] != 0)
    {
        HkRemoveReference(((&m_defaultHandle_m_rigidBody)[0]));
    }
    m_defaultHandle_m_rigidBody = rigidBody;
}
}   // namespace ns_hkbClosestLocalFrameCollector_setRigidBody

// @f4 0x1419f75f0  Havok/behavior/behavior/utils/hkbClosestLocalFrameCollector.cpp:108
namespace ns_hkbClosestLocalFrameCollector_setCharacterAndBone {
struct hkbClosestLocalFrameCollector;

class hkLocalFrame;
class hkReferencedObject;
class hkbCharacter;
struct hkbClosestLocalFrameCollector
{
    uint8_t pad0[0x58];
    hkLocalFrame* m_defaultHandle_m_frame; // +0x58
    hkReferencedObject* m_defaultHandle_m_rigidBody; // +0x60
    void* m_defaultHandle_m_character; // +0x68
    uint16_t m_defaultHandle_m_animationBoneIndex; // +0x70
    void setCharacterAndBone(hkbCharacter* apArg2, short apArg3);
};


static inline void HkRemoveReference(void* __restrict p)
{
    HkReferencedObject* o;
    o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        unsigned long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff0000 & oldVal) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if (0 == (0xffff & newVal))
        {
            o->vf3();
        }
    }
}

void hkbClosestLocalFrameCollector::setCharacterAndBone(hkbCharacter* character, short animationBoneIndex)
{
    m_defaultHandle_m_frame = 0;
    if ((&m_defaultHandle_m_rigidBody)[0] != 0)
    {
        HkRemoveReference((((&m_defaultHandle_m_rigidBody)[0])));
    }
    (&m_defaultHandle_m_rigidBody)[0] = 0;
    (&m_defaultHandle_m_character)[0] = 0;
    m_defaultHandle_m_animationBoneIndex = animationBoneIndex;
    m_defaultHandle_m_character = character;
}
}   // namespace ns_hkbClosestLocalFrameCollector_setCharacterAndBone

// @f4 0x1419f7690  Havok/behavior/behavior/utils/hkbClosestLocalFrameCollector.cpp:115
// The collector stores its minimum-distance setting at offset 0x78.
struct hkbClosestLocalFrameCollector
{
    char reserved[120];
    float m_minDistance;
    void setMinimumDistance(float minDistance);
};

// src: PC_PDB_2019 0x1419f7690
// hkbClosestLocalFrameCollector::setMinimumDistance(float)
void hkbClosestLocalFrameCollector::setMinimumDistance(float minDistance)
{
    m_minDistance = minDistance;
}

// @f4 0x1419f76a0  Havok/behavior/behavior/utils/hkbClosestLocalFrameCollector.cpp:120
namespace ns_hkbClosestLocalFrameCollector_setGroup {
struct hkbClosestLocalFrameCollector;

class hkLocalFrameGroup;
struct hkbClosestLocalFrameCollector
{
    uint8_t pad0[0x88];
    void* m_group; // +0x88
    void setGroup(void* apArg2);
};


void hkbClosestLocalFrameCollector::setGroup(void* group)
{
    m_group = group;
}
}   // namespace ns_hkbClosestLocalFrameCollector_setGroup

// @f4 0x1419f76b0
namespace ns_hkLocalFrameCollector_ctor {
struct hkLocalFrameCollector;

struct hkLocalFrameCollector
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
};

extern unsigned char hkLocalFrameCollector_vftable[];

hkLocalFrameCollector* hkLocalFrameCollector_ctor(hkLocalFrameCollector* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkLocalFrameCollector_vftable;
    return apArg1;
}
}   // namespace ns_hkLocalFrameCollector_ctor

// @f4 0x1419f76d0  Havok/common/base/types/geometry/localframe/hkLocalFrame.h:95
namespace ns_hkLocalFrameCollector_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkLocalFrameCollector : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1419f76d0 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkLocalFrameCollector::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace ns_hkLocalFrameCollector_operator_delete

// @f4 0x1419f7720  Havok/behavior/behavior/utils/hkbClosestLocalFrameCollector.h:20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbClosestLocalFrameCollector_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419f7770
namespace ns_hkLocalFrameCollector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkLocalFrameCollector_scalar_deleting_dtor

// @f4 0x1419f77d0
namespace ns_hkbClosestLocalFrameCollector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbClosestLocalFrameCollector_dtor(void* self);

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
    hkbClosestLocalFrameCollector_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbClosestLocalFrameCollector_scalar_deleting_dtor
