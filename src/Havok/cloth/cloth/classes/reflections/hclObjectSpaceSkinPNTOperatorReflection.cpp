// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141dfef90  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclObjectSpaceSkinPNTOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclObjectSpaceSkinPNTOperator;

struct hclObjectSpaceSkinPNTOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceSkinPNTOperator(hclObjectSpaceSkinPNTOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclObjectSpaceSkinPNTOperator

// @f4 0x141dfefd0  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNTOperator.h:73
// The default constructor of hclObjectSpaceSkinPNTOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (24).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclObjectSpaceSkinPNTOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTOperator();
    virtual ~hclObjectSpaceSkinPNTOperator();
};

hclObjectSpaceSkinPNTOperator::hclObjectSpaceSkinPNTOperator()
{
    type = 24;
}

// @f4 0x141dff020  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNTOperator.h:28
namespace ns_hclObjectSpaceSkinPNTOperator_operator_delete {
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
void hclObjectSpaceSkinPNTOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclObjectSpaceSkinPNTOperator_operator_delete

// @f4 0x141dff070
namespace ns_hclObjectSpaceSkinPNTOperator_scalar_deleting_dtor {
void hclObjectSpaceSkinPNTOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceSkinPNTOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceSkinPNTOperator(void* object, uint32_t flags) {
    hclObjectSpaceSkinPNTOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 192 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclObjectSpaceSkinPNTOperator_scalar_deleting_dtor

// @f4 0x142b0d4d0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTOperatorReflection.cpp:62
extern unsigned char hclObjectSpaceSkinPNTOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass[];
extern unsigned char hclObjectSpaceSkinPNTOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinPNTOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinPNTOperatorClass, "hclObjectSpaceSkinPNTOperator", hclObjectSpaceSkinOperatorClass, 192, 0, 0, 0, 0, hclObjectSpaceSkinPNTOperatorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0d540  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTOperatorReflection.cpp:104
extern const void* hclObjectSpaceSkinPNTOperatorTypeInfo;
extern const void* hclObjectSpaceSkinPNTOperatorTypeInfo_m_scopedName;
extern void (*hclObjectSpaceSkinPNTOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclObjectSpaceSkinPNTOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclObjectSpaceSkinPNTOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclObjectSpaceSkinPNTOperatorTypeInfo_m_size;
extern char str_hclObjectSpaceSkinPNTOperator[];
extern char str_hclObjectSpaceSkinPNTOperator_2[];
void* getVtablehclObjectSpaceSkinPNTOperator();
void finishLoadedObjecthclObjectSpaceSkinPNTOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPNTOperator();

void init_hclObjectSpaceSkinPNTOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPNTOperator();
	hclObjectSpaceSkinPNTOperatorTypeInfo = str_hclObjectSpaceSkinPNTOperator;
	hclObjectSpaceSkinPNTOperatorTypeInfo_m_scopedName = str_hclObjectSpaceSkinPNTOperator_2;
	hclObjectSpaceSkinPNTOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclObjectSpaceSkinPNTOperator;
	hclObjectSpaceSkinPNTOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclObjectSpaceSkinPNTOperator;
	hclObjectSpaceSkinPNTOperatorTypeInfo_m_vtable = pResult;
	hclObjectSpaceSkinPNTOperatorTypeInfo_m_size = 0xc0;
}
