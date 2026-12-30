// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141df7cb0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclBoneSpaceSkinPNTOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclBoneSpaceSkinPNTOperator;

struct hclBoneSpaceSkinPNTOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceSkinPNTOperator(hclBoneSpaceSkinPNTOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceSkinPNTOperator

// @f4 0x141df7cf0  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPNTOperator.h:73
// The default constructor of hclBoneSpaceSkinPNTOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (20).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclBoneSpaceSkinPNTOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNTOperator();
    virtual ~hclBoneSpaceSkinPNTOperator();
};

hclBoneSpaceSkinPNTOperator::hclBoneSpaceSkinPNTOperator()
{
    type = 20;
}

// @f4 0x141df7d40  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPNTOperator.h:28
namespace ns_hclBoneSpaceSkinPNTOperator_operator_delete {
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
void hclBoneSpaceSkinPNTOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBoneSpaceSkinPNTOperator_operator_delete

// @f4 0x141df7d90
namespace ns_hclBoneSpaceSkinPNTOperator_scalar_deleting_dtor {
void hclBoneSpaceSkinPNTOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceSkinPNTOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceSkinPNTOperator(void* object, uint32_t flags) {
    hclBoneSpaceSkinPNTOperator_dtor(object);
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
}   // namespace ns_hclBoneSpaceSkinPNTOperator_scalar_deleting_dtor

// @f4 0x142b0b8c0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTOperatorReflection.cpp:62
namespace ns_init_hclBoneSpaceSkinPNTOperatorClass {
extern const unsigned char hclBoneSpaceSkinPNTOperatorClass_Members[];
extern const char str_hclBoneSpaceSkinPNTOperator[];
extern unsigned char hclBoneSpaceSkinOperatorClass[];
extern unsigned char hclBoneSpaceSkinPNTOperatorClass[];

void* hkClass_ctor(unsigned char* thisPtr, const char* className,
                    const unsigned char* parentClass, int objectSize,
                    const void* interfaces, int numInterfaces,
                    const void* enums, int numEnums,
                    const unsigned char* members, int numMembers,
                    const void* defaults, const void* attributes,
                    unsigned int flags, unsigned int version);

// dynamic initializer for 'hclBoneSpaceSkinPNTOperatorClass'  // src: PDB 1.10.155
void* init_hclBoneSpaceSkinPNTOperatorClass()
{
    return hkClass_ctor(hclBoneSpaceSkinPNTOperatorClass, str_hclBoneSpaceSkinPNTOperator, hclBoneSpaceSkinOperatorClass, 176,
                         nullptr, 0, nullptr, 0, hclBoneSpaceSkinPNTOperatorClass_Members, 2,
                         nullptr, nullptr, 0, 1u);
}
}   // namespace ns_init_hclBoneSpaceSkinPNTOperatorClass

// @f4 0x142b0b930  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTOperatorReflection.cpp:104
extern const void* hclBoneSpaceSkinPNTOperatorTypeInfo;
extern const void* hclBoneSpaceSkinPNTOperatorTypeInfo_m_scopedName;
extern void (*hclBoneSpaceSkinPNTOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBoneSpaceSkinPNTOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBoneSpaceSkinPNTOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclBoneSpaceSkinPNTOperatorTypeInfo_m_size;
extern char str_hclBoneSpaceSkinPNTOperator[];
extern char str_hclBoneSpaceSkinPNTOperator_2[];
void* getVtablehclBoneSpaceSkinPNTOperator();
void finishLoadedObjecthclBoneSpaceSkinPNTOperator();
void cleanupLoadedObjecthclBoneSpaceSkinPNTOperator();

void init_hclBoneSpaceSkinPNTOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceSkinPNTOperator();
	hclBoneSpaceSkinPNTOperatorTypeInfo = str_hclBoneSpaceSkinPNTOperator;
	hclBoneSpaceSkinPNTOperatorTypeInfo_m_scopedName = str_hclBoneSpaceSkinPNTOperator_2;
	hclBoneSpaceSkinPNTOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBoneSpaceSkinPNTOperator;
	hclBoneSpaceSkinPNTOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBoneSpaceSkinPNTOperator;
	hclBoneSpaceSkinPNTOperatorTypeInfo_m_vtable = pResult;
	hclBoneSpaceSkinPNTOperatorTypeInfo_m_size = 0xb0;
}
