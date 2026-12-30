// Functions of Havok/animation/animation/classes/reflections/hkaAnimationPreviewColorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e12710  Havok/animation/animation/classes/reflections/hkaAnimationPreviewColorReflection.cpp:66
namespace ns_finishLoadedObjecthkaAnimationPreviewColorContainer {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkaAnimationPreviewColorContainer_vftable;

void finishLoadedObjecthkaAnimationPreviewColorContainer(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkaAnimationPreviewColorContainer_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkaAnimationPreviewColorContainer

// @f4 0x141e12730  Havok/animation/animation/classes/reflections/hkaAnimationPreviewColorReflection.cpp:72
namespace ns_cleanupLoadedObjecthkaAnimationPreviewColorContainer {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkaAnimationPreviewColorContainer;

struct hkaAnimationPreviewColorContainer
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaAnimationPreviewColorContainer(hkaAnimationPreviewColorContainer* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaAnimationPreviewColorContainer

// @f4 0x141e12740  Havok/animation/animation/classes/reflections/hkaAnimationPreviewColorReflection.cpp:76
namespace ns_getVtablehkaAnimationPreviewColorContainer {
extern unsigned char hkaAnimationPreviewColorContainer_vftable[];

void* getVtablehkaAnimationPreviewColorContainer()
{
    return hkaAnimationPreviewColorContainer_vftable;
}
}   // namespace ns_getVtablehkaAnimationPreviewColorContainer

// @f4 0x141e12750  Havok/animation/animation/animation/util/hkaAnimationPreviewColor.h:42
namespace ns_hkaAnimationPreviewColorContainer_ctor {
struct hkaAnimationPreviewColorContainer;

struct hkaAnimationPreviewColorContainer
{
    void* m0; // +0x0
};

extern unsigned char hkaAnimationPreviewColorContainer_vftable[];

hkaAnimationPreviewColorContainer* hkaAnimationPreviewColorContainer_ctor(hkaAnimationPreviewColorContainer* apArg1)
{
    apArg1->m0 = hkaAnimationPreviewColorContainer_vftable;
    return apArg1;
}
}   // namespace ns_hkaAnimationPreviewColorContainer_ctor

// @f4 0x141e12760  Havok/animation/animation/animation/util/hkaAnimationPreviewColor.h:26
// src: PC_PDB_2019 0x141e12760
class hkaAnimationPreviewColorContainer {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkaAnimationPreviewColorContainer::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141e12770  Havok/animation/animation/animation/util/hkaAnimationPreviewColor.h:26
namespace ns_hkaAnimationPreviewColorContainer_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaAnimationPreviewColorContainer_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkaAnimationPreviewColorContainer_operator_delete

// @f4 0x141e127c0
namespace ns_hkaAnimationPreviewColorContainer_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkaAnimationPreviewColorContainer_dtor(hkReferencedObject* self);

void* hkaAnimationPreviewColorContainer_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkaAnimationPreviewColorContainer_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkaAnimationPreviewColorContainer_scalar_deleting_dtor

// @f4 0x142b13d10  Havok/animation/animation/classes/reflections/hkaAnimationPreviewColorReflection.cpp:56
// Havok reflection class object; hkClass_ctor is its constructor (hkClass::hkClass), called here by the
// static initializer of the class object (a defined global cannot be bound by f4check, so it is declared extern).
struct LocalHkClass
{
    void hkClass_ctor(const char* name, const LocalHkClass* parent, int objectSize,
                       const void* interfaces, int numInterfaces, const void* enums, int numEnums,
                       const void* members, int numMembers, const void* defaults,
                       const void* attributes, uint32_t flags, int version);
};

extern LocalHkClass hkaAnimationPreviewColorContainerClass;     // hkaAnimationPreviewColorContainerClass
extern LocalHkClass hkReferencedObjectClass_2;     // hkReferencedObjectClass
extern char hkaAnimationPreviewColorContainerClass_Members;                  // its member table

// Static initializer of hkaAnimationPreviewColorContainerClass.
void init_hkaAnimationPreviewColorContainerClass()
{
    hkaAnimationPreviewColorContainerClass.hkClass_ctor("hkaAnimationPreviewColorContainer", &hkReferencedObjectClass_2, 0x20,
                                0, 0, 0, 0, &hkaAnimationPreviewColorContainerClass_Members, 1, 0, 0, 0, 1);
}

// @f4 0x142b13d80  Havok/animation/animation/classes/reflections/hkaAnimationPreviewColorReflection.cpp:98
namespace ns_init_hkaAnimationPreviewColorContainerTypeInfo {
extern const char* hkaAnimationPreviewColorContainerTypeInfo;
extern const char* hkaAnimationPreviewColorContainerTypeInfo_m_scopedName;
extern void* hkaAnimationPreviewColorContainerTypeInfo_m_finishLoadedObjectFunction;
extern void* hkaAnimationPreviewColorContainerTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkaAnimationPreviewColorContainerTypeInfo_m_vtable;
extern unsigned __int64 hkaAnimationPreviewColorContainerTypeInfo_m_size;
void* getVtablehkaAnimationPreviewColorContainer();
void finishLoadedObjecthkaAnimationPreviewColorContainer(void* apObject);
void cleanupLoadedObjecthkaAnimationPreviewColorContainer(void* apObject);

void init_hkaAnimationPreviewColorContainerTypeInfo()
{
	void* pType = getVtablehkaAnimationPreviewColorContainer();
	hkaAnimationPreviewColorContainerTypeInfo = "hkaAnimationPreviewColorContainer";
	hkaAnimationPreviewColorContainerTypeInfo_m_scopedName = "!hkaAnimationPreviewColorContainer";
	hkaAnimationPreviewColorContainerTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaAnimationPreviewColorContainer;
	hkaAnimationPreviewColorContainerTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaAnimationPreviewColorContainer;
	hkaAnimationPreviewColorContainerTypeInfo_m_vtable = pType;
	hkaAnimationPreviewColorContainerTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkaAnimationPreviewColorContainerTypeInfo
