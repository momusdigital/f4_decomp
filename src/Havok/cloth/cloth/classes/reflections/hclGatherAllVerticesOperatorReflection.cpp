// Functions of Havok/cloth/cloth/classes/reflections/hclGatherAllVerticesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x141dfb880  Havok/cloth/cloth/classes/reflections/hclGatherAllVerticesOperatorReflection.cpp:77
namespace ns_cleanupLoadedObjecthclGatherAllVerticesOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclGatherAllVerticesOperator;

struct hclGatherAllVerticesOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclGatherAllVerticesOperator(hclGatherAllVerticesOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclGatherAllVerticesOperator

// @f4 0x141dfb890  Havok/cloth/cloth/classes/reflections/hclGatherAllVerticesOperatorReflection.cpp:81
namespace ns_getVtablehclGatherAllVerticesOperator {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclOperator_vftable[];
extern const void* const hclGatherAllVerticesOperator_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclGatherAllVerticesOperator()
{
    ConstraintSet u;
    u.vftable = hclOperator_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.name, 0);
    return hclGatherAllVerticesOperator_vftable;
}
}   // namespace ns_getVtablehclGatherAllVerticesOperator

// @f4 0x141dfb8c0  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperator.h:95
// Trivial out-of-line constructor shared by the operator class hierarchy.
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object);

// Secondary base occupying offset 0x10 of an operator object.
struct OperatorStorage {
    OperatorStorage() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(this); }
    uint64_t m_storage;
};

// Common operator base.  src: RTTI
struct hclOperator {
    virtual ~hclOperator();
    uint64_t m_operand;
};

// hclGatherAllVerticesOperator constructor.  src: RTTI (class vtable name)
struct hclGatherAllVerticesOperator : hclOperator, OperatorStorage {
    hclGatherAllVerticesOperator();
    int m_type;
};

hclGatherAllVerticesOperator::hclGatherAllVerticesOperator() : m_type(2) {}

// @f4 0x141dfb990  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperator.h:26
namespace ns_hclGatherAllVerticesOperator_operator_delete {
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
void hclGatherAllVerticesOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclGatherAllVerticesOperator_operator_delete

// @f4 0x141dfb9e0
namespace ns_hclGatherAllVerticesOperator_scalar_deleting_dtor {
void hclGatherAllVerticesOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclGatherAllVerticesOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclGatherAllVerticesOperator(void* object, uint32_t flags) {
    hclGatherAllVerticesOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclGatherAllVerticesOperator_scalar_deleting_dtor

// @f4 0x142b0c630  Havok/cloth/cloth/classes/reflections/hclGatherAllVerticesOperatorReflection.cpp:61
extern unsigned char hclGatherAllVerticesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclGatherAllVerticesOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclGatherAllVerticesOperatorClass()
{
    hkClass_ctor(hclGatherAllVerticesOperatorClass, "hclGatherAllVerticesOperator", hclOperatorClass, 64, 0, 0, 0, 0, hclGatherAllVerticesOperatorClass_Members, 5, 0, 0, 0, 1);
}

// @f4 0x142b0c6a0  Havok/cloth/cloth/classes/reflections/hclGatherAllVerticesOperatorReflection.cpp:103
extern const char* hclGatherAllVerticesOperatorTypeInfo;
extern const char* hclGatherAllVerticesOperatorTypeInfo_m_scopedName;
extern void* hclGatherAllVerticesOperatorTypeInfo_m_finishLoadedObjectFunction;
extern void* hclGatherAllVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclGatherAllVerticesOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclGatherAllVerticesOperatorTypeInfo_m_size;
void* getVtablehclGatherAllVerticesOperator();
void finishLoadedObjecthclGatherAllVerticesOperator(void* apObject);
void cleanupLoadedObjecthclGatherAllVerticesOperator(void* apObject);

void init_hclGatherAllVerticesOperatorTypeInfo()
{
	void* pType = getVtablehclGatherAllVerticesOperator();
	hclGatherAllVerticesOperatorTypeInfo = "hclGatherAllVerticesOperator";
	hclGatherAllVerticesOperatorTypeInfo_m_scopedName = "!hclGatherAllVerticesOperator";
	hclGatherAllVerticesOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclGatherAllVerticesOperator;
	hclGatherAllVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclGatherAllVerticesOperator;
	hclGatherAllVerticesOperatorTypeInfo_m_vtable = pType;
	hclGatherAllVerticesOperatorTypeInfo_m_size = 0x40;
}
