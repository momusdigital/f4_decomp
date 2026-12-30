// Functions of Havok/common/visualize/process/hkRemoteObjectProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141a8eff0  Havok/common/visualize/process/hkRemoteObjectProcess.cpp:18
struct CallbackHolder
{
    uint64_t unk00;
    void (*callback)(void* arg);
};

void hkRemoteObjectClientSideListener_sendObject(CallbackHolder* holder, void* arg)
{
    if (holder->callback != 0)
        holder->callback(arg);
}

// @f4 0x141a8f010  Havok/common/visualize/process/hkRemoteObjectProcess.cpp:27
namespace ns_hkRemoteObjectProcess_ctor {
extern "C" {
extern uint8_t hkRemoteObjectProcess_vftable_hkReferencedObject[];
extern uint8_t hkRemoteObjectProcess_vftable_hkProcess[];
}

struct hkReferencedObject
{
    void* volatile m_referencedObjectVftable;
    uint32_t volatile m_memSizeAndFlags;
};

struct hkProcess
{
    void* volatile m_processVftable;
    uint8_t volatile m_deleteOnRemove;
};

struct hkArray
{
    void* volatile m_data;
    uint32_t volatile m_size;
    uint32_t volatile m_capacity;
};

struct hkRemoteObjectProcess : hkReferencedObject, hkProcess
{
    __declspec(align(64)) hkArray m_listeners;

    hkRemoteObjectProcess* hkRemoteObjectProcess_ctor();
};

hkRemoteObjectProcess* hkRemoteObjectProcess::hkRemoteObjectProcess_ctor()
{
    m_memSizeAndFlags = 0xffff0001u;
    m_deleteOnRemove = (uint8_t)1;
    m_referencedObjectVftable = hkRemoteObjectProcess_vftable_hkReferencedObject;
    m_processVftable = hkRemoteObjectProcess_vftable_hkProcess;
    m_listeners.m_capacity = 0x80000000u;
    m_listeners.m_data = 0;
    m_listeners.m_size = 0;
    return this;
}
}   // namespace ns_hkRemoteObjectProcess_ctor

// @f4 0x141a8f050  Havok/common/visualize/process/hkRemoteObjectProcess.cpp:31
namespace ns_hkRemoteObjectProcess_dtor {
struct hkRemoteObjectProcess;
struct hkMemoryAllocator;

struct hkRemoteObjectProcess
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x28];
    void* m_listeners_m_data; // +0x40
    int m_listeners_m_size; // +0x48
    int m_listeners_m_capacityAndFlags; // +0x4c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkProcess_vftable[];
extern unsigned char hkRemoteObjectProcess_vftable_hkReferencedObject[];
extern unsigned char hkRemoteObjectProcess_vftable_hkProcess[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkRemoteObjectProcess_dtor(hkRemoteObjectProcess* apArg1)
{
    apArg1->m0 = hkRemoteObjectProcess_vftable_hkReferencedObject;
    apArg1->m10 = hkRemoteObjectProcess_vftable_hkProcess;
    int value = (&apArg1->m_listeners_m_capacityAndFlags)[0];
    apArg1->m_listeners_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_listeners_m_data, (value & 0x3fffffff) * 8);
    }
    apArg1->m_listeners_m_data = 0;
    apArg1->m_listeners_m_capacityAndFlags = 0x80000000;
    apArg1->m10 = hkProcess_vftable;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkRemoteObjectProcess_dtor

// @f4 0x141a8f0d0  Havok/common/visualize/process/hkRemoteObjectProcess.cpp:39
namespace ns_hkRemoteObjectProcess_addListener {
class hkRemoteObjectServerSideListener;
// src: PC_PDB_2019 0x141a8f0d0

extern char hkContainerHeapAllocator_s_alloc;
extern void hkArrayUtil_reserveMore(void*, void*, int);

// A Havok array of pointers: data, size, and the capacity with its flag bits.
struct Array
{
    void* m_data;
    int m_size;
    int m_capacity;
};

// The listener owner: its listener array at +0x40.
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;
struct hkRemoteObjectProcess
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;
    Array m_listeners;  // 40
    void addListener(hkRemoteObjectServerSideListener* listener);
};

// Appends a listener pointer to the owner's array, growing it by one step first when it is full.
void hkRemoteObjectProcess::addListener(hkRemoteObjectServerSideListener* listener)
{
    Array& a = m_listeners;
    int n = a.m_capacity & 0x3fffffff;
    if (a.m_size == n)
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &a, 8);
    ((void**)a.m_data)[a.m_size] = listener;
    ++a.m_size;
}
}   // namespace ns_hkRemoteObjectProcess_addListener

// @f4 0x141a8f190  Havok/common/visualize/process/hkRemoteObjectProcess.cpp:53
namespace ns_hkRemoteObjectProcess_sendObject {
// src: PC_PDB_2019 0x141a8f190
class hkDisplaySerializeOStream;
class hkStructureLayout {
public:
  struct LayoutRules { int a; };
  hkStructureLayout(const LayoutRules& r);
  int m_rules;
};
class hkPlatformObjectWriter { public: class Cache; };
class hkObjectCopier { public: enum ObjectCopierFlagBits { FLAG_NONE = 0 }; };
class hkObjectSerialize {
public:
  static void writeObject(hkDisplaySerializeOStream* s, hkReferencedObject* o, bool a, bool b,
    hkStructureLayout layout, hkPlatformObjectWriter::Cache* c, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> f);
};
extern const hkStructureLayout::LayoutRules hkStructureLayout_MsvcWin32LayoutRules;
class hkRemoteObjectProcess {
public:
  enum SendObjectType { SEND_OBJECT_NEW };
  static void sendObject(hkDisplaySerializeOStream* stream, hkReferencedObject* object, SendObjectType objType);
};
void hkRemoteObjectProcess::sendObject(hkDisplaySerializeOStream* stream, hkReferencedObject* object, SendObjectType objType)
{
  if (stream && object) {
    hkObjectSerialize::writeObject(stream, object, true, objType == 0, hkStructureLayout(hkStructureLayout_MsvcWin32LayoutRules), 0,
      hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>(2));
  }
}
}   // namespace ns_hkRemoteObjectProcess_sendObject

// @f4 0x141a8f210  Havok/common/visualize/process/hkRemoteObjectProcess.cpp:35
struct Obj
{
    void hkRemoteObjectProcess_init();
};

void Obj::hkRemoteObjectProcess_init()
{
}

// @f4 0x141a8f220  Havok/common/visualize/process/hkRemoteObjectProcess.cpp:64
namespace ns_hkRemoteObjectProcess_getConsumableCommands {
class hkRemoteObjectProcess;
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

extern unsigned char remoteObject_cmds[];

void* hkRemoteObjectProcess_getConsumableCommands(hkRemoteObjectProcess* apArg1, Object* commands, Object2* numCommands)
{
    commands->m0 = remoteObject_cmds;
    numCommands->m0 = 1;
    return remoteObject_cmds;
}
}   // namespace ns_hkRemoteObjectProcess_getConsumableCommands

// @f4 0x141a8f400  Havok/common/visualize/process/hkRemoteObjectProcess.cpp:105
namespace ns_hkRemoteObjectProcess_create {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkRemoteObjectProcess_ctor(uint64_t);

int64_t hkRemoteObjectProcess_create(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x50));
  if (value1 != 0) {
    value1 = hkRemoteObjectProcess_ctor((uint64_t)(value1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace ns_hkRemoteObjectProcess_create

// @f4 0x141a8f450  Havok/common/visualize/process/hkRemoteObjectProcess.cpp:110
namespace ns_hkRemoteObjectProcess_registerProcess {
extern int hkRemoteObjectProcess_m_tag;
extern void* hkSingleton_hkProcessFactory_s_instance;
int hkProcessFactory_registerProcess(void*, const char*, void (*)());
void hkRemoteObjectProcess_create();

void hkRemoteObjectProcess_registerProcess()
{
    hkRemoteObjectProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_hkProcessFactory_s_instance, "RemoteObject", hkRemoteObjectProcess_create);
}
}   // namespace ns_hkRemoteObjectProcess_registerProcess

// @f4 0x141a8f500  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRemoteObjectServerSideListener_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a8f500)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkRemoteObjectServerSideListener_hkContainerHeapAllocator_dtor

// @f4 0x141a8f570  Havok/common/visualize/process/hkRemoteObjectProcess.h:64
namespace ns_hkRemoteObjectProcess_operator_new {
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

void hkRemoteObjectProcess_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkRemoteObjectProcess_operator_new

// @f4 0x141a8f5a0  Havok/common/visualize/process/hkRemoteObjectProcess.h:64
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkRemoteObjectProcess_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a8f60c
namespace ns_hkRemoteObjectProcess_vector_deleting_dtor {
struct hkRemoteObjectProcessPrimaryBase {
    virtual ~hkRemoteObjectProcessPrimaryBase();
    char pad[0x8];
};

struct hkRemoteObjectProcessSecondaryBase {
    virtual ~hkRemoteObjectProcessSecondaryBase();
};

class hkRemoteObjectProcess : public hkRemoteObjectProcessPrimaryBase, public hkRemoteObjectProcessSecondaryBase {
public:
    // src: RTTI 0x141a8f60c
    virtual ~hkRemoteObjectProcess();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<hkRemoteObjectProcess>();
}   // namespace ns_hkRemoteObjectProcess_vector_deleting_dtor

// @f4 0x141a8f620
namespace ns_hkRemoteObjectProcess_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkRemoteObjectProcess_dtor(void* self);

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
    hkRemoteObjectProcess_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkRemoteObjectProcess_scalar_deleting_dtor

// @f4 0x141a8f680  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRemoteObjectServerSideListener_clearAndDeallocate {

class hkRemoteObjectServerSideListener;

template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141a8f680
template <>
void hkArrayBase<hkRemoteObjectServerSideListener*>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hkRemoteObjectServerSideListener*));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkRemoteObjectServerSideListener_clearAndDeallocate

// @f4 0x141a8f6e0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRemoteObjectServerSideListener_pushBack {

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

class hkRemoteObjectServerSideListener;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a8f6e0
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

template void hkArrayBase<hkRemoteObjectServerSideListener*>::_pushBack(hkMemoryAllocator& alloc, hkRemoteObjectServerSideListener* const& t);
}   // namespace ns_hkArrayBase_hkRemoteObjectServerSideListener_pushBack

// @f4 0x141a8f740  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkRemoteObjectServerSideListener {
// src: PC_PDB_2019 0x140060630 (twin 0x141a8f740)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkRemoteObjectServerSideListener

// @f4 0x141a8f7b0  Havok/common/visualize/process/hkRemoteObjectProcess.h:95
namespace ns_hkRemoteObjectProcess_getProcessTag {
extern unsigned int hkRemoteObjectProcess_m_tag;
unsigned int hkRemoteObjectProcess_getProcessTag()
{
    return hkRemoteObjectProcess_m_tag;
}
}   // namespace ns_hkRemoteObjectProcess_getProcessTag

// @f4 0x141a8f7c0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkRemoteObjectServerSideListener_getSize {
// src: PC_PDB_2019 0x141a8f7c0  int hkArrayBase<hkRemoteObjectServerSideListener*>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkRemoteObjectServerSideListener_getSize

// @f4 0x141a8f7d0  Havok/common/base/container/array/hkarray.inl:236
namespace ns_hkArrayBase_hkRemoteObjectServerSideListener_indexOf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkRemoteObjectServerSideListener;

template <typename T>
class hkArrayBase
{
public:
    T** m_data;
    int m_size;
    int m_capacityAndFlags;

    int indexOf(T* const& value, int startIdx, int endIdx) const;
};

int hkArrayBase_hkRemoteObjectServerSideListener_indexOf(const hkArrayBase<hkRemoteObjectServerSideListener>* object, hkRemoteObjectServerSideListener* const& t, int startIdx, int endIdx)
{
    if (endIdx < 0)
        endIdx = object->m_size;

    int index = startIdx;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (object->m_data[i] == t)
            return i;
    }
    return -1;
}
}   // namespace ns_hkArrayBase_hkRemoteObjectServerSideListener_indexOf

// @f4 0x141a8f810  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkRemoteObjectServerSideListener {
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
}   // namespace ns_hkArray_pushBack_hkRemoteObjectServerSideListener
