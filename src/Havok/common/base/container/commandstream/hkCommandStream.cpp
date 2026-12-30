// Functions of Havok/common/base/container/commandstream/hkCommandStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "shared/Pointer.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hkCommand.h"

// @f4 0x1417696d0  Havok/common/base/container/commandstream/hkCommandStream.cpp:16
namespace ns_hkBlockStreamCommandWriter_ctor {
// src: PC_PDB_2019 0x1417696d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


struct hkBlockStream_hkCommand_Writer
{
    hkBlockStream_hkCommand_Writer() : unk00(0) {}

    uint64_t unk00;   // 00
    uint8_t pad08[0x20];
};

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    hkBlockStreamCommandWriter();

    hkBlockStream_hkCommand_Writer m_writer;   // 10 hkBlockStream<hkCommand>::Writer
};

hkBlockStreamCommandWriter::hkBlockStreamCommandWriter()
    : m_writer()
{
}
}   // namespace ns_hkBlockStreamCommandWriter_ctor

// @f4 0x141769700  Havok/common/base/container/commandstream/hkCommandStream.cpp:35
namespace ns_hkBlockStreamCommandWriter_exec {
struct hkBlockStreamCommandWriter;
struct Object3;
struct Object4;


struct hkBlockStreamCommandWriter
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    int m10;
    int m14;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object3*, hkCommand*);

void hkBlockStreamCommandWriter_exec(hkBlockStreamCommandWriter* apThis, hkCommand* command)
{
    Object3* sub = (Object3*)&apThis->m10;
    void* value5;
    int value6;
    if (((int)(sub->m10 + (&command->m_sizePaddedTo16)[0])) <= 0xfe0)
    {
        value5 = (uint8_t*)&sub->m8->m20 + (__int64)sub->m10;
        value6 = command->m_sizePaddedTo16;
    }
    else
    {
        int value2 = command->m_sizePaddedTo16;
        void* result = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(sub, command);
        value5 = result;
        value6 = value2;
    }
    if ((value6 >> 2) > 0)
    {
        hkCommand* cur = command;
        __int64 base = (uint8_t*)value5 - (uint8_t*)command;
        unsigned __int64 cur2 = (unsigned int)(value6 >> 2);
        do
        {
            (*(int*)((uint8_t*)cur + 4 + base + -0x4)) = (*(int*)&cur->m_sizePaddedTo16);
            cur = (hkCommand*)((uint8_t*)cur + 4);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    sub->m10 += value6;
    ++sub->m14;
}
}   // namespace ns_hkBlockStreamCommandWriter_exec

// @f4 0x141769780  Havok/common/base/container/commandstream/hkCommandStream.cpp:22
namespace ns_hkBlockStreamCommandWriter_append {
struct hkBlockStreamCommandWriter;
struct Object3;
struct Object4;


struct hkBlockStreamCommandWriter
{
    uint8_t pad0[0x10];
    unsigned char m10;
    void append(hkCommand* command);
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    int m10;
    int m14;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object3*, hkCommand*);

void hkBlockStreamCommandWriter::append(hkCommand* command)
{
    Object3* sub = (Object3*)&m10;
    void* value5;
    int value6;
    if (((int)(sub->m10 + (&command->m_sizePaddedTo16)[0])) <= 0xfe0)
    {
        value5 = (uint8_t*)&sub->m8->m20 + (__int64)sub->m10;
        value6 = command->m_sizePaddedTo16;
    }
    else
    {
        int value2 = command->m_sizePaddedTo16;
        void* result = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(sub, command);
        value5 = result;
        value6 = value2;
    }
    if ((value6 >> 2) > 0)
    {
        hkCommand* cur = command;
        __int64 base = (uint8_t*)value5 - (uint8_t*)command;
        unsigned __int64 cur2 = (unsigned int)(value6 >> 2);
        do
        {
            (*(int*)((uint8_t*)cur + 4 + base + -0x4)) = (*(int*)&cur->m_sizePaddedTo16);
            cur = (hkCommand*)((uint8_t*)cur + 4);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    sub->m10 += value6;
    ++sub->m14;
}
}   // namespace ns_hkBlockStreamCommandWriter_append

// @f4 0x141769950  Havok/common/base/container/commandstream/hkCommandStream.cpp:74
namespace ns_hkPrimaryCommandDispatcher_registerDispatcher {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    // Takes the new reference, drops the old one.
    __forceinline LocalHkRefPtr& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// src: reasoned name (stores a reference-counted pointer at an index)
void SetHavokReference(LocalHkRefPtr* references, int type, hkReferencedObject* dispatcher)
{
    references[type] = dispatcher;
}
}   // namespace ns_hkPrimaryCommandDispatcher_registerDispatcher

// @f4 0x1417699f0  Havok/common/base/container/commandstream/hkCommandStream.cpp:80
namespace ns_hkPrimaryCommandDispatcher_exec {
// src: reasoned; a message whose byte at +3 selects the handler
struct Message {
    unsigned char unk00[3];
    unsigned char kind;  // 03
};

class hkSecondaryCommandDispatcher {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void* exec(const Message* message);
};

struct hkPrimaryCommandDispatcher {
    hkSecondaryCommandDispatcher* handlers[1];
    void* exec(const Message* message) const;
};

// src: reasoned; passes the message to slot 4 of the handler its kind selects. Name unknown.
void* hkPrimaryCommandDispatcher::exec(const Message* command) const
{
    return handlers[command->kind]->exec(command);
}
}   // namespace ns_hkPrimaryCommandDispatcher_exec

// @f4 0x141769a10  Havok/common/base/container/commandstream/hkCommandStream.cpp:86
namespace ns_hkPrimaryCommandDispatcher_print {
// src: reasoned; a message whose byte at +3 selects the handler
struct Message {
    unsigned char unk00[3];
    unsigned char kind;  // 03
};

class hkSecondaryCommandDispatcher {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void* exec(const Message* message);
    virtual void* print(const Message* message);
};

struct hkPrimaryCommandDispatcher {
    hkSecondaryCommandDispatcher* handlers[1];
    void* print(const Message* message) const;
};

// src: reasoned; passes the message to slot 5 of the handler its kind selects. Name unknown.
void* hkPrimaryCommandDispatcher::print(const Message* command) const
{
    return handlers[command->kind]->print(command);
}
}   // namespace ns_hkPrimaryCommandDispatcher_print

// @f4 0x141769a20
namespace ns_ErrorCommandDispatcher_ctor {
struct ErrorCommandDispatcher
{
	void** pVtable;
	unsigned int m_memSizeAndRefCount;
};
extern void* ErrorCommandDispatcher_vftable[];

ErrorCommandDispatcher* ErrorCommandDispatcher_ctor(ErrorCommandDispatcher* apThis)
{
	apThis->m_memSizeAndRefCount = 0xffff0001;
	apThis->pVtable = ErrorCommandDispatcher_vftable;
	return apThis;
}
}   // namespace ns_ErrorCommandDispatcher_ctor

// @f4 0x141769a40
Pointer* hkBlockStream_Writer_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x141769a50
namespace ns_ErrorCommandDispatcher_dtor {
struct ErrorCommandDispatcher {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char hkBaseObject_vftable;

void ErrorCommandDispatcher_dtor(ErrorCommandDispatcher* self)
{
    self->vptr = &hkBaseObject_vftable;
}
}   // namespace ns_ErrorCommandDispatcher_dtor

// @f4 0x141769a60
// Does nothing (an empty override or callback).
void hkBlockStream_Writer_dtor()
{
}

// @f4 0x141769a70
namespace ns_hkBlockStreamCommandWriter_dtor {
// src: RTTI
class hkBaseObject
{
public:
    hkBaseObject() {}
    virtual ~hkBaseObject();

    void hkBlockStreamCommandWriter_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void hkBaseObject::hkBlockStreamCommandWriter_dtor()
{
    this->hkBaseObject::hkBaseObject();
}
}   // namespace ns_hkBlockStreamCommandWriter_dtor

// @f4 0x141769a80  Havok/common/base/container/commandstream/hkCommandStream.h:86
namespace ns_hkBlockStreamCommandWriter_operator_delete {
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
void hkBlockStreamCommandWriter_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkBlockStreamCommandWriter_operator_delete

// @f4 0x141769af0
namespace ns_ErrorCommandDispatcher_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI ErrorCommandDispatcher; REASONED destroys the object and conditionally releases its storage.
void* DeleteErrorCommandDispatcher(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_ErrorCommandDispatcher_scalar_deleting_dtor

// @f4 0x141769b50
namespace ns_hkBlockStreamCommandWriter_scalar_deleting_dtor {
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
}   // namespace ns_hkBlockStreamCommandWriter_scalar_deleting_dtor

// @f4 0x141769bb0  Havok/common/base/container/commandstream/hkCommandStream.cpp:48
class ErrorCommandDispatcher;

void ErrorCommandDispatcher_exec(ErrorCommandDispatcher*)
{
}

// @f4 0x141769bc0  Havok/common/base/container/commandstream/hkCommandStream.cpp:52
class ErrorCommandDispatcher;

void ErrorCommandDispatcher_print(ErrorCommandDispatcher*)
{
}

// @f4 0x141769bd0  Havok/common/base/container/blockstream/hkblockstream.inl:96
namespace ns_hkBlockStream_Writer_reserve {
void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(void* buffer, int size);

struct Buffer {
    void* unk00;      // 00
    char* data;       // 08
    int used;         // 10
};

// src: reasoned; the next free spot in the inline 0xfe0-byte block, or hkBlockStreamBase_Writer_allocateAndAccessNewBlock when it would overflow. Name unknown.
void* hkBlockStream_Writer_reserve(Buffer* buffer, int numBytes)
{
    long long used = buffer->used;
    if ((int)used + numBytes <= 0xfe0) {
        return buffer->data + 0x20 + used;
    }
    return hkBlockStreamBase_Writer_allocateAndAccessNewBlock(buffer, numBytes);
}
}   // namespace ns_hkBlockStream_Writer_reserve

// @f4 0x142ae1a40  Havok/common/base/container/commandstream/hkCommandStream.cpp:55
void atexit_g_errorDispatcher();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object g_errorDispatcher is statically initialised with the ErrorCommandDispatcher vtable)
// Registers the exit-time destructor of that ErrorCommandDispatcher object.
int RegisterExitDestructor_ErrorCommandDispatcher()
{
    return atexit_atonexit(atexit_g_errorDispatcher);
}

// @f4 0x142bfca80
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkBaseObject_vftable;
extern void* g_errorDispatcher;

void atexit_g_errorDispatcher()
{
    g_errorDispatcher = &hkBaseObject_vftable;
}
