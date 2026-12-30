// Functions of Havok/cloth/cloth/classes/reflections/hclUpdateAllVertexFramesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e04120  Havok/cloth/cloth/classes/reflections/hclUpdateAllVertexFramesOperatorReflection.cpp:83
namespace ns_cleanupLoadedObjecthclUpdateAllVertexFramesOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclUpdateAllVertexFramesOperator;

struct hclUpdateAllVertexFramesOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclUpdateAllVertexFramesOperator(hclUpdateAllVertexFramesOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclUpdateAllVertexFramesOperator

// @f4 0x141e04160  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperator.h:127
// The default constructor of hclUpdateAllVertexFramesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (12).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclUpdateAllVertexFramesOperator : public hclOperator {
public:
    hclUpdateAllVertexFramesOperator();
    virtual ~hclUpdateAllVertexFramesOperator();
};

hclUpdateAllVertexFramesOperator::hclUpdateAllVertexFramesOperator()
{
    type = 12;
}

// @f4 0x141e04340  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperator.h:27
namespace ns_hclUpdateAllVertexFramesOperator_operator_delete {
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
void hclUpdateAllVertexFramesOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclUpdateAllVertexFramesOperator_operator_delete

// @f4 0x141e04390
namespace ns_hclUpdateAllVertexFramesOperator_scalar_deleting_dtor {
struct hkMemoryAllocator {
    virtual void* Allocate(uint32_t bytes);
    virtual void* Reallocate(void* storage, uint32_t bytes);
    virtual void Free(void* storage, uint32_t bytes);
};

struct PhysicsMemoryRouter {
    unsigned char routerState[0x58];
    hkMemoryAllocator* heap;
};

struct hclUpdateAllVertexFramesOperator {
    const void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;
};

extern "C" {
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* TlsGetValue(uint32_t index);
    void hclUpdateAllVertexFramesOperator_dtor(hclUpdateAllVertexFramesOperator*);
}

hclUpdateAllVertexFramesOperator* hclUpdateAllVertexFramesOperator_scalar_deleting_dtor(hclUpdateAllVertexFramesOperator* object, unsigned flags)
{
    hclUpdateAllVertexFramesOperator_dtor(object);
    if (flags & 1) {
        const uint16_t size = object->allocationSize;
        const uint32_t bytes = size == uint16_t(-1) ? 0x90 : size;
        PhysicsMemoryRouter* router = static_cast<PhysicsMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->Free(object, bytes);
    }
    return object;
}
}   // namespace ns_hclUpdateAllVertexFramesOperator_scalar_deleting_dtor

// @f4 0x142b0fbe0  Havok/cloth/cloth/classes/reflections/hclUpdateAllVertexFramesOperatorReflection.cpp:67
namespace ns_init_hclUpdateAllVertexFramesOperatorClass {
extern const char str_hclUpdateAllVertexFramesOperator[];  // "hclUpdateAllVertexFramesOperator"
extern const unsigned char hclUpdateAllVertexFramesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclUpdateAllVertexFramesOperatorClass[];

extern "C" void hkClass_ctor(void*, const char*, void*, int,
    void*, int, void*, int, const void*, int, void*, void*, int, int);  // hkClass::hkClass

// src: PDB 1.10.155 - dynamic initializer for hclUpdateAllVertexFramesOperatorClass
void init_hclUpdateAllVertexFramesOperatorClass()
{
    hkClass_ctor(hclUpdateAllVertexFramesOperatorClass, str_hclUpdateAllVertexFramesOperator, hclOperatorClass, 0x90,
        nullptr, 0, nullptr, 0, hclUpdateAllVertexFramesOperatorClass_Members, 0xb,
        nullptr, nullptr, 0, 3);
}
}   // namespace ns_init_hclUpdateAllVertexFramesOperatorClass

// @f4 0x142b0fc50  Havok/cloth/cloth/classes/reflections/hclUpdateAllVertexFramesOperatorReflection.cpp:109
extern const void* hclUpdateAllVertexFramesOperatorTypeInfo;
extern const void* hclUpdateAllVertexFramesOperatorTypeInfo_m_scopedName;
extern void (*hclUpdateAllVertexFramesOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclUpdateAllVertexFramesOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclUpdateAllVertexFramesOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclUpdateAllVertexFramesOperatorTypeInfo_m_size;
extern char str_hclUpdateAllVertexFramesOperator[];
extern char str_hclUpdateAllVertexFramesOperator_2[];
void* getVtablehclUpdateAllVertexFramesOperator();
void finishLoadedObjecthclUpdateAllVertexFramesOperator();
void cleanupLoadedObjecthclUpdateAllVertexFramesOperator();

void init_hclUpdateAllVertexFramesOperatorTypeInfo()
{
	void* pResult = getVtablehclUpdateAllVertexFramesOperator();
	hclUpdateAllVertexFramesOperatorTypeInfo = str_hclUpdateAllVertexFramesOperator;
	hclUpdateAllVertexFramesOperatorTypeInfo_m_scopedName = str_hclUpdateAllVertexFramesOperator_2;
	hclUpdateAllVertexFramesOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclUpdateAllVertexFramesOperator;
	hclUpdateAllVertexFramesOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclUpdateAllVertexFramesOperator;
	hclUpdateAllVertexFramesOperatorTypeInfo_m_vtable = pResult;
	hclUpdateAllVertexFramesOperatorTypeInfo_m_size = 0x90;
}
