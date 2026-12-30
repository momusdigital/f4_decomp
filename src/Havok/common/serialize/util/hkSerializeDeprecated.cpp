// Functions of Havok/common/serialize/util/hkSerializeDeprecated in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x1417fad50  Havok/common/serialize/util/hkSerializeDeprecated.cpp:77
namespace ns_hkSerializeDeprecated_isEnabled {
// src: PC_PDB_2019 (hkSerializeDeprecated), 16 bytes
class hkSerializeDeprecated {
public:
    virtual bool isEnabled() const;
};

// Deprecated serialization is off.
// src: PC_PDB_2019 0x1417fad50
bool hkSerializeDeprecated::isEnabled() const
{
    return false;
}
}   // namespace ns_hkSerializeDeprecated_isEnabled

// @f4 0x1417fad60  Havok/common/serialize/util/hkSerializeDeprecated.cpp:22
namespace ns_hkSerializeDeprecated_saveXmlPackfile {
extern uint8_t str_XML_packfile_support_is_not_linked_Perha;

void hkStringPtr_operator_assign_char(void* context, uint8_t* data);

struct State
{
    uint32_t status;
    uint32_t unk04;
};

uint32_t* hkSerializeDeprecated_saveXmlPackfile(void* unused1, uint32_t* result, void* object,
                        void* klass, void* writer, void* options,
                        void* userListener, State* errorOut)
{
    if (errorOut != 0 && errorOut->status == 0)
    {
        errorOut->status = 7;
        hkStringPtr_operator_assign_char(errorOut + 1, &str_XML_packfile_support_is_not_linked_Perha);
        *result = 1;
        return result;
    }
    *result = 1;
    return result;
}
}   // namespace ns_hkSerializeDeprecated_saveXmlPackfile

// @f4 0x1417fadc0  Havok/common/serialize/util/hkSerializeDeprecated.cpp:31
namespace ns_hkSerializeDeprecated_isLoadable {
namespace hkSerializeUtil {
struct FormatDetails {
    uint8_t m_data[40];
};
}

// src: PC_PDB_2019 (hkSerializeDeprecated), 16 bytes
class hkSerializeDeprecated {
public:
    virtual unsigned int isLoadable(const hkSerializeUtil::FormatDetails& details);
};

// Nothing in the deprecated format is loadable.
// src: PC_PDB_2019 0x1417fadc0
unsigned int hkSerializeDeprecated::isLoadable(const hkSerializeUtil::FormatDetails& details)
{
    return 0;
}
}   // namespace ns_hkSerializeDeprecated_isLoadable

// @f4 0x1417fadd0  Havok/common/serialize/util/hkSerializeDeprecated.cpp:36
namespace ns_hkSerializeDeprecated_loadOldPackfile {
class hkSerializeDeprecated;
struct ErrorDetails;

struct ErrorDetails
{
    int id; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

extern unsigned char missingFeatureError[];
void hkStringPtr_operator_assign_char(void*, void*, void*, ErrorDetails*);

int hkSerializeDeprecated_loadOldPackfile(hkSerializeDeprecated* apArg1, void* sr, void* details, ErrorDetails* errorOut)
{
    if (errorOut != 0)
    {
        if (errorOut->id == 0)
        {
            errorOut->id = 7;
            hkStringPtr_operator_assign_char(&errorOut->m8, missingFeatureError, details, errorOut);
        }
    }
    return 0;
}
}   // namespace ns_hkSerializeDeprecated_loadOldPackfile

// @f4 0x1417fae10  Havok/common/serialize/util/hkSerializeDeprecated.cpp:45
namespace ns_hkSerializeDeprecated_loadOldPackfileOnHeap {
class hkSerializeDeprecated;
struct ErrorDetails;

struct ErrorDetails
{
    int id; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

extern unsigned char missingFeatureError[];
void hkStringPtr_operator_assign_char(void*, void*, void*, ErrorDetails*);

int hkSerializeDeprecated_loadOldPackfileOnHeap(hkSerializeDeprecated* apArg1, void* sr, void* details, ErrorDetails* errorOut)
{
    if (errorOut != 0)
    {
        if (errorOut->id == 0)
        {
            errorOut->id = 7;
            hkStringPtr_operator_assign_char(&errorOut->m8, missingFeatureError, details, errorOut);
        }
    }
    return 0;
}
}   // namespace ns_hkSerializeDeprecated_loadOldPackfileOnHeap

// @f4 0x1417faf80  Havok/common/serialize/util/hkSerializeDeprecated.cpp:82
namespace ns_createInstance {
// src: PC_PDB_2019 0x1417faf80

// The deprecated-serializer singleton is not part of the shared headers, so the pieces this
// accessor needs are declared here.

// The serializer interface. Its use counter and the flag that says the counter is maintained
// atomically share one word at 0x08: the count in the low half, the flag in the high half.
class hkSerializeDeprecated
{
public:
    hkSerializeDeprecated()
        : m_refCountAndFlags(0xffff0001)
    {
    }

    virtual ~hkSerializeDeprecated();
    virtual void unused();

    union
    {
        long m_refCountAndFlags;              // 0x08
        struct
        {
            unsigned short m_refCount;
            unsigned short m_flags;
        };
    };
};

// The singleton object, the guard that says it has been constructed, and its destructor.
extern hkSerializeDeprecated s_instance_hkSerializeDeprecated;
extern unsigned int S1_hkSerializeDeprecated;
void atexit_createInstance_s_instance();

// Hands out the one serializer object, constructing it on first use and counting the use.
hkSerializeDeprecated* createInstance()
{
    if (!(S1_hkSerializeDeprecated & 1))
    {
        S1_hkSerializeDeprecated |= 1;
        new (&s_instance_hkSerializeDeprecated) hkSerializeDeprecated;
        atexit(atexit_createInstance_s_instance);
    }
    if (s_instance_hkSerializeDeprecated.m_flags)
    {
        long old;
        do
        {
            old = s_instance_hkSerializeDeprecated.m_refCountAndFlags;
        } while (_InterlockedCompareExchange(&s_instance_hkSerializeDeprecated.m_refCountAndFlags,
                                              (((old + 1) ^ old) & 0xffff) ^ old, old) != old);
    }
    return &s_instance_hkSerializeDeprecated;
}
}   // namespace ns_createInstance

// @f4 0x1417fb040  Havok/common/serialize/util/hkSerializeDeprecated.h:31
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkSerializeDeprecated_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1417fb090
namespace ns_hkSerializeDeprecated_scalar_deleting_dtor {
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
}   // namespace ns_hkSerializeDeprecated_scalar_deleting_dtor

// @f4 0x142ae1e80  Havok/common/serialize/util/hkSerializeDeprecated.cpp:88
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkSerializeDeprecated_m_next;
    extern float hkSingletonRegisterhkSerializeDeprecated;
}

void init_hkSingletonRegisterhkSerializeDeprecated() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkSerializeDeprecated_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkSerializeDeprecated;
}

// @f4 0x142bfcaa0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkBaseObject_vftable;
extern void* s_instance_hkSerializeDeprecated;

void atexit_createInstance_s_instance()
{
    s_instance_hkSerializeDeprecated = &hkBaseObject_vftable;
}
