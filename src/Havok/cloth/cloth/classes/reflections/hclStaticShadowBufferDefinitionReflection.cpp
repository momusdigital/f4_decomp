// Functions of Havok/cloth/cloth/classes/reflections/hclStaticShadowBufferDefinitionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e02b30  Havok/cloth/cloth/classes/reflections/hclStaticShadowBufferDefinitionReflection.cpp:74
namespace ns_finishLoadedObjecthclStaticShadowBufferDefinition {
extern "C" void* hclBufferDefinition_vftable;
extern "C" void* hclStaticShadowBufferDefinition_vftable;
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self);

struct hclStaticShadowBufferDefinition {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" void finishLoadedObjecthclStaticShadowBufferDefinition(hclStaticShadowBufferDefinition* p)
{
    if (p == nullptr) {
        return;
    }
    p->vtable = &hclBufferDefinition_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&p->vtable10);
    p->vtable = &hclStaticShadowBufferDefinition_vftable;
}
}   // namespace ns_finishLoadedObjecthclStaticShadowBufferDefinition

// @f4 0x141e02b70  Havok/cloth/cloth/classes/reflections/hclStaticShadowBufferDefinitionReflection.cpp:80
namespace ns_cleanupLoadedObjecthclStaticShadowBufferDefinition {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclStaticShadowBufferDefinition;

struct hclStaticShadowBufferDefinition
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclStaticShadowBufferDefinition(hclStaticShadowBufferDefinition* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclStaticShadowBufferDefinition

// @f4 0x141e02b80  Havok/cloth/cloth/classes/reflections/hclStaticShadowBufferDefinitionReflection.cpp:84
namespace ns_getVtablehclStaticShadowBufferDefinition {
// Constructs the buffer member in place and returns its address.  src: reasoned name
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* member, int value);

// The buffer definition's vtable.  src: RTTI (??_7hclBufferDefinition@@6B@)
extern "C" char hclBufferDefinition_vftable[];

// The static shadow buffer definition's vtable.
// src: RTTI (??_7hclStaticShadowBufferDefinition@@6B@)
extern "C" char hclStaticShadowBufferDefinition_vftable[];

// The generic buffer definition.  src: RTTI (class key hclBufferDefinition)
struct hclBufferDefinition {
    void* vtbl;         // +0x00
    char pad08[8];      // +0x08
    char member[0x88];  // +0x10

    hclBufferDefinition()
    {
        vtbl = hclBufferDefinition_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(member, 0);
    }
};

// Returns the static shadow buffer definition's vtable for the class registry.
void* getVtablehclStaticShadowBufferDefinition()
{
    hclBufferDefinition u;
    return hclStaticShadowBufferDefinition_vftable;
}
}   // namespace ns_getVtablehclStaticShadowBufferDefinition

// @f4 0x141e02bb0  Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBufferDefinition.h:68
namespace ns_hclStaticShadowBufferDefinition_ctor_hkFinishLoadedObjectFlag {
struct hkStringPtr
{
	char data[0x8];
};

struct hclStaticShadowBufferDefinition
{
	void** pVtable;
	char pad08[0x8];
	hkStringPtr m_name;
};
extern void* hclBufferDefinition_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);
extern void* hclStaticShadowBufferDefinition_vftable[];

hclStaticShadowBufferDefinition* hclStaticShadowBufferDefinition_ctor_hkFinishLoadedObjectFlag(hclStaticShadowBufferDefinition* apThis)
{
	apThis->pVtable = hclBufferDefinition_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apThis->m_name);
	apThis->pVtable = hclStaticShadowBufferDefinition_vftable;
	return apThis;
}
}   // namespace ns_hclStaticShadowBufferDefinition_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e02be0
namespace ns_hclStaticShadowBufferDefinition_dtor {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;extern void* hkBaseObject_vftable[];struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};struct Part{void* data;void hkStringPtr_dtor();};struct hclStaticShadowBufferDefinition{void* vtable;void* field8;Part part;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;Array a,b,c,d,e;void hclStaticShadowBufferDefinition_dtor();};void hclStaticShadowBufferDefinition::hclStaticShadowBufferDefinition_dtor(){e.Clear(2);d.Clear(16);c.Clear(16);b.Clear(16);a.Clear(16);part.hkStringPtr_dtor();vtable=hkBaseObject_vftable;}
}   // namespace ns_hclStaticShadowBufferDefinition_dtor

// @f4 0x141e02d50  Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBufferDefinition.h:22
namespace ns_hclStaticShadowBufferDefinition_operator_delete {

// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned int numBytes);
};

// The per-thread router; slot 11 is the heap allocator.
// src: PDB 1.10.155 hkMemoryRouter
struct Router
{
    hkMemoryAllocator* m_allocators[12];
};

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned hkMemoryRouter_s_memoryRouter;

// hclStaticShadowBufferDefinition::operator delete  // src: PDB 1.10.155
void hclStaticShadowBufferDefinition_operator_delete(unsigned short* p, unsigned __int64 nbytes)
{
    unsigned short count = p[5];
    unsigned __int64 size = nbytes;
    if (count != 0xFFFF)
        size = count;

    Router* router = (Router*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    router->m_allocators[11]->blockFree(p, (unsigned int)size);
}
}   // namespace ns_hclStaticShadowBufferDefinition_operator_delete

// @f4 0x141e02da0
namespace ns_hclStaticShadowBufferDefinition_scalar_deleting_dtor {
void hclStaticShadowBufferDefinition_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStaticShadowBufferDefinition; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStaticShadowBufferDefinition(void* object, uint32_t flags) {
    hclStaticShadowBufferDefinition_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 152 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclStaticShadowBufferDefinition_scalar_deleting_dtor

// @f4 0x142b0f070  Havok/cloth/cloth/classes/reflections/hclStaticShadowBufferDefinitionReflection.cpp:64
extern unsigned char hclStaticShadowBufferDefinitionClass_Members[];
extern unsigned char hclBufferDefinitionClass[];
extern unsigned char hclStaticShadowBufferDefinitionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStaticShadowBufferDefinitionClass()
{
    hkClass_ctor(hclStaticShadowBufferDefinitionClass, "hclStaticShadowBufferDefinition", hclBufferDefinitionClass, 152, 0, 0, 0, 0, hclStaticShadowBufferDefinitionClass_Members, 5, 0, 0, 0, 0);
}

// @f4 0x142b0f0e0  Havok/cloth/cloth/classes/reflections/hclStaticShadowBufferDefinitionReflection.cpp:106
extern const void* hclStaticShadowBufferDefinitionTypeInfo;
extern const void* hclStaticShadowBufferDefinitionTypeInfo_m_scopedName;
extern void (*hclStaticShadowBufferDefinitionTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclStaticShadowBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclStaticShadowBufferDefinitionTypeInfo_m_vtable;
extern unsigned __int64 hclStaticShadowBufferDefinitionTypeInfo_m_size;
extern char str_hclStaticShadowBufferDefinition[];
extern char str_hclStaticShadowBufferDefinition_2[];
void* getVtablehclStaticShadowBufferDefinition();
void finishLoadedObjecthclStaticShadowBufferDefinition();
void cleanupLoadedObjecthclStaticShadowBufferDefinition();

void init_hclStaticShadowBufferDefinitionTypeInfo()
{
	void* pResult = getVtablehclStaticShadowBufferDefinition();
	hclStaticShadowBufferDefinitionTypeInfo = str_hclStaticShadowBufferDefinition;
	hclStaticShadowBufferDefinitionTypeInfo_m_scopedName = str_hclStaticShadowBufferDefinition_2;
	hclStaticShadowBufferDefinitionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclStaticShadowBufferDefinition;
	hclStaticShadowBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclStaticShadowBufferDefinition;
	hclStaticShadowBufferDefinitionTypeInfo_m_vtable = pResult;
	hclStaticShadowBufferDefinitionTypeInfo_m_size = 0x98;
}
