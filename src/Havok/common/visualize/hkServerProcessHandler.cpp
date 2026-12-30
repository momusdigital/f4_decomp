// Functions of Havok/common/visualize/hkServerProcessHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"
#include <cstdint>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "havok_base.h"
#include "types/hkStreamReader.h"
#include "types/hkProcessContext.h"
#include "types/hkProcessHandler.h"

// @f4 0x141a775e0  Havok/common/visualize/hkServerProcessHandler.cpp:32
namespace ns_hkServerProcessHandler_dtor {
class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler() throw() {}
};

class hkProcessHandler
{
public:
    virtual ~hkProcessHandler() throw() {}
};

class hkProcess
{
public:
    virtual ~hkProcess() throw() {}
    int m_id;                         // 20
    bool m_selected;                  // 24
    hkStreamReader* m_inStream;       // 28
    hkStreamWriter* m_outStream;      // 30
    hkDebugDisplayHandler* m_displayHandler;   // 38
    hkProcessHandler* m_processHandler;           // 40
};

void hkMultiMap_dtor_hkMultiMapOperations(hkMultiMap<hkUlong, hkUlong>* map);

class hkCommandRouter : public hkBaseObject
{
public:
    struct HandlerMap : public hkMultiMap<hkUlong, hkUlong>
    {
        ~HandlerMap() throw() { hkMultiMap_dtor_hkMultiMapOperations(this); }
    };
    void* m_owner;   // 50
    HandlerMap m_handlers;   // 58
    void* m_reserved;   // 68
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    virtual ~hkServerProcessHandler() throw();
    hkCommandRouter m_commandRouter;
    hkArray<hkProcess*, hkContainerHeapAllocator> m_processList;
    hkArray<hkProcessContext*, hkContainerHeapAllocator> m_contexts;
};

// src: PC_PDB_2019 0x141a775e0
hkServerProcessHandler::~hkServerProcessHandler() throw()
{
    for (int i = m_processList.getSize() - 1; i >= 0; i--) {
        hkProcess* p = m_processList[i];
        m_processList.removeAt(i);
        delete p;
    }
    delete m_inStream;
    delete m_outStream;
    delete m_displayHandler;
}
}   // namespace ns_hkServerProcessHandler_dtor

// @f4 0x141a77750  Havok/common/visualize/hkServerProcessHandler.cpp:48
namespace ns_hkServerProcessHandler_getConsumableCommands {
class hkServerProcessHandler;
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char cmds[];

void* hkServerProcessHandler_getConsumableCommands(hkServerProcessHandler* apArg1, Object* commands, Object2* numCommands)
{
    commands->m0 = cmds;
    numCommands->m0 = 2;
    return cmds;
}
}   // namespace ns_hkServerProcessHandler_getConsumableCommands

// @f4 0x141a77770  Havok/common/visualize/hkServerProcessHandler.cpp:54
namespace ns_hkServerProcessHandler_consumeCommand {


class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elementSize, int count);
    hkBool isOk() const;
};


class hkProcessHandler
{
public:
    virtual ~hkProcessHandler();
    virtual void registerProcess();
    virtual void getProcessId();
    virtual void getProcessName();
    virtual void getProcessByName();
    virtual void getProcessesByType();
    virtual void slot6();
    virtual hkResult selectProcess(int id);       // 0x38
    virtual hkResult deselectProcess(int id);     // 0x40
};

class hkProcess
{
public:
    virtual ~hkProcess();
    virtual void getProcessTag();
    virtual void getType();
    virtual void getConsumableCommands();
    virtual void consumeCommand(unsigned char command);     // slot 4

    char pad08[8];
    hkIArchive* m_inStream;     // 0x10
    char pad18[0x18];
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    virtual void consumeCommand(unsigned char command);

    char pad48[0x48 - 0x30];
};

// src: PC_PDB_2019 0x141a77770
void hkServerProcessHandler::consumeCommand(unsigned char command)
{
    switch (command)
    {
    case 0xc2:
    {
        int id;
        m_inStream->readArrayGeneric(&id, 4, 1);
        if (m_inStream->isOk())
            selectProcess(id);
        break;
    }
    case 0xc3:
    {
        int id;
        m_inStream->readArrayGeneric(&id, 4, 1);
        if (m_inStream->isOk())
            deselectProcess(id);
        break;
    }
    }
}
}   // namespace ns_hkServerProcessHandler_consumeCommand

// @f4 0x141a77820  Havok/common/visualize/hkServerProcessHandler.cpp:164
namespace ns_hkServerProcessHandler_registerProcess {
struct hkResult
{
    int m_enum;
};

namespace hkString
{
    int strLen(const char* s);
}

class hkOArchive
{
public:
    int writeRaw(const void* buf, int nbytes);
};
void hkOArchive_write8u(hkOArchive* a, unsigned char v);
void hkOArchive_write16u(hkOArchive* a, unsigned short v);
void hkOArchive_write32(hkOArchive* a, unsigned int v);

class hkServerProcessHandler
{
public:
    virtual void slot0();
    virtual hkResult registerProcess(const char* name, int id);

    char pad08[0x18];
    hkOArchive* m_outStream;    // 0x20
};

// src: PC_PDB_2019 0x141a77820
hkResult hkServerProcessHandler::registerProcess(const char* name, int id)
{
    int len = hkString::strLen(name);
    if (len > 0xffff)
        len = 0xffff;
    hkOArchive_write32(m_outStream, len + 7);
    hkOArchive_write8u(m_outStream, 0xc0);
    hkOArchive_write32(m_outStream, id);
    hkOArchive_write16u(m_outStream, (unsigned short)len);
    m_outStream->writeRaw(name, len);
    hkResult r;
    r.m_enum = 0;
    return r;
}
}   // namespace ns_hkServerProcessHandler_registerProcess

// @f4 0x141a778d0  Havok/common/visualize/hkServerProcessHandler.cpp:198
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint64_t);

uint32_t * hkServerProcessHandler_selectProcess(int64_t argument1,uint32_t *argument2,uint32_t argument3)
{
  hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(5));
  hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint8_t)(0xc1));
  hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(argument3));
  *argument2 = 0;
  return argument2;
}

// @f4 0x141a77930  Havok/common/visualize/hkServerProcessHandler.cpp:80
namespace ns_hkServerProcessHandler_createProcess {
struct hkResult {
    int m_enum;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, uint32_t itemSize);
extern "C" uint8_t hkContainerHeapAllocator_s_alloc;
struct hkArrayPtr {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(void* const& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(void*));
        m_data[m_size++] = e;
    }
};

struct hkObjectBase {
    virtual void LocalUnk00();
    uint64_t unk08;
};

struct hkHandlerBase {
    virtual void LocalUnk00();
    virtual void LocalUnk08();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual void LocalUnk20();
    virtual void LocalUnk28();
    virtual void dispatch(uint32_t* info, uint32_t tag);
    virtual hkResult createProcess(int id);
};

struct hkProcessBase {
    virtual void LocalUnk00();
    void* unk08;
    void* value18;
    void* value20;
    void* value28;
    uint64_t unk28;
};

struct hkCommandRouter {
    uint64_t unk00, unk08, unk10, unk18, unk20;
};

struct hkServerProcessHandler : public hkObjectBase, public hkHandlerBase, public hkProcessBase {
    virtual hkResult createProcess(int id);

    hkCommandRouter m_commandRouter;
    hkArrayPtr m_processList;
    uint64_t m_contexts;
};

struct hkProcess {
    virtual void LocalUnk00();
    virtual void LocalUnk08();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual void LocalUnk20();
    virtual void LocalUnk28();
    virtual void finalize();

    void* unk08;
    void* m_inStream;
    void* m_outStream;
    void* m_displayHandler;
    void* m_processHandler;
};

extern "C" {
extern void* hkSingleton_hkProcessFactory_s_instance;
int hkServerProcessHandler_findProcessByTag(hkServerProcessHandler* handler, uint32_t tag);
void* hkProcessFactory_createProcess_int(void* global, uint32_t tag, void* field);
void hkCommandRouter_registerProcess(void* state, void* object);
}

// src: PC_PDB_2019 0x141a77930
hkResult hkServerProcessHandler::createProcess(int id)
{
    hkResult status;

    if (hkServerProcessHandler_findProcessByTag(this, id) >= 0) {
        status.m_enum = 0;
        return status;
    }

    void* storage = hkProcessFactory_createProcess_int(hkSingleton_hkProcessFactory_s_instance, id, &m_contexts);

    if (storage != 0) {
        hkProcess* created = (hkProcess*)storage;
        created->m_inStream = value18;
        created->m_outStream = value20;
        void* owner = 0;
        if (this) owner = static_cast<hkHandlerBase*>(this);
        created->m_processHandler = owner;
        created->m_displayHandler = value28;

        m_processList.pushBack(created);

        hkCommandRouter_registerProcess(&m_commandRouter, created);
        created->finalize();

        uint32_t info;
        dispatch(&info, id);

        status.m_enum = 0;
    } else {
        status.m_enum = 1;
    }
    return status;
}
}   // namespace ns_hkServerProcessHandler_createProcess

// @f4 0x141a77a40  Havok/common/visualize/hkServerProcessHandler.cpp:119
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkServerProcessHandler_deleteProcess {
// src: PC_PDB_2019 0x141a77a40


#define HK_FORCE_INLINE __forceinline

typedef unsigned long long hkUint64;

namespace hkMemUtil {
    // Copies one SIZE-byte element.
    template <unsigned int SIZE, unsigned int ALIGN>
    HK_FORCE_INLINE void memCpyOneAligned(void* dst, const void* src) {
        for (unsigned int i = 0; i < SIZE / sizeof(hkUint64); ++i) {
            dst[i] = src[i];
        }
    }
}


class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcess {
public:
    virtual ~hkProcess();

    void* pUnknown08;
    hkDisplaySerializeIStream* pUnknown10;
    hkDisplaySerializeOStream* pUnknown18;
    hkDebugDisplayHandler* pUnknown20;
    void* pUnknown28;
};


class hkCommandRouter {
public:
    void unregisterProcess(hkProcess* p);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess {
public:
    virtual hkResult createProcess(int tag);
    virtual hkResult deleteProcess(int id);

protected:
    int findProcessByTag(int tag);

public:
    hkCommandRouter m_commandRouter;
    hkArray<hkProcess*, hkContainerHeapAllocator> m_processList;
    hkArray<hkProcessContext*, hkContainerHeapAllocator> m_contexts;
};

// Removes the process with the given tag from the process list and the command router, then deletes it.
hkResult hkServerProcessHandler::deleteProcess(int id) {
    int index = findProcessByTag(id);
    if (index >= 0) {
        hkProcess* p = m_processList[index];
        m_processList.removeAt(index);
        m_commandRouter.unregisterProcess(p);
        if (p) {
            delete p;
        }
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkServerProcessHandler_deleteProcess
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141a77af0  Havok/common/visualize/hkServerProcessHandler.cpp:136
namespace ns_hkServerProcessHandler_getProcessByName {
typedef uint64_t (*Callback0R)(void);
extern uint64_t hkServerProcessHandler_findProcessByTag(uint64_t, uint32_t);

uint64_t hkServerProcessHandler_getProcessByName(int64_t *self)
{
  int value1;

  value1 = (int32_t)(((Callback0R)(*(uint64_t *)(*self + 0x10)))());
  if (value1 != -1) {
    value1 = (int)hkServerProcessHandler_findProcessByTag((uint64_t)(self + -2), (uint32_t)(value1));
    if (value1 != -1) {
      return *(uint64_t *)(self[0xc] + (int64_t)value1 * 8);
    }
  }
  return 0;
}
}   // namespace ns_hkServerProcessHandler_getProcessByName

// @f4 0x141a77b40  Havok/common/visualize/hkServerProcessHandler.cpp:151
namespace ns_hkServerProcessHandler_getProcessesByType {
class hkProcess;
class hkProcessContext;

// Havok 2014.1 hkCommandRouter.h
class hkCommandRouter : public hkReferencedObject
{
	protected:
		hkPointerMultiMap< hkUint8, hkProcess* > m_commandMap;
		bool m_haveClientVersion;
};

// Havok 2014.1 hkProcessHandler.h
class hkProcessHandler
{
	public:
		virtual ~hkProcessHandler() {}
		virtual hkResult registerProcess(const char* name, int id) = 0;
		virtual int getProcessId(const char* name) = 0;
		virtual const char* getProcessName( int id ) = 0;
		virtual hkProcess* getProcessByName( const char* name ) = 0;
		virtual void getProcessesByType( int type, hkArray<hkProcess*>& processes ) = 0;
		virtual hkResult selectProcess(int id) = 0;
		virtual hkResult createProcess(int id) = 0;
		virtual hkResult deleteProcess(int id) = 0;
};

class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;

// Havok 2014.1 hkProcess.h
class hkProcess
{
	public:
		enum ProcessType
		{
			HK_PROCESS_TYPE_UNKNOWN = -1,
		};
		virtual ~hkProcess() {}
		virtual int getProcessTag() = 0;
		virtual ProcessType getType() const { return HK_PROCESS_TYPE_UNKNOWN; }

		hkBool m_selectable;
		hkDisplaySerializeIStream* m_inStream;
		hkDisplaySerializeOStream* m_outStream;
		hkDebugDisplayHandler* m_displayHandler;
		hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkServerProcessHandler.h
class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
	public:
		virtual hkResult registerProcess(const char* name, int tag);
		virtual hkResult selectProcess(int tag);
		virtual hkResult createProcess(int tag);
		virtual hkResult deleteProcess(int tag);
		virtual int getProcessId(const char* name);
		virtual const char* getProcessName( int tag );
		virtual hkProcess* getProcessByName( const char* name );
		virtual void getProcessesByType( int type, hkArray<hkProcess*>& processes );
		virtual int getProcessTag();

	protected:
		hkCommandRouter m_commandRouter;
		hkArray<hkProcess*> m_processList;
		hkArray<hkProcessContext*> m_contexts;
};

// src: PC_PDB_2019 0x141a77b40
void hkServerProcessHandler::getProcessesByType( int type, hkArray<hkProcess*>& processes )
{
	processes.clear();
	for (int i = 0; i < m_processList.getSize(); ++i)
	{
		if ( m_processList[i]->getType() == type )
		{
			processes.pushBack( m_processList[i] );
		}
	}
}
}   // namespace ns_hkServerProcessHandler_getProcessesByType

// @f4 0x141a77bf0  Havok/common/visualize/hkServerProcessHandler.cpp:210
namespace ns_hkServerProcessHandler_step {
class hkDisplaySerializeIStream;


class hkCommandRouter {
public:
    hkBool consumeCommands(hkDisplaySerializeIStream* stream);
};

class hkProcess {
public:
    virtual void f0() = 0;
    virtual void getProcessTag() = 0;
    virtual void getType() = 0;
    virtual void getConsumableCommands() = 0;
    virtual void consumeCommand() = 0;
    virtual void isOk() = 0;
    virtual void init() = 0;
    virtual void step(float frameTimeInMs) = 0;
};

struct ProcessList {
    hkProcess** m_data;
    int m_size;
    int m_capacity;
};

class hkServerDebugDisplayHandler {
public:
    virtual void g0() {}
    virtual void g1() {}
    virtual void g2() {}
    virtual void g3() {}
    virtual void g4() {}
    virtual void g5() {}
    virtual void g6() {}
    virtual void step(float frameTimeInMs) {}
};

struct DelegateHolder {
    char m_pad[0x10];
    hkServerDebugDisplayHandler m_base;
    char m_rest[0x30];
};

struct hkServerProcessHandler {
    char m_pad0[0x10];
    hkDisplaySerializeIStream* m_stream;
    char m_pad18[8];
    char* m_delegateField;
    char m_pad28[8];
    hkCommandRouter m_router;
    char m_pad31[0x27];
    ProcessList m_processes;
    char m_pad68[0x10];
};

void hkServerProcessHandler_step(hkServerProcessHandler* self, float frameTimeInMs)
{
    int count = self->m_processes.m_size - 1;
    for (int i = count; i >= 0; --i)
        self->m_processes.m_data[i]->step(frameTimeInMs);

    if (self->m_stream)
        self->m_router.consumeCommands(self->m_stream);

    DelegateHolder* holder = self->m_delegateField
        ? reinterpret_cast<DelegateHolder*>(self->m_delegateField - 0x40)
        : 0;
    holder->m_base.step(frameTimeInMs);
}
}   // namespace ns_hkServerProcessHandler_step

// @f4 0x141a77c80  Havok/common/visualize/hkServerProcessHandler.cpp:184
namespace ns_hkServerProcessHandler_registerAllAvailableProcesss {
struct hkResult
{
    int m_enum;
};


class hkProcess
{
public:
    virtual ~hkProcess();
    char pad08[0x10];
};

struct ProcessIdPair
{
    const char* m_name;
    char pad[0x10];
};

struct hkProcessFactory
{
    char pad[0x18];
    ProcessIdPair* m_entries;
    int m_size;
};

extern hkProcessFactory* hkSingleton_hkProcessFactory_s_instance;

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    char pad30[0x70 - 0x30];
    hkResult registerAllAvailableProcesss();
};

// src: PC_PDB_2019 0x141a77c80
hkResult hkServerProcessHandler::registerAllAvailableProcesss()
{
    hkProcessFactory* factory = hkSingleton_hkProcessFactory_s_instance;
    for (int i = 0; i < factory->m_size; i++)
    {
        registerProcess((const char*)((uintptr_t)factory->m_entries[i].m_name & ~(uintptr_t)1), i);
    }
    hkResult result;
    result.m_enum = 0;
    return result;
}
}   // namespace ns_hkServerProcessHandler_registerAllAvailableProcesss

// @f4 0x141a77d10  Havok/common/visualize/hkServerProcessHandler.cpp:108
namespace ns_hkServerProcessHandler_findProcessByTag {
struct hkProcess {
    virtual int unk00();
    virtual int getProcessTag();
};

struct hkServerProcessHandler {
    uint8_t unk00[0x70];
    hkProcess** items;
    int32_t count;
    int findProcessByTag(int id);
};

int hkServerProcessHandler::findProcessByTag(int tag)
{
    int64_t count = this->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        do {
            hkProcess* item = items[i];
            if (item->getProcessTag() == tag)
                return index;
            ++i;
            ++index;
        } while (i < count);
    }
    return -1;
}
}   // namespace ns_hkServerProcessHandler_findProcessByTag

// @f4 0x141a77d80  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkProcessContext(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}

// @f4 0x141a77e00  Havok/common/base/container/pointermultimap/hkpointermultimap.h:78
void hkMultiMap_ctor_uint64_hkMultiMapOperations(void*);

void* hkPointerMultiMap_unsigned_char_hkProcess_ctor(void* apArg1)
{
    hkMultiMap_ctor_uint64_hkMultiMapOperations(apArg1);
    return apArg1;
}

// @f4 0x141a77e20
namespace ns_hkCommandRouter_ctor {
struct hkCommandRouter;

struct hkCommandRouter
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char hkCommandRouter_vftable[];
void hkMultiMap_ctor_uint64_hkMultiMapOperations(void*);

void* hkCommandRouter_ctor(hkCommandRouter* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkCommandRouter_vftable;
    hkMultiMap_ctor_uint64_hkMultiMapOperations(&apArg1->m10);
    return apArg1;
}
}   // namespace ns_hkCommandRouter_ctor

// @f4 0x141a77e70
namespace ns_hkCommandRouter_dtor {
struct hkCommandRouter;

struct hkCommandRouter
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkMultiMap_dtor_hkMultiMapOperations(void*);

void* hkCommandRouter_dtor(hkCommandRouter* apArg1)
{
    hkMultiMap_dtor_hkMultiMapOperations(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkCommandRouter_dtor

// @f4 0x141a77eb0  Havok/common/visualize/serialize/hkDisplaySerializeIStream.h:26
namespace ns_hkDisplaySerializeIStream_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);


// src: PC_PDB_2019 (class)
class hkDisplaySerializeOStream {
public:
    static void* operator new(size_t nbytes);
};

// The class allocator: blocks come from the heap of the calling thread's router.
// src: PC_PDB_2019 0x141a77eb0
void* hkDisplaySerializeOStream::operator new(size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkDisplaySerializeIStream_operator_new

// @f4 0x141a77ee0  Havok/common/visualize/serialize/hkDisplaySerializeOStream.h:27
namespace ns_hkDisplaySerializeOStream_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkDisplaySerializeOStream_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkDisplaySerializeOStream_operator_new

// @f4 0x141a77f10  Havok/common/visualize/hkServerDebugDisplayHandler.h:20
namespace ns_hkServerDebugDisplayHandler_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkServerDebugDisplayHandler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkServerDebugDisplayHandler_operator_new

// @f4 0x141a77f40  Havok/common/visualize/hkCommandRouter.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkCommandRouter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a77f90  Havok/common/visualize/hkServerProcessHandler.h:31
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkServerProcessHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a77fe0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkProcessContext_hkContainerHeapAllocator_operator_assign {

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141a77fe0
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_hkProcessContext_hkContainerHeapAllocator_operator_assign

// @f4 0x141a780c0
namespace ns_hkCommandRouter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot


class hkMultiMap_dtor_hkMultiMapOperations_
{
public:
    ~hkMultiMap_dtor_hkMultiMapOperations_() throw();
    void* storage[2];
};

// src: PC_PDB_2019 0x141a780c0
class hkCommandRouter : public hkReferencedObject
{
public:
    void* hkCommandRouter_scalar_deleting_dtor(uint32_t flags);
    hkMultiMap_dtor_hkMultiMapOperations_ m_commandMap;   // 0x10
    bool m_haveClientVersion;                // 0x20
};

void* hkCommandRouter::hkCommandRouter_scalar_deleting_dtor(uint32_t flags)
{
    m_commandMap.~hkMultiMap_dtor_hkMultiMapOperations_();
    this->hkReferencedObject::~hkReferencedObject();
    if (flags & 1)
        operator delete(this, sizeof(hkCommandRouter));
    return this;
}
}   // namespace ns_hkCommandRouter_scalar_deleting_dtor

// @f4 0x141a78130
void operator_delete_BGSAIWorldLocation(void *object);

extern void *hkProcessHandler_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hkProcessHandler_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &hkProcessHandler_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}

// @f4 0x141a78160
namespace ns_hkServerProcessHandler_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141a78160
// Tears the server process handler down, then gives its block back to the heap allocator
// owned by the thread's memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index


class hkServerProcessHandler;

void* hkServerProcessHandler_scalar_deleting_dtor(hkServerProcessHandler* self, unsigned int flags);

class hkServerProcessHandler
{
    friend void* hkServerProcessHandler_scalar_deleting_dtor(hkServerProcessHandler* self, unsigned int flags);

public:
    // The reference count and, above it, the size the object was allocated with.
    unsigned short m_refCount;   // +0x08
    unsigned short m_memSize;    // +0x0a

    virtual ~hkServerProcessHandler();

protected:
    char m_baseTail[0x84];
};

void* hkServerProcessHandler_scalar_deleting_dtor(hkServerProcessHandler* self, unsigned int flags)
{
    self->hkServerProcessHandler::~hkServerProcessHandler();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hkServerProcessHandler);
        unsigned short recorded = self->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace ns_hkServerProcessHandler_scalar_deleting_dtor

// @f4 0x141a781c0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkProcess_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkProcess;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a781c0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkProcess*>::_pushBack(hkMemoryAllocator& alloc, hkProcess* const& t);
}   // namespace ns_hkArrayBase_hkProcess_pushBack

// @f4 0x141a78240  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkProcessContext_copyFromArray {
// src: PC_PDB_2019 0x141a78240

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase* target(hkArrayBase* self, hkMemoryAllocator& alloc, const hkArrayBase& a) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < a.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = a.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = a.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = a.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkArrayBase_hkProcessContext_copyFromArray

// @f4 0x141a78300  Havok/common/visualize/hkServerProcessHandler.h:50
extern void* hkSingleton_hkProcessFactory_s_instance;
void hkProcessFactory_getProcessId(void*);

void hkServerProcessHandler_getProcessId()
{
    hkProcessFactory_getProcessId(hkSingleton_hkProcessFactory_s_instance);
}

// @f4 0x141a78310  Havok/common/visualize/hkServerProcessHandler.h:51
extern void* hkSingleton_hkProcessFactory_s_instance;
void hkProcessFactory_getProcessName(void*);

void hkServerProcessHandler_getProcessName()
{
    hkProcessFactory_getProcessName(hkSingleton_hkProcessFactory_s_instance);
}

// @f4 0x141a78320  Havok/common/visualize/hkServerProcessHandler.h:59
extern int hkServerProcessHandler_m_tag;

class hkServerProcessHandler {
public:
    virtual int getProcessTag();
};

// src: PC_PDB_2019 0x141a78320
int hkServerProcessHandler::getProcessTag() {
    return hkServerProcessHandler_m_tag;
}

// @f4 0x141a78330  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkProcess_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkProcess_hkContainerHeapAllocator_pushBack
