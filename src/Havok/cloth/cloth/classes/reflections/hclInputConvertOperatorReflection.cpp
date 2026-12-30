// Functions of Havok/cloth/cloth/classes/reflections/hclInputConvertOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x141dfbe40  Havok/cloth/cloth/classes/reflections/hclInputConvertOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclInputConvertOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclInputConvertOperator;

struct hclInputConvertOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclInputConvertOperator(hclInputConvertOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclInputConvertOperator

// @f4 0x141dfbea0  Havok/cloth/cloth/operator/convert/hclInputConvertOperator.h:77
// The default constructor of hclInputConvertOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (14).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclInputConvertOperator : public hclOperator {
public:
    hclInputConvertOperator();
    virtual ~hclInputConvertOperator();
};

hclInputConvertOperator::hclInputConvertOperator()
{
    type = 14;
}

// @f4 0x141dfbf00  Havok/cloth/cloth/operator/convert/hclInputConvertOperator.h:27
namespace ns_hclInputConvertOperator_operator_delete {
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
void hclInputConvertOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclInputConvertOperator_operator_delete

// @f4 0x141dfbf50
namespace ns_hclInputConvertOperator_scalar_deleting_dtor {
void hclInputConvertOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclInputConvertOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclInputConvertOperator(void* object, uint32_t flags) {
    hclInputConvertOperator_dtor(object);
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
}   // namespace ns_hclInputConvertOperator_scalar_deleting_dtor

// @f4 0x142b0c830  Havok/cloth/cloth/classes/reflections/hclInputConvertOperatorReflection.cpp:62
extern unsigned char hclInputConvertOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclInputConvertOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclInputConvertOperatorClass()
{
    hkClass_ctor(hclInputConvertOperatorClass, "hclInputConvertOperator", hclOperatorClass, 88, 0, 0, 0, 0, hclInputConvertOperatorClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b0c8a0  Havok/cloth/cloth/classes/reflections/hclInputConvertOperatorReflection.cpp:104
extern const void* hclInputConvertOperatorTypeInfo;
extern const void* hclInputConvertOperatorTypeInfo_m_scopedName;
extern void (*hclInputConvertOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclInputConvertOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclInputConvertOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclInputConvertOperatorTypeInfo_m_size;
extern char str_hclInputConvertOperator[];
extern char str_hclInputConvertOperator_2[];
void* getVtablehclInputConvertOperator();
void finishLoadedObjecthclInputConvertOperator();
void cleanupLoadedObjecthclInputConvertOperator();

void init_hclInputConvertOperatorTypeInfo()
{
	void* pResult = getVtablehclInputConvertOperator();
	hclInputConvertOperatorTypeInfo = str_hclInputConvertOperator;
	hclInputConvertOperatorTypeInfo_m_scopedName = str_hclInputConvertOperator_2;
	hclInputConvertOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclInputConvertOperator;
	hclInputConvertOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclInputConvertOperator;
	hclInputConvertOperatorTypeInfo_m_vtable = pResult;
	hclInputConvertOperatorTypeInfo_m_size = 0x58;
}
