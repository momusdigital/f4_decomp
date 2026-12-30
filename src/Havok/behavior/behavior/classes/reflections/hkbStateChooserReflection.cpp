// Functions of Havok/behavior/behavior/classes/reflections/hkbStateChooserReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"

// @f4 0x141ddf8b0  Havok/behavior/behavior/classes/reflections/hkbStateChooserReflection.cpp:96
namespace ns_finishLoadedObjecthkbStateChooserWrapper {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbStateChooserWrapper_vftable;

void finishLoadedObjecthkbStateChooserWrapper(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbStateChooserWrapper_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbStateChooserWrapper

// @f4 0x141ddf8d0  Havok/behavior/behavior/classes/reflections/hkbStateChooserReflection.cpp:102
namespace ns_cleanupLoadedObjecthkbStateChooserWrapper {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbStateChooserWrapper;

struct hkbStateChooserWrapper
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbStateChooserWrapper(hkbStateChooserWrapper* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbStateChooserWrapper

// @f4 0x141ddf8e0  Havok/behavior/behavior/classes/reflections/hkbStateChooserReflection.cpp:106
extern unsigned char hkbStateChooserWrapper_vftable[];

void* getVtablehkbStateChooserWrapper()
{
    return hkbStateChooserWrapper_vftable;
}

// @f4 0x141ddf8f0  Havok/behavior/behavior/utils/hkbCustomIdSelector.h:50
namespace ns_hkbCustomIdSelector_ctor {
struct hkbCustomIdSelector;

struct hkbCustomIdSelector
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomIdSelector_vftable[];

hkbCustomIdSelector* hkbCustomIdSelector_ctor(hkbCustomIdSelector* apArg1)
{
    apArg1->m0 = hkbCustomIdSelector_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomIdSelector_ctor

// @f4 0x141ddf900  Havok/behavior/behavior/statemachine/hkbStateChooser.h:83
namespace ns_hkbStateChooserWrapper_ctor {
struct hkbStateChooserWrapper;

struct hkbStateChooserWrapper
{
    void* m0; // +0x0
};

extern unsigned char hkbStateChooserWrapper_vftable[];

hkbStateChooserWrapper* hkbStateChooserWrapper_ctor(hkbStateChooserWrapper* apArg1)
{
    apArg1->m0 = hkbStateChooserWrapper_vftable;
    return apArg1;
}
}   // namespace ns_hkbStateChooserWrapper_ctor

// @f4 0x141ddf910
namespace ns_hkbCustomIdSelector_dtor {
struct hkbCustomIdSelector;

struct hkbCustomIdSelector
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbCustomIdSelector_dtor(hkbCustomIdSelector* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbCustomIdSelector_dtor

// @f4 0x141ddf920  Havok/behavior/behavior/statemachine/hkbStateChooser.h:56
namespace ns_hkbStateChooserWrapper_dtor {
struct hkbStateChooserWrapper;

class hkbStateChooser;
struct hkbStateChooserWrapper
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hkbStateChooser* m_wrappedChooser; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkbStateChooserWrapper_vftable[];

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbStateChooserWrapper_dtor(hkbStateChooserWrapper* apArg1)
{
    apArg1->m0 = hkbStateChooserWrapper_vftable;
    HkRemoveReference(apArg1->m_wrappedChooser);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbStateChooserWrapper_dtor

// @f4 0x141ddf9a0  Havok/behavior/behavior/utils/hkbCustomIdSelector.h:22
namespace ns_hkbCustomIdSelector_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCustomIdSelector_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbCustomIdSelector_operator_delete

// @f4 0x141ddf9f0  Havok/behavior/behavior/statemachine/hkbStateChooser.h:44
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbStateChooserWrapper_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ddfa40
namespace ns_hkbCustomIdSelector_scalar_deleting_dtor {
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
}   // namespace ns_hkbCustomIdSelector_scalar_deleting_dtor

// @f4 0x141ddfaa0
namespace ns_hkbStateChooserWrapper_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkbCustomIdSelector : public hkReferencedObject {
};

class hkbStateChooser;

class hkbStateChooserWrapper : public hkbCustomIdSelector {
public:
    hkbStateChooser* m_wrappedChooser;

    virtual ~hkbStateChooserWrapper();
};

// Runs the complete destructor; with bit 0 of flags set, frees the object's storage.
// The block size is the stored size, or sizeof the class when the field holds 0xFFFF.
void* hkbStateChooserWrapper_scalar_deleting_dtor(hkbStateChooserWrapper* self, unsigned int flags) {
    self->hkbStateChooserWrapper::~hkbStateChooserWrapper();
    if (flags & 1) {
        uint16_t memSizeAndFlags = self->m_memSizeAndFlags;
        int size = memSizeAndFlags == 0xFFFF ? sizeof(hkbStateChooserWrapper) : memSizeAndFlags;
        hkMemoryAllocator* heap =
            *reinterpret_cast<hkMemoryAllocator**>(static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkbStateChooserWrapper_scalar_deleting_dtor

// @f4 0x141ddfb00  Havok/behavior/behavior/statemachine/hkbStateChooser.h:62
namespace ns_hkbStateChooserWrapper_canSelect {
enum hkbNodeType { StateChooserNode = 8 };
class hkbStateChooserWrapper { public: virtual bool canSelect(hkbNodeType nodeType); };
// src: PC_PDB_2019 0x141ddfb00
bool hkbStateChooserWrapper::canSelect(hkbNodeType nodeType) { return nodeType == StateChooserNode; }
}   // namespace ns_hkbStateChooserWrapper_canSelect

// @f4 0x141ddfb10  Havok/behavior/behavior/statemachine/hkbStateChooser.h:72
namespace ns_hkbStateChooserWrapper_selectCustomId {
struct hkbStateChooserWrapper;
struct hkbStateChooser;

struct hkbStateChooserWrapper
{
    uint8_t pad0[0x10];
    hkbStateChooser* m_wrappedChooser; // +0x10
};

struct hkbStateChooser
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void chooseStateId();
};


void hkbStateChooserWrapper_selectCustomId(hkbStateChooserWrapper* apArg1)
{
    apArg1->m_wrappedChooser->chooseStateId();
}
}   // namespace ns_hkbStateChooserWrapper_selectCustomId

// @f4 0x142af97c0  Havok/behavior/behavior/classes/reflections/hkbStateChooserReflection.cpp:54
namespace ns_init_hkbStateChooserClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbStateChooserClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkbStateChooserClass()
{
    hkClass_ctor(hkbStateChooserClass, "hkbStateChooser", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbStateChooserClass

// @f4 0x142af9820  Havok/behavior/behavior/classes/reflections/hkbStateChooserReflection.cpp:86
extern unsigned char hkbStateChooserWrapper_Members[];
extern unsigned char hkbCustomIdSelectorClass[];
extern unsigned char hkbStateChooserWrapperClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbStateChooserWrapperClass()
{
    hkClass_ctor(hkbStateChooserWrapperClass, "hkbStateChooserWrapper", hkbCustomIdSelectorClass, 24, 0, 0, 0, 0, hkbStateChooserWrapper_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142af9890  Havok/behavior/behavior/classes/reflections/hkbStateChooserReflection.cpp:128
namespace ns_init_hkbStateChooserWrapperTypeInfo {
extern const char* hkbStateChooserWrapperTypeInfo;
extern const char* hkbStateChooserWrapperTypeInfo_m_scopedName;
extern void* hkbStateChooserWrapperTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbStateChooserWrapperTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbStateChooserWrapperTypeInfo_m_vtable;
extern unsigned __int64 hkbStateChooserWrapperTypeInfo_m_size;
void* getVtablehkbStateChooserWrapper();
void finishLoadedObjecthkbStateChooserWrapper(void* apObject);
void cleanupLoadedObjecthkbStateChooserWrapper(void* apObject);

void init_hkbStateChooserWrapperTypeInfo()
{
	void* pType = getVtablehkbStateChooserWrapper();
	hkbStateChooserWrapperTypeInfo = "hkbStateChooserWrapper";
	hkbStateChooserWrapperTypeInfo_m_scopedName = "!hkbStateChooserWrapper";
	hkbStateChooserWrapperTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbStateChooserWrapper;
	hkbStateChooserWrapperTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbStateChooserWrapper;
	hkbStateChooserWrapperTypeInfo_m_vtable = pType;
	hkbStateChooserWrapperTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbStateChooserWrapperTypeInfo
