// Functions of Havok/cloth/cloth/classes/reflections/hclOutputConvertOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141dff2b0  Havok/cloth/cloth/classes/reflections/hclOutputConvertOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclOutputConvertOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclOutputConvertOperator;

struct hclOutputConvertOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclOutputConvertOperator(hclOutputConvertOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclOutputConvertOperator

// @f4 0x141dff2f0  Havok/cloth/cloth/operator/convert/hclOutputConvertOperator.h:78
// The default constructor of hclOutputConvertOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (15).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclOutputConvertOperator : public hclOperator {
public:
    hclOutputConvertOperator();
    virtual ~hclOutputConvertOperator();
};

hclOutputConvertOperator::hclOutputConvertOperator()
{
    type = 15;
}

// @f4 0x141dff340  Havok/cloth/cloth/operator/convert/hclOutputConvertOperator.h:28
namespace ns_hclOutputConvertOperator_operator_delete {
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
void hclOutputConvertOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclOutputConvertOperator_operator_delete

// @f4 0x141dff390
namespace ns_hclOutputConvertOperator_scalar_deleting_dtor {
void hclOutputConvertOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclOutputConvertOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclOutputConvertOperator(void* object, uint32_t flags) {
    hclOutputConvertOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 88 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclOutputConvertOperator_scalar_deleting_dtor

// @f4 0x142b0d670  Havok/cloth/cloth/classes/reflections/hclOutputConvertOperatorReflection.cpp:62
extern unsigned char hclOutputConvertOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclOutputConvertOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclOutputConvertOperatorClass()
{
    hkClass_ctor(hclOutputConvertOperatorClass, "hclOutputConvertOperator", hclOperatorClass, 88, 0, 0, 0, 0, hclOutputConvertOperatorClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b0d6e0  Havok/cloth/cloth/classes/reflections/hclOutputConvertOperatorReflection.cpp:104
extern const void* hclOutputConvertOperatorTypeInfo;
extern const void* hclOutputConvertOperatorTypeInfo_m_scopedName;
extern void (*hclOutputConvertOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclOutputConvertOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclOutputConvertOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclOutputConvertOperatorTypeInfo_m_size;
extern char str_hclOutputConvertOperator[];
extern char str_hclOutputConvertOperator_2[];
void* getVtablehclOutputConvertOperator();
void finishLoadedObjecthclOutputConvertOperator();
void cleanupLoadedObjecthclOutputConvertOperator();

void init_hclOutputConvertOperatorTypeInfo()
{
	void* pResult = getVtablehclOutputConvertOperator();
	hclOutputConvertOperatorTypeInfo = str_hclOutputConvertOperator;
	hclOutputConvertOperatorTypeInfo_m_scopedName = str_hclOutputConvertOperator_2;
	hclOutputConvertOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclOutputConvertOperator;
	hclOutputConvertOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclOutputConvertOperator;
	hclOutputConvertOperatorTypeInfo_m_vtable = pResult;
	hclOutputConvertOperatorTypeInfo_m_size = 0x58;
}
