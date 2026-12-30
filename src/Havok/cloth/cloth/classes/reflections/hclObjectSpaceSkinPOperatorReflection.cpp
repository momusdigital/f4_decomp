// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141dff120  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclObjectSpaceSkinPOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclObjectSpaceSkinPOperator;

struct hclObjectSpaceSkinPOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceSkinPOperator(hclObjectSpaceSkinPOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclObjectSpaceSkinPOperator

// @f4 0x141dff160  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPOperator.h:72
// The default constructor of hclObjectSpaceSkinPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (22).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclObjectSpaceSkinPOperator : public hclOperator {
public:
    hclObjectSpaceSkinPOperator();
    virtual ~hclObjectSpaceSkinPOperator();
};

hclObjectSpaceSkinPOperator::hclObjectSpaceSkinPOperator()
{
    type = 22;
}

// @f4 0x141dff1b0  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPOperator.h:28
namespace ns_hclObjectSpaceSkinPOperator_operator_delete {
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
void hclObjectSpaceSkinPOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclObjectSpaceSkinPOperator_operator_delete

// @f4 0x141dff200
namespace ns_hclObjectSpaceSkinPOperator_scalar_deleting_dtor {
extern void hclObjectSpaceSkinPOperator_dtor(void* object);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
// src: reasoned name; deletes a sized object through the thread-local memory router.
void* DeleteThreadAllocatedSizedObject(void* object, unsigned int flags)
{
    hclObjectSpaceSkinPOperator_dtor(object);
    if (flags & 1) {
        unsigned short recordedSize = *reinterpret_cast<unsigned short*>(static_cast<char*>(object) + 0xa);
        unsigned int size = 0xc0;
        if (recordedSize != 0xffff)
            size = recordedSize;
        void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = *reinterpret_cast<void**>(static_cast<char*>(router) + 0x58);
        typedef void (*FreeSized)(void*, void*, unsigned int);
        reinterpret_cast<hkMemoryAllocator*>(allocator)->blockFree(object, size);
    }
    return object;
}
}   // namespace ns_hclObjectSpaceSkinPOperator_scalar_deleting_dtor

// @f4 0x142b0d5a0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPOperatorReflection.cpp:62
extern unsigned char hclObjectSpaceSkinPOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass[];
extern unsigned char hclObjectSpaceSkinPOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinPOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinPOperatorClass, "hclObjectSpaceSkinPOperator", hclObjectSpaceSkinOperatorClass, 192, 0, 0, 0, 0, hclObjectSpaceSkinPOperatorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0d610  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPOperatorReflection.cpp:104
extern const void* hclObjectSpaceSkinPOperatorTypeInfo;
extern const void* hclObjectSpaceSkinPOperatorTypeInfo_m_scopedName;
extern void (*hclObjectSpaceSkinPOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclObjectSpaceSkinPOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclObjectSpaceSkinPOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclObjectSpaceSkinPOperatorTypeInfo_m_size;
extern char str_hclObjectSpaceSkinPOperator[];
extern char str_hclObjectSpaceSkinPOperator_2[];
void* getVtablehclObjectSpaceSkinPOperator();
void finishLoadedObjecthclObjectSpaceSkinPOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPOperator();

void init_hclObjectSpaceSkinPOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPOperator();
	hclObjectSpaceSkinPOperatorTypeInfo = str_hclObjectSpaceSkinPOperator;
	hclObjectSpaceSkinPOperatorTypeInfo_m_scopedName = str_hclObjectSpaceSkinPOperator_2;
	hclObjectSpaceSkinPOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclObjectSpaceSkinPOperator;
	hclObjectSpaceSkinPOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclObjectSpaceSkinPOperator;
	hclObjectSpaceSkinPOperatorTypeInfo_m_vtable = pResult;
	hclObjectSpaceSkinPOperatorTypeInfo_m_size = 0xc0;
}
