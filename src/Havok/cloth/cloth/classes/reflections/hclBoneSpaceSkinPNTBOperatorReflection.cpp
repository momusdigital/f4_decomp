// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTBOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141df7b20  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTBOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclBoneSpaceSkinPNTBOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclBoneSpaceSkinPNTBOperator;

struct hclBoneSpaceSkinPNTBOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceSkinPNTBOperator(hclBoneSpaceSkinPNTBOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceSkinPNTBOperator

// @f4 0x141df7b60  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPNTBOperator.h:72
// The default constructor of hclBoneSpaceSkinPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (21).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclBoneSpaceSkinPNTBOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNTBOperator();
    virtual ~hclBoneSpaceSkinPNTBOperator();
};

hclBoneSpaceSkinPNTBOperator::hclBoneSpaceSkinPNTBOperator()
{
    type = 21;
}

// @f4 0x141df7bb0  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPNTBOperator.h:28
namespace ns_hclBoneSpaceSkinPNTBOperator_operator_delete {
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
void hclBoneSpaceSkinPNTBOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBoneSpaceSkinPNTBOperator_operator_delete

// @f4 0x141df7c00
namespace ns_hclBoneSpaceSkinPNTBOperator_scalar_deleting_dtor {
void hclBoneSpaceSkinPNTBOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceSkinPNTBOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceSkinPNTBOperator(void* object, uint32_t flags) {
    hclBoneSpaceSkinPNTBOperator_dtor(object);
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
}   // namespace ns_hclBoneSpaceSkinPNTBOperator_scalar_deleting_dtor

// @f4 0x142b0b7f0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTBOperatorReflection.cpp:62
extern unsigned char hclBoneSpaceSkinPNTBOperatorClass_Members[];
extern unsigned char hclBoneSpaceSkinOperatorClass[];
extern unsigned char hclBoneSpaceSkinPNTBOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceSkinPNTBOperatorClass()
{
    hkClass_ctor(hclBoneSpaceSkinPNTBOperatorClass, "hclBoneSpaceSkinPNTBOperator", hclBoneSpaceSkinOperatorClass, 176, 0, 0, 0, 0, hclBoneSpaceSkinPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0b860  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTBOperatorReflection.cpp:104
extern const void* hclBoneSpaceSkinPNTBOperatorTypeInfo;
extern const void* hclBoneSpaceSkinPNTBOperatorTypeInfo_m_scopedName;
extern void (*hclBoneSpaceSkinPNTBOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBoneSpaceSkinPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBoneSpaceSkinPNTBOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclBoneSpaceSkinPNTBOperatorTypeInfo_m_size;
extern char str_hclBoneSpaceSkinPNTBOperator[];
extern char str_hclBoneSpaceSkinPNTBOperator_2[];
void* getVtablehclBoneSpaceSkinPNTBOperator();
void finishLoadedObjecthclBoneSpaceSkinPNTBOperator();
void cleanupLoadedObjecthclBoneSpaceSkinPNTBOperator();

void init_hclBoneSpaceSkinPNTBOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceSkinPNTBOperator();
	hclBoneSpaceSkinPNTBOperatorTypeInfo = str_hclBoneSpaceSkinPNTBOperator;
	hclBoneSpaceSkinPNTBOperatorTypeInfo_m_scopedName = str_hclBoneSpaceSkinPNTBOperator_2;
	hclBoneSpaceSkinPNTBOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBoneSpaceSkinPNTBOperator;
	hclBoneSpaceSkinPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBoneSpaceSkinPNTBOperator;
	hclBoneSpaceSkinPNTBOperatorTypeInfo_m_vtable = pResult;
	hclBoneSpaceSkinPNTBOperatorTypeInfo_m_size = 0xb0;
}
