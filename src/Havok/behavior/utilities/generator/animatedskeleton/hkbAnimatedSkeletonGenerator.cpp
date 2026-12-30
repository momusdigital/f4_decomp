// Functions of Havok/behavior/utilities/generator/animatedskeleton/hkbAnimatedSkeletonGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "havok_base.h"
#include "hkbContext.h"

// @f4 0x141f42f20  Havok/behavior/utilities/generator/animatedskeleton/hkbAnimatedSkeletonGenerator.cpp:28
namespace ns_hkbAnimatedSkeletonGenerator_ctor_2 {

class hkbNode_ctor_
{
public:
    hkbNode_ctor_(const hkbNode_ctor_& other) throw();
    virtual void Update();

    uint8_t pad08[0x30 - 0x08];
    void* m_variableBindingSet;     // 0x30
    uint8_t pad38[0x50 - 0x38];
};

class hkbGeneratorPartitionInfo_ctor_
{
public:
    hkbGeneratorPartitionInfo_ctor_() throw();
    unsigned char info[0x28];
    void* m_partition78;    // 0x78
    unsigned char tail[0x8];
};

// src: RTTI.
class hkbGenerator : public hkbNode_ctor_
{
public:
    hkbGenerator(const hkbGenerator& other) throw() : hkbNode_ctor_(other) { m_partitionInfo.m_partition78 = 0; }
    virtual void Update();
public:
    hkbGeneratorPartitionInfo_ctor_ m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkbAnimatedSkeletonGenerator : public hkbGenerator
{
public:
    hkbAnimatedSkeletonGenerator(const hkbAnimatedSkeletonGenerator& gen) throw();
    virtual void Update();

    hkReferencedObject* m_animatedSkeleton;   // 0x88
};

// src: PC_PDB_2019 0x141f42f20
hkbAnimatedSkeletonGenerator::hkbAnimatedSkeletonGenerator(const hkbAnimatedSkeletonGenerator& gen) throw()
    : hkbGenerator(gen)
{
    if (gen.m_animatedSkeleton)
        gen.m_animatedSkeleton->addReference();
    m_animatedSkeleton = gen.m_animatedSkeleton;
}
}   // namespace ns_hkbAnimatedSkeletonGenerator_ctor_2

// @f4 0x141f42fc0  Havok/behavior/utilities/generator/animatedskeleton/hkbAnimatedSkeletonGenerator.cpp:41
// src: PC_PDB_2019 0x141f42fc0
// hkbAnimatedSkeletonGenerator::update

extern "C" DWORD hkMonitorStream_m_instance;
extern "C" const char str_Et[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_low;
    unsigned int m_pad;
};

struct TimerBuf
{
    char pad0[8];
    TimerEntry* m_cur;
    char pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuf* tls, const char* name)
{
    TimerEntry* cur = tls->m_cur;
    if (cur < tls->m_end)
    {
        cur->m_name = name;
        unsigned long long stamp = __rdtsc();
        cur->m_low = (unsigned int)stamp;
        tls->m_cur = cur + 1;
    }
}

class hkaAnimatedSkeleton;
struct hkbAnimatedSkeletonGenerator
{
    virtual void update(hkbContext const& context, float timestep);
    char pad[0x80];
    hkaAnimatedSkeleton* m_animatedSkeleton;
};
void hkbAnimatedSkeletonGenerator::update(hkbContext const& context, float timestep)
{
    (void)context; (void)timestep;
    TimerBuf* tls = (TimerBuf*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, "TthkbAnimatedSkeletonGenerator::update");
    void* skel = m_animatedSkeleton;
    typedef void (*VirtualFn)(void*, float);
    VirtualFn fn = ((VirtualFn*) * (void***)skel)[4];
    fn(skel, timestep);
    tls = (TimerBuf*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, str_Et);
}

// @f4 0x141f43060  Havok/behavior/utilities/generator/animatedskeleton/hkbAnimatedSkeletonGenerator.cpp:51
namespace ns_hkbAnimatedSkeletonGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbAnimatedSkeletonGenerator_ctor(uint64_t, uint64_t);

void hkbAnimatedSkeletonGenerator_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x90));
  if (value1 == 0) {
    return;
  }
  hkbAnimatedSkeletonGenerator_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbAnimatedSkeletonGenerator_cloneNode

// @f4 0x141f433d0  Havok/behavior/utilities/generator/animatedskeleton/hkbAnimatedSkeletonGenerator.cpp:97
namespace ns_hkbAnimatedSkeletonGenerator_setAnimatedSkeleton {
class hkaAnimatedSkeleton : public hkReferencedObject {};
class hkbAnimatedSkeletonGenerator {
public:
    void setAnimatedSkeleton(hkaAnimatedSkeleton* animatedSkeleton);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;   // 88
};

// src: PC_PDB_2019 0x141f433d0
void hkbAnimatedSkeletonGenerator::setAnimatedSkeleton(hkaAnimatedSkeleton* animatedSkeleton) {
    m_animatedSkeleton = animatedSkeleton;
}
}   // namespace ns_hkbAnimatedSkeletonGenerator_setAnimatedSkeleton

// @f4 0x141f43460  Havok/behavior/utilities/generator/animatedskeleton/hkbAnimatedSkeletonGenerator.cpp:33
namespace ns_hkbAnimatedSkeletonGenerator_ctor_hkFinishLoadedObjectFlag {

class hkbNode_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbNode_ctor_hkFinishLoadedObjectFlag_(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x50 - 8];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo() throw();
    unsigned char info[0x38];
};

// src: RTTI.
class hkbGenerator : public hkbNode_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) throw() : hkbNode_ctor_hkFinishLoadedObjectFlag_(flag) {}
    virtual void Update();
protected:
    hkbGeneratorPartitionInfo m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkaAnimatedSkeleton;
class hkbAnimatedSkeletonGenerator : public hkbGenerator
{
public:
    hkbAnimatedSkeletonGenerator(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
    hkaAnimatedSkeleton* m_animatedSkeleton;   // 0x88
};

// src: PC_PDB_2019 0x141f43460
hkbAnimatedSkeletonGenerator::hkbAnimatedSkeletonGenerator(hkFinishLoadedObjectFlag flag) throw()
    : hkbGenerator(flag), m_animatedSkeleton(0)
{
    if (flag.m_finishing)
        nodeState[0x3b] = 0xe;
}
}   // namespace ns_hkbAnimatedSkeletonGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f43500  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkaAnimatedSkeleton_dtor {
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
}   // namespace ns_hkRefPtr_hkaAnimatedSkeleton_dtor

// @f4 0x141f435c0  Havok/behavior/utilities/generator/animatedskeleton/hkbAnimatedSkeletonGenerator.h:27
namespace ns_hkbAnimatedSkeletonGenerator_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkbGenerator {
public:
    virtual ~hkbGenerator();
};
class hkbAnimatedSkeletonGenerator : public hkbGenerator {
public:
    static void* operator new(size_t nbytes);
};

// src: PC_PDB_2019 0x141f435c0 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkbAnimatedSkeletonGenerator::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbAnimatedSkeletonGenerator_operator_new

// @f4 0x141f435f0  Havok/behavior/utilities/generator/animatedskeleton/hkbAnimatedSkeletonGenerator.h:27
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbAnimatedSkeletonGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f43640  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkaAnimatedSkeleton_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f43640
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
}   // namespace ns_hkRefPtr_hkaAnimatedSkeleton_operator_assign

// @f4 0x141f436e0
namespace ns_hkbAnimatedSkeletonGenerator_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index



class __declspec(novtable) hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long* refAndSize = (long*)&m_referenceCount;
            long expected;
            long updated;
            do
            {
                expected = *refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(refAndSize, updated, expected) != expected);
            unsigned int count = updated & 0xffff;
            if (count == 0)
                deleteThisReferencedObject();
        }
    }

    short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

class hkaAnimatedSkeleton : public hkReferencedObject
{
public:
    char pad[0x10];
};


class __declspec(novtable) hkbGenerator : public hkReferencedObject
{
public:
    virtual ~hkbGenerator() throw();
    char pad[0x88 - 0x10];
};

class __declspec(novtable) hkbAnimatedSkeletonGenerator : public hkbGenerator
{
public:
    virtual ~hkbAnimatedSkeletonGenerator() throw() {}

    static void operator delete(void* p)
    {
        hkReferencedObject* obj = (hkReferencedObject*)p;
        unsigned short flags = obj->m_memSizeAndFlags;
        int size = (flags == 0xffff) ? 0x90 : flags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbAnimatedSkeletonGenerator_scalar_deleting_dtor(uint32_t flags);

    hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;   // 0x88
};

void* hkbAnimatedSkeletonGenerator::hkbAnimatedSkeletonGenerator_scalar_deleting_dtor(uint32_t flags)
{
    this->hkbAnimatedSkeletonGenerator::~hkbAnimatedSkeletonGenerator();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkbAnimatedSkeletonGenerator_scalar_deleting_dtor
