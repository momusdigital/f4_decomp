// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultEngineReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141e08700  Havok/physics/physics/classes/reflections/hknpVehicleDefaultEngineReflection.cpp:76
namespace ns_finishLoadedObjecthknpVehicleDefaultEngine {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpVehicleDefaultEngine_vftable;

void finishLoadedObjecthknpVehicleDefaultEngine(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDefaultEngine_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpVehicleDefaultEngine

// @f4 0x141e08720  Havok/physics/physics/classes/reflections/hknpVehicleDefaultEngineReflection.cpp:82
namespace ns_cleanupLoadedObjecthknpVehicleDefaultEngine {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpVehicleDefaultEngine;

struct hknpVehicleDefaultEngine
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultEngine(hknpVehicleDefaultEngine* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultEngine

// @f4 0x141e08730  Havok/physics/physics/classes/reflections/hknpVehicleDefaultEngineReflection.cpp:86
namespace ns_getVtablehknpVehicleDefaultEngine {
extern unsigned char hknpVehicleDefaultEngine_vftable[];

void* getVtablehknpVehicleDefaultEngine()
{
    return hknpVehicleDefaultEngine_vftable;
}
}   // namespace ns_getVtablehknpVehicleDefaultEngine

// @f4 0x141e08740  Havok/physics/physics/extensions/vehicle/engine/default/hknpVehicleDefaultEngine.h:31
namespace ns_hknpVehicleDefaultEngine_ctor {
struct hknpVehicleDefaultEngine;

struct hknpVehicleDefaultEngine
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDefaultEngine_vftable[];

hknpVehicleDefaultEngine* hknpVehicleDefaultEngine_ctor(hknpVehicleDefaultEngine* apArg1)
{
    apArg1->m0 = hknpVehicleDefaultEngine_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDefaultEngine_ctor

// @f4 0x141e08750  Havok/physics/physics/extensions/vehicle/engine/hknpVehicleEngine.h:44
namespace ns_hknpVehicleEngine_ctor {
struct hknpVehicleEngine;

struct hknpVehicleEngine
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleEngine_vftable[];

hknpVehicleEngine* hknpVehicleEngine_ctor(hknpVehicleEngine* apArg1)
{
    apArg1->m0 = hknpVehicleEngine_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleEngine_ctor

// @f4 0x141e08760
namespace ns_hknpVehicleDefaultEngine_dtor {
struct hknpVehicleDefaultEngine;

struct hknpVehicleDefaultEngine
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleDefaultEngine_dtor(hknpVehicleDefaultEngine* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDefaultEngine_dtor

// @f4 0x141e08770
namespace ns_hknpVehicleEngine_dtor {
struct hknpVehicleEngine;

struct hknpVehicleEngine
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleEngine_dtor(hknpVehicleEngine* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleEngine_dtor

// @f4 0x141e08780  Havok/physics/physics/extensions/vehicle/engine/default/hknpVehicleDefaultEngine.h:24
// src: PC_PDB_2019 0x141e08780
class hknpVehicleDefaultEngine {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDefaultEngine::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141e08790  Havok/physics/physics/extensions/vehicle/engine/default/hknpVehicleDefaultEngine.h:24
namespace ns_hknpVehicleDefaultEngine_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleDefaultEngine_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpVehicleDefaultEngine_operator_delete

// @f4 0x141e087e0  Havok/physics/physics/extensions/vehicle/engine/hknpVehicleEngine.h:40
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleEngine_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e08830
namespace ns_hknpVehicleDefaultEngine_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleDefaultEngine_scalar_deleting_dtor

// @f4 0x141e08890
namespace ns_hknpVehicleEngine_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleEngine_scalar_deleting_dtor

// @f4 0x142b12230  Havok/physics/physics/classes/reflections/hknpVehicleDefaultEngineReflection.cpp:66
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass hknpVehicleDefaultEngineClass;                // hknpVehicleDefaultEngineClass
extern hkClass hknpVehicleEngineClass;                // its parent class
extern const hkClassMember hknpVehicleDefaultEngineClass_Members[]; // its member table

// src: STRING "hknpVehicleDefaultEngine" (static construction of its reflection class)
void InitHknpVehicleDefaultEngineClass()
{
    hkClass_ctor(&hknpVehicleDefaultEngineClass, "hknpVehicleDefaultEngine", &hknpVehicleEngineClass, 0x38, 0, 0, 0, 0, hknpVehicleDefaultEngineClass_Members, 10, 0, 0,
                  0, 0);
}

// @f4 0x142b122a0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultEngineReflection.cpp:108
namespace ns_init_hknpVehicleDefaultEngineTypeInfo {
extern const void* hknpVehicleDefaultEngineTypeInfo;
extern const void* hknpVehicleDefaultEngineTypeInfo_m_scopedName;
extern void (*hknpVehicleDefaultEngineTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpVehicleDefaultEngineTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpVehicleDefaultEngineTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleDefaultEngineTypeInfo_m_size;
extern char str_hknpVehicleDefaultEngine[];
extern char str_hknpVehicleDefaultEngine_2[];
void* getVtablehknpVehicleDefaultEngine();
void finishLoadedObjecthknpVehicleDefaultEngine();
void cleanupLoadedObjecthknpVehicleDefaultEngine();

void init_hknpVehicleDefaultEngineTypeInfo()
{
	void* pResult = getVtablehknpVehicleDefaultEngine();
	hknpVehicleDefaultEngineTypeInfo = str_hknpVehicleDefaultEngine;
	hknpVehicleDefaultEngineTypeInfo_m_scopedName = str_hknpVehicleDefaultEngine_2;
	hknpVehicleDefaultEngineTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDefaultEngine;
	hknpVehicleDefaultEngineTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDefaultEngine;
	hknpVehicleDefaultEngineTypeInfo_m_vtable = pResult;
	hknpVehicleDefaultEngineTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hknpVehicleDefaultEngineTypeInfo
