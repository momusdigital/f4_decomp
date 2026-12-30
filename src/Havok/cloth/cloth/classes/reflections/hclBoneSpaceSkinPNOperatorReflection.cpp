// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141df78a0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclBoneSpaceSkinPNOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclBoneSpaceSkinPNOperator;

struct hclBoneSpaceSkinPNOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceSkinPNOperator(hclBoneSpaceSkinPNOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceSkinPNOperator

// @f4 0x141df78e0  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinOperator.h:92
namespace ns_hclBoneSpaceSkinOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclBoneSpaceSkinOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (0).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct hkStringPtr {
    hkStringPtr() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* m_stringAndFlag;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    hkStringPtr   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinOperator : public hclOperator {
public:
    hclBoneSpaceSkinOperator();
    virtual ~hclBoneSpaceSkinOperator();
};

hclBoneSpaceSkinOperator::hclBoneSpaceSkinOperator()
{
    type = 0;
}
}   // namespace ns_hclBoneSpaceSkinOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df7920  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPNOperator.h:72
// The default constructor of hclBoneSpaceSkinPNOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (19).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNOperator();
    virtual ~hclBoneSpaceSkinPNOperator();
};

hclBoneSpaceSkinPNOperator::hclBoneSpaceSkinPNOperator()
{
    type = 19;
}

// @f4 0x141df7970  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinOperator.h:30
namespace ns_hclBoneSpaceSkinOperator_operator_delete {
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
void hclBoneSpaceSkinOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBoneSpaceSkinOperator_operator_delete

// @f4 0x141df79c0  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPNOperator.h:28
namespace ns_hclBoneSpaceSkinPNOperator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct WorkItem
{
    void* payload;
    uint16_t flags;
    uint16_t queueIndex;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void blockAlloc(uint32_t operation);
    virtual void Submit(WorkItem* item, uint32_t queueIndex);
};

struct ThreadContext
{
    uint8_t threadState[0x58];
    hkMemoryAllocator* service;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hclBoneSpaceSkinPNOperator_operator_delete(WorkItem* p, uint64_t nbytes)
{
    const uint16_t index = p->queueIndex;
    if (index != UINT16_MAX)
        nbytes = index;
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->service->Submit(p, static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hclBoneSpaceSkinPNOperator_operator_delete

// @f4 0x141df7a10
namespace ns_hclBoneSpaceSkinOperator_scalar_deleting_dtor {
void hclBoneSpaceSkinOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceSkinOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceSkinOperator(void* object, uint32_t flags) {
    hclBoneSpaceSkinOperator_dtor(object);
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
}   // namespace ns_hclBoneSpaceSkinOperator_scalar_deleting_dtor

// @f4 0x141df7a70
namespace ns_hclBoneSpaceSkinPNOperator_scalar_deleting_dtor {
void hclBoneSpaceSkinPNOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceSkinPNOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceSkinPNOperator(void* object, uint32_t flags) {
    hclBoneSpaceSkinPNOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 176 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclBoneSpaceSkinPNOperator_scalar_deleting_dtor

// @f4 0x142b0b720  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNOperatorReflection.cpp:62
extern unsigned char hclBoneSpaceSkinPNOperatorClass_Members[];
extern unsigned char hclBoneSpaceSkinOperatorClass[];
extern unsigned char hclBoneSpaceSkinPNOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceSkinPNOperatorClass()
{
    hkClass_ctor(hclBoneSpaceSkinPNOperatorClass, "hclBoneSpaceSkinPNOperator", hclBoneSpaceSkinOperatorClass, 176, 0, 0, 0, 0, hclBoneSpaceSkinPNOperatorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0b790  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNOperatorReflection.cpp:104
extern const void* hclBoneSpaceSkinPNOperatorTypeInfo;
extern const void* hclBoneSpaceSkinPNOperatorTypeInfo_m_scopedName;
extern void (*hclBoneSpaceSkinPNOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBoneSpaceSkinPNOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBoneSpaceSkinPNOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclBoneSpaceSkinPNOperatorTypeInfo_m_size;
extern char str_hclBoneSpaceSkinPNOperator[];
extern char str_hclBoneSpaceSkinPNOperator_2[];
void* getVtablehclBoneSpaceSkinPNOperator();
void finishLoadedObjecthclBoneSpaceSkinPNOperator();
void cleanupLoadedObjecthclBoneSpaceSkinPNOperator();

void init_hclBoneSpaceSkinPNOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceSkinPNOperator();
	hclBoneSpaceSkinPNOperatorTypeInfo = str_hclBoneSpaceSkinPNOperator;
	hclBoneSpaceSkinPNOperatorTypeInfo_m_scopedName = str_hclBoneSpaceSkinPNOperator_2;
	hclBoneSpaceSkinPNOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBoneSpaceSkinPNOperator;
	hclBoneSpaceSkinPNOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBoneSpaceSkinPNOperator;
	hclBoneSpaceSkinPNOperatorTypeInfo_m_vtable = pResult;
	hclBoneSpaceSkinPNOperatorTypeInfo_m_size = 0xb0;
}
