// Functions of Havok/common/visualize/hkVisualDebugger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "fields/hkVisualDebugger.h"
#include "types/hkSocket.h"
#include "types/hkVisualDebuggerClient.h"
#include "types/hkProcessHandler.h"
#include "types/hkProcessContext.h"
#include "types/hkMemoryTrackStreamReader.h"

// @f4 0x1419c5450  Havok/common/visualize/hkVisualDebugger.cpp:193
namespace ns_hkVisualDebugger_capture_hkMemoryTrack {
typedef uint64_t vfunc_t(...);

extern uint8_t hkMemoryTrackStreamWriter_vftable;
extern uint8_t * hkContainerTempAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern int64_t * hkSingleton_hkError_s_instance;
void hkReferencedObject_removeReference(uint8_t *);
int hkError_messageReport(int, char *, char *, int);
uint8_t hkErrStream_ctor(uint8_t *, uint8_t *, int);
void hkErrStream_dtor(uint8_t *);
uint8_t * hkOstream_operator_shl_char_2(uint8_t *, char *);
uint8_t * hkOArchive_getStreamWriter(uint8_t *);
uint64_t hkMemoryTrackStreamReader_ctor(uint8_t *, uint8_t *, uint32_t, bool);
void hkVisualDebugger_createRequiredAndDefaultProcessList(uint8_t *, uint8_t *, uint8_t *);
void hkVisualDebugger_createClient(uint8_t *, uint8_t *, uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

inline bool IsOk(uint8_t *s) { uint8_t r[8]; return *(char *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)s + 0x20)))(s,r) != 0; }
struct StrArr {
    char *m_data; int m_size; int m_capacityAndFlags;
    StrArr(char *p, int size, int cap) : m_data(p), m_size(size), m_capacityAndFlags(cap | 0x80000000) {}
};
struct StrBuf {
    StrArr m_string; char m_storage[128];
    StrBuf() : m_string(m_storage, 0, 128) { m_string.m_size = 1; m_storage[0] = 0; }
};
void hkVisualDebugger_capture(uint8_t *self,uint8_t *outgoingMemory,uint8_t *incommingMemory)
{
    uint8_t * v1;
    uint8_t *this_00;
    uint8_t *this_01;
    uint8_t *this_02;
    uint8_t *streamWriter;
    uint8_t *clients_m_data;

    (*(vfunc_t *)(*(vfunc_t **)(*hkSingleton_hkError_s_instance + 0x50)))(hkSingleton_hkError_s_instance,0xbebefec4,"Capturing to memory stream");
    v1 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    this_00 = (uint8_t *)(**(vfunc_t **)(**(int64_t **)((int64_t)v1 + 0x58) + 8)) (*(int64_t **)((int64_t)v1 + 0x58),0x20);
    if (this_00 != (uint8_t *)0x0) {
        *(uint32_t *)(this_00 + 8) = 0xffff0001;
        *(uint8_t ***)this_00 = (uint8_t **)(&hkMemoryTrackStreamWriter_vftable);
        *(uint8_t **)(this_00 + 0x10) = outgoingMemory;
        *(uint32_t *)(this_00 + 0x18) = 1;
    }
    else {
        this_00 = (uint8_t *)0x0;
    }
    v1 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    this_01 = (uint8_t *)(**(vfunc_t **)(**(int64_t **)((int64_t)v1 + 0x58) + 8)) (*(int64_t **)((int64_t)v1 + 0x58),0x28);
    if (this_01 != (uint8_t *)0x0) {
        this_02 = (uint8_t *)hkMemoryTrackStreamReader_ctor(this_01,incommingMemory,hkMemoryTrackStreamReader::MEMORY_INPLACE,true);
    }
    else {
        this_02 = (uint8_t *)0x0;
    }
    if (this_00 != (uint8_t *)0x0) {
        if (IsOk(this_00) && (this_02 != (uint8_t *)0x0)) {
            if (IsOk(this_02)) {
                {
                    char reportBuf [512];
                    uint8_t ostr[32];
                    hkErrStream_ctor(ostr,(uint8_t *)(reportBuf),0x200);
                    hkOstream_operator_shl_char_2(ostr,"Capturing simulation state to memory stream.");
                    hkError_messageReport(-1,reportBuf,"hkVisualDebugger.cpp",200);
                    hkErrStream_dtor(ostr);
                }
                hkVisualDebugger_createClient(self,(uint8_t *)0x0,this_02,this_00);
                hkReferencedObject_removeReference(this_00);
                hkReferencedObject_removeReference(this_02);
                {
                clients_m_data = (uint8_t *)((int64_t)(((fields::hkVisualDebugger *)self)->m_clients_m_size + -1) * 0x10 + *(int64_t *)&((fields::hkVisualDebugger *)self)->m_clients_m_data);
                StrBuf viewerNames;
                hkVisualDebugger_createRequiredAndDefaultProcessList(self,clients_m_data,(uint8_t *)&viewerNames);
                {
                    char reportBuf [512];
                    uint8_t ostr[32];
                    hkErrStream_ctor(ostr,(uint8_t *)(reportBuf),0x200);
                    hkOstream_operator_shl_char_2(ostr,viewerNames.m_string.m_data);
                    hkError_messageReport(-1,reportBuf,"hkVisualDebugger.cpp",0xd5);
                    hkErrStream_dtor(ostr);
                }
                streamWriter = hkOArchive_getStreamWriter(*(uint8_t **)(*(int64_t *)(clients_m_data + 8) + 0x30));
                (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)streamWriter + 0x30)))(streamWriter);
                viewerNames.m_string.m_size = 0;
                if ((int)viewerNames.m_string.m_capacityAndFlags >= 0) {
                    (**(vfunc_t **)(hkContainerTempAllocator_s_alloc + 0x20)) (&hkContainerTempAllocator_s_alloc,viewerNames.m_string.m_data,viewerNames.m_string.m_capacityAndFlags & 0x3fffffff);
                }
                }
                goto LAB;
            }
        }
    }
    {
                    char reportBuf [512];
                    uint8_t ostr[32];
                    hkErrStream_ctor(ostr,(uint8_t *)(reportBuf),0x200);
                    hkOstream_operator_shl_char_2(ostr,"Could not create memory stream for writing.");
                    hkError_messageReport(-1,reportBuf,"hkVisualDebugger.cpp",0xdc);
                    hkErrStream_dtor(ostr);
                }
LAB:

    (*(void (**)(int64_t *))(*hkSingleton_hkError_s_instance + 0x58))(hkSingleton_hkError_s_instance);
    return;
}
}   // namespace ns_hkVisualDebugger_capture_hkMemoryTrack

// @f4 0x1419c5700  Havok/common/visualize/hkVisualDebugger.cpp:227
namespace ns_hkVisualDebugger_endCapture {
class hkServerProcessHandler;

struct hkVisualDebugger {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    hkVisualDebuggerClient* slots;
    uint32_t count;
    void endCapture();
};

void hkVisualDebugger_deleteClient(hkVisualDebugger* container, int index);

void hkVisualDebugger::endCapture()
{
    int index = static_cast<int>(count) - 1;
    for (; index >= 0; --index)
    {
        if (slots[index].m_socket == 0)
            hkVisualDebugger_deleteClient(this, index);
    }
}
}   // namespace ns_hkVisualDebugger_endCapture

// @f4 0x1419c5760  Havok/common/visualize/hkVisualDebugger.cpp:76
namespace ns_hkVisualDebugger_shutdown {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkError;
struct hkVisualDebugger;
struct hkSocket;

struct hkError
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void message();
    virtual void setEnabled();
    virtual void isEnabled();
    virtual void setMinimumMessageLevel();
    virtual void getMinimumMessageLevel();
    virtual void enableAll();
    virtual void* sectionBegin(int, const char*);
    virtual void sectionEnd();
};

struct hkVisualDebugger
{
    void shutdown();
    uint8_t pad0[0x10];
    hkSocket* m_server; // +0x10
    uint8_t pad18[0x10];
    int m_clients_m_size; // +0x28
};

struct hkSocket
{
    virtual void* vf0(int);
};

extern hkError* hkSingleton_hkError_s_instance;
void* hkError_messageReport(int, void*, const char*, int);
void* hkErrStream_ctor(void*, void*, int);
void* hkErrStream_dtor(void*);
void* hkOstream_operator_shl_char_2(void*, const char*);
void* hkVisualDebugger_deleteClient(void*, int);
void* hkVisualDebugger_writeStep(void*, int, float);

// src: PC_PDB_2019 0x1419c5760
void hkVisualDebugger::shutdown()
{
    hkSingleton_hkError_s_instance->sectionBegin(0x1293adef, "Shutting down Visual Debugger..");
    int value10 = this->m_clients_m_size - 1;
    {
        unsigned char reportBuf[512];
        unsigned char ostr[32];
        if (((int)(this->m_clients_m_size - 1)) >= 0)
        {
            int value2 = this->m_clients_m_size - 1;
            int cur = value2;
            do
            {
                hkVisualDebugger_writeStep(this, cur, 0.0f);
                hkVisualDebugger_deleteClient(this, cur);
                hkErrStream_ctor(ostr, reportBuf, 0x200);
                hkOstream_operator_shl_char_2(ostr, "Client deleted.");
                hkError_messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 0x56);
                hkErrStream_dtor(ostr);
                cur = cur - 1;
            } while ((cur) >= 0);
            value10 = cur;
        }
        if (this->m_server != 0)
        {
            this->m_server->vf0(1);
            this->m_server = 0;
            hkErrStream_ctor(ostr, reportBuf, 0x200);
            hkOstream_operator_shl_char_2(ostr, "Server deleted.");
            hkError_messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 0x5d);
            hkErrStream_dtor(ostr);
        }
    }
    hkSingleton_hkError_s_instance->sectionEnd();
}
}   // namespace ns_hkVisualDebugger_shutdown

// @f4 0x1419c5880  Havok/common/visualize/hkVisualDebugger.cpp:382
namespace ns_hkVisualDebugger_clearDefaultAndRequiredProcesses {


class hkVisualDebugger {
public:
    void clearDefaultAndRequiredProcesses();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_server;
    uint64_t unk18;
    uint64_t m_clients_m_data;
    uint64_t unk28;
    uint64_t m_contexts_m_data;
    uint64_t unk38;
    uint64_t m_trackedObjects_m_data;
    uint64_t unk48;
    uint64_t m_trackCallbacks_m_data;
    uint64_t unk58;
    uint64_t m_trackCallbackHandles_m_data;
    uint64_t unk68;
    uint64_t m_classReg;
    hkArray<hkStringPtr> m_defaultProcesses;    // 78
    hkArray<hkStringPtr> m_requiredProcesses;   // 88
};

// src: PC_PDB_2019 0x1419c5880
void hkVisualDebugger::clearDefaultAndRequiredProcesses() {
    m_defaultProcesses.clear();
    m_requiredProcesses.clear();
}
}   // namespace ns_hkVisualDebugger_clearDefaultAndRequiredProcesses

// @f4 0x1419c5910  Havok/common/visualize/hkVisualDebugger.cpp:388
namespace ns_hkVisualDebugger_addDefaultProcess {
struct hkVisualDebugger;
struct Object2;

struct hkVisualDebugger
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
    void addDefaultProcess(void* apArg2);
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_ctor(void*);
void hkStringPtr_operator_assign_char(void*, void*);
void hkArrayUtil_reserveMore(void*, Object2*, int);

void hkVisualDebugger::addDefaultProcess(void* processName)
{
    Object2* sub = (Object2*)&m78;
    if (sub->m8 == (sub->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, sub, 8);
    }
    if (((uint8_t*)sub->m0 + (__int64)sub->m8 * 8) != 0)
    {
        hkStringPtr_ctor((uint8_t*)sub->m0 + (__int64)sub->m8 * 8);
    }
    void* value4 = (uint8_t*)sub->m0 + (__int64)sub->m8 * 8;
    sub->m8 = sub->m8 + 1;
    hkStringPtr_operator_assign_char(value4, processName);
}
}   // namespace ns_hkVisualDebugger_addDefaultProcess

// @f4 0x1419c5af0  Havok/common/visualize/hkVisualDebugger.cpp:411
namespace ns_hkVisualDebugger_addRequiredProcess {
// src: RTTI
class Allocator;
struct ElementArray;
struct Element;

extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,ElementArray*,uint32_t);
void hkStringPtr_ctor(Element*);
void hkStringPtr_operator_assign_char(void* item, void* source);

struct Object {
    void* items;
    int32_t size;
    uint32_t capacityBits;
};

struct hkVisualDebugger {
    uint8_t unk00[0x88];
    Object array;
    void addRequiredProcess(void* source);
};

void hkVisualDebugger::addRequiredProcess(void* processName)
{
    Object* array = &this->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (ElementArray*)array, 8);

    void** slot = (void**)((char*)array->items + (int64_t)array->size * 8);
    if (slot != 0)
        hkStringPtr_ctor((Element*)slot);

    void** target = (void**)((char*)array->items + (int64_t)array->size * 8);
    int32_t newSize = array->size + 1;
    array->size = newSize;
    hkStringPtr_operator_assign_char(target, processName);
}
}   // namespace ns_hkVisualDebugger_addRequiredProcess

// @f4 0x1419c5b70  Havok/common/visualize/hkVisualDebugger.cpp:416
namespace ns_hkVisualDebugger_addTrackedObject {
// Havok 2014.1 hkVisualDebugger.h
struct hkVisualDebuggerClient
{
	class hkSocket* m_socket;
	class hkServerProcessHandler* m_processHandler;
};

struct hkVisualDebuggerTrackedObject
{
	void* m_ptr;
	const class hkClass* m_class;
	hkUlong m_tag;
};

typedef void (__cdecl* hkVisualDebuggerTrackedObjectCallback)(void* ptr, const hkClass* klass, hkBool wasAdded, hkUlong tagId, void* userCallbackHandle);

class hkProcessContext;

class hkVisualDebugger : public hkReferencedObject
{
public:
	void addTrackedObject(void* obj, const hkClass& klass, const char* group, hkUlong tagId);

protected:
	class hkSocket* m_server;
	bool s_SuppressPollForNewClients;
	hkArray<hkVisualDebuggerClient> m_clients;
	hkArray<hkProcessContext*> m_contexts;
	hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;
	hkArray<hkVisualDebuggerTrackedObjectCallback> m_trackCallbacks;
	hkArray<void*> m_trackCallbackHandles;
	const hkVtableClassRegistry* m_classReg;
};

// src: PC_PDB_2019 0x1419c5b70
void hkVisualDebugger::addTrackedObject(void* obj, const hkClass& klass, const char* group, hkUlong tagId)
{
	hkVisualDebuggerTrackedObject& to = m_trackedObjects.expandOne();
	to.m_ptr = obj;
	to.m_class = &klass;
	to.m_tag = tagId;

	for (int i = 0; i < m_trackCallbacks.getSize(); ++i)
	{
		(m_trackCallbacks[i])(obj, &klass, true, tagId, m_trackCallbackHandles[i]);
	}
}
}   // namespace ns_hkVisualDebugger_addTrackedObject

// @f4 0x1419c5c40  Havok/common/visualize/hkVisualDebugger.cpp:428
namespace ns_hkVisualDebugger_removeTrackedObject {
class hkClass;
typedef unsigned __int64 hkUlong;


// src: Havok (hkMemUtil::memCpyOneAligned: copy one element in aligned words)
namespace hkMemUtil
{
    template <int ELEMENTSIZE, int ALIGNMENT>
    void memCpyOneAligned(void* dst, const void* src)
    {
        int i = 0;
        do {
            reinterpret_cast<__int64*>(dst)[i] = reinterpret_cast<const __int64*>(src)[i];
        } while (++i < int(ELEMENTSIZE / sizeof(__int64)));
    }
}

// src: Havok (hkArray, the parts used here)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    void removeAt(int index)
    {
        m_size--;
        if (m_size != index)
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
    }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: Havok (hkVisualDebuggerTrackedObject)
struct hkVisualDebuggerTrackedObject
{
    void* m_ptr;              // 00
    const hkClass* m_class;   // 08
    hkUlong m_tag;            // 10
};

typedef void (__cdecl* hkVisualDebuggerTrackedObjectCallback)(void* ptr, const hkClass* klass, hkBool wasAdded, hkUlong tagId, void* userHandle);

// src: PC_PDB_2019 (hkVisualDebugger, fields this function uses)
class hkSocket;
class hkVisualDebugger
{
public:
    void removeTrackedObject(void* obj);

    void callTrackCallbacks(void* obj, const hkClass* klass, hkBool wasAdded, hkUlong tagId)
    {
        for (int c = 0; c < m_trackCallbacks.getSize(); ++c)
            (m_trackCallbacks[c])(obj, klass, wasAdded, tagId, m_trackCallbackHandles[c]);
    }

    void* m_vtable;                                                   // 00 hkReferencedObject
    unsigned int m_memSizeAndRefCount;                                // 08
    hkSocket* m_server;                                                   // 10
    bool s_SuppressPollForNewClients;                                 // 18
    hkArray<void*> m_clients;                                         // 20 hkVisualDebuggerClient, not used here
    hkArray<void*> m_contexts;                                        // 30
    hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;          // 40
    hkArray<hkVisualDebuggerTrackedObjectCallback> m_trackCallbacks;  // 50
    hkArray<void*> m_trackCallbackHandles;                            // 60
};

// src: PC_PDB_2019 0x1419c5c40
void hkVisualDebugger::removeTrackedObject(void* obj)
{
    for (int i = 0; i < m_trackedObjects.getSize(); ++i) {
        if (m_trackedObjects[i].m_ptr == obj) {
            m_trackedObjects.removeAt(i);

            callTrackCallbacks(obj, 0, false, 0);
            return;
        }
    }
}
}   // namespace ns_hkVisualDebugger_removeTrackedObject

// @f4 0x1419c5d30  Havok/common/visualize/hkVisualDebugger.cpp:134
namespace ns_hkVisualDebugger_createRequiredAndDefaultProcessList {
class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler {};
struct hkVisualDebuggerClient {
    hkSocket* m_socket;
    hkServerProcessHandler* m_processHandler;
};
class hkVisualDebugger : public hkReferencedObject {
    char serverAndContextState[104];
    hkArray<hkStringPtr> m_defaultProcesses;
    hkArray<hkStringPtr> m_requiredProcesses;
public:
    void createRequiredAndDefaultProcessList(hkVisualDebuggerClient&, hkStringBuf&);
};

// src: PC_PDB_2019 0x1419c5d30
void hkVisualDebugger::createRequiredAndDefaultProcessList(hkVisualDebuggerClient& vdbClient, hkStringBuf& viewerNames) {
    viewerNames = "Turning on the following viewers: [";
    for (int i = 0; i < m_requiredProcesses.getSize(); ++i) {
        int id = vdbClient.m_processHandler->getProcessId(m_requiredProcesses[i]);
        if (id >= 0) {
            viewerNames.appendJoin(" ", m_requiredProcesses[i]);
            vdbClient.m_processHandler->createProcess(id);
        }
    }
    for (int i = 0; i < m_defaultProcesses.getSize(); ++i) {
        int id = vdbClient.m_processHandler->getProcessId(m_defaultProcesses[i]);
        if (id >= 0 && m_requiredProcesses.indexOf(m_defaultProcesses[i]) == -1) {
            viewerNames.appendJoin(" ", m_defaultProcesses[i]);
            vdbClient.m_processHandler->createProcess(id);
        }
    }
    viewerNames += "]";
}
}   // namespace ns_hkVisualDebugger_createRequiredAndDefaultProcessList

// @f4 0x1419c6760  Havok/common/visualize/hkVisualDebugger.cpp:69
namespace ns_hkVisualDebugger_addContext {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hkVisualDebugger_addContext(int64_t self,int64_t *context)
{
  ((Callback2V)(*(uint64_t *)(*context + 0x10)))((uint64_t)(context), (uint64_t)(self));
  if (*(uint32_t *)&((fields::hkVisualDebugger *)self)->m_contexts_m_size == (*(uint32_t *)&((fields::hkVisualDebugger *)self)->m_contexts_m_capacityAndFlags & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(self + 0x30), (uint64_t)(8));
  }
  *(int64_t **)(*(int64_t *)&((fields::hkVisualDebugger *)self)->m_contexts_m_data + (int64_t)((fields::hkVisualDebugger *)self)->m_contexts_m_size * 8) = context;
  ((fields::hkVisualDebugger *)self)->m_contexts_m_size = ((fields::hkVisualDebugger *)self)->m_contexts_m_size + 1;
  return;
}
}   // namespace ns_hkVisualDebugger_addContext

// @f4 0x1419c6840  Havok/common/visualize/hkVisualDebugger.cpp:444
class hkClass;

extern "C" {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
}

class hkVisualDebugger : public hkReferencedObject {
public:
    typedef void (*TrackedObjectCallback)(void*, const hkClass*, hkBool, unsigned __int64, void*);

    uint8_t pad10[0x40];
    hkArray<TrackedObjectCallback> m_trackCallbacks;
    hkArray<void*> m_trackCallbackHandles;

    void addTrackedObjectCallback(TrackedObjectCallback callback, void* userHandle);
};

// src: PC_PDB_2019 0x1419c6840
void hkVisualDebugger::addTrackedObjectCallback(
    void (*callback)(void*, const hkClass*, hkBool, unsigned __int64, void*),
    void* userHandle)
{
    m_trackCallbacks._pushBack(hkContainerHeapAllocator_s_alloc, callback);
    m_trackCallbackHandles._pushBack(hkContainerHeapAllocator_s_alloc, userHandle);
}

// @f4 0x1419c68e0  Havok/common/visualize/hkVisualDebugger.cpp:450
namespace ns_hkVisualDebugger_removeTrackedObjectCallback {
class hkSocket;
class hkVisualDebugger : public hkReferencedObject
{
public:
    typedef void(__cdecl* TrackedObjectCallback)(void*, const hkClass*, hkBool, unsigned __int64, void*);

    void removeTrackedObjectCallback(TrackedObjectCallback callback);

    hkSocket* m_server;
    void* m_unk18;
    hkArrayBase<void*> m_clients;
    hkArrayBase<void*> m_contexts;
    hkArrayBase<void*> m_trackedObjects;
    hkArrayBase<TrackedObjectCallback> m_trackCallbacks;
    hkArrayBase<void*> m_trackCallbackHandles;
};

// src: PC_PDB_2019 0x1419c68e0
void hkVisualDebugger::removeTrackedObjectCallback(TrackedObjectCallback callback)
{
    int index = m_trackCallbacks.indexOf(callback);
    if (index >= 0)
    {
        m_trackCallbacks.removeAt(index);
        m_trackCallbackHandles.removeAt(index);
    }
}
}   // namespace ns_hkVisualDebugger_removeTrackedObjectCallback

// @f4 0x1419c6960  Havok/common/visualize/hkVisualDebugger.cpp:294
namespace ns_hkVisualDebugger_SupressPollForNewClient {
class hkVisualDebugger {
public:
    void SupressPollForNewClient(bool);
};

void hkVisualDebugger::SupressPollForNewClient(bool val)
{
    *(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x18) = val;
}
}   // namespace ns_hkVisualDebugger_SupressPollForNewClient

// @f4 0x1419c6970  Havok/common/visualize/hkVisualDebugger.cpp:240
namespace ns_hkVisualDebugger_deleteClient {

// Havok 2014.1 hkServerProcessHandler.h
class hkServerProcessHandler : public hkReferencedObject
{
};

// Havok 2014.1 hkVisualDebugger.h
struct hkVisualDebuggerClient
{
	class hkSocket* m_socket;
	class hkServerProcessHandler* m_processHandler;
};

struct hkVisualDebuggerTrackedObject
{
	void* m_ptr;
	const class hkClass* m_class;
	hkUlong m_tag;
};

typedef void (__cdecl* hkVisualDebuggerTrackedObjectCallback)(void* ptr, const hkClass* klass, hkBool wasAdded, hkUlong tagId, void* userCallbackHandle);


class hkVisualDebugger : public hkReferencedObject
{
public:

protected:
	void deleteClient(int i);

	class hkSocket* m_server;
	bool s_SuppressPollForNewClients;
	hkArray<hkVisualDebuggerClient> m_clients;
	hkArray<hkProcessContext*> m_contexts;
	hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;
	hkArray<hkVisualDebuggerTrackedObjectCallback> m_trackCallbacks;
	hkArray<void*> m_trackCallbackHandles;
	const hkVtableClassRegistry* m_classReg;
};

// src: PC_PDB_2019 0x1419c6970
void hkVisualDebugger::deleteClient(int i)
{
	hkVisualDebuggerClient& client = m_clients[i];
	if (client.m_processHandler)
	{
		client.m_processHandler->removeReference();
	}
	if (client.m_socket)
	{
		client.m_socket->removeReference();
	}
	m_clients.removeAt(i);
}
}   // namespace ns_hkVisualDebugger_deleteClient

// @f4 0x1419c6cb0  Havok/common/visualize/hkVisualDebugger.cpp:324
namespace ns_hkVisualDebugger_writeStep {
// src: PC_PDB_2019 0x1419c6cb0


class hkOArchive {
public:
    hkStreamWriter* getStreamWriter();
};

extern "C" {
    void hkOArchive_write32u(hkOArchive* archive, unsigned int val);
    void hkOArchive_write8u(hkOArchive* archive, unsigned char val);
    void hkOArchive_writeFloat32(hkOArchive* archive, float val);
}



class hkProcessHandler {
public:
    virtual ~hkProcessHandler();
};

class hkDisplaySerializeIStream;
class hkProcess {
public:
    virtual ~hkProcess();
    virtual int getProcessTag();
    virtual int getType();
    virtual void getConsumableCommands();
    virtual void consumeCommand();
    virtual bool isOk();
    virtual void init();
    virtual void step(float);

    bool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkOArchive* m_outStream;
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess {
};

class hkSocket;

struct hkVisualDebuggerClient {
    hkSocket* m_socket;
    hkServerProcessHandler* m_processHandler;
};


class hkVisualDebugger : public hkReferencedObject {
protected:
    void writeStep(int i, float t);

    hkSocket* m_server;
    bool s_SuppressPollForNewClients;
    hkArray<hkVisualDebuggerClient> m_clients;
};

void hkVisualDebugger::writeStep(int i, float t)
{
    hkVisualDebuggerClient& client = m_clients[i];
    if (client.m_processHandler->isOk())
    {
        hkOArchive* stream = client.m_processHandler->m_outStream;
        hkOArchive_write32u(stream, 5);
        hkOArchive_write8u(stream, 0);
        hkOArchive_writeFloat32(stream, t);
        stream->getStreamWriter()->flush();
    }
}
}   // namespace ns_hkVisualDebugger_writeStep

// @f4 0x1419c6fa0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkClass {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c6fa0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkClass

// @f4 0x1419c7000  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkProcess_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c7000)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_hkProcess_hkContainerHeapAllocator_dtor

// @f4 0x1419c7060  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkProcessContext_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkProcessContext;

// src: PC_PDB_2019 0x1419c7060
template <>
hkArray<hkProcessContext*, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_hkProcessContext_hkContainerHeapAllocator_dtor

// @f4 0x1419c70c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkVisualDebuggerClient_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c70c0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkVisualDebuggerClient_hkContainerHeapAllocator_dtor

// @f4 0x1419c7120  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkVisualDebuggerTrackedObject_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419c7120)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkVisualDebuggerTrackedObject_hkContainerHeapAllocator_dtor

// @f4 0x1419c71d0  Havok/common/visualize/hkServerProcessHandler.h:31
namespace ns_hkServerProcessHandler_operator_new {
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

void hkServerProcessHandler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkServerProcessHandler_operator_new

// @f4 0x1419c7200  Havok/common/visualize/hkVisualDebugger.h:73
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkVisualDebugger_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419c72c0
namespace ns_hkVisualDebugger_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkVisualDebugger_dtor(void* self);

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
    hkVisualDebugger_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkVisualDebugger_scalar_deleting_dtor

// @f4 0x1419c7320  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkClass {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_clearAndDeallocate_hkClass(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkClass

// @f4 0x1419c7380  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkProcess_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkProcess_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkProcess_clearAndDeallocate

// @f4 0x1419c73e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkProcessContext_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkProcessContext_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkProcessContext_clearAndDeallocate

// @f4 0x1419c7440  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkVisualDebuggerClient_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419c7440)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkVisualDebuggerClient_clearAndDeallocate

// @f4 0x1419c74a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkVisualDebuggerTrackedObject_clearAndDeallocate {
// src: PC_PDB_2019 0x1419c74a0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkVisualDebuggerTrackedObject_clearAndDeallocate

// @f4 0x1419c74f0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkVisualDebuggerClient_expandBy {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkSocket;
class hkServerProcessHandler;
struct hkVisualDebuggerClient {
    hkSocket* m_socket;
    hkServerProcessHandler* m_processHandler;
};

// src: PC_PDB_2019 0x1419c74f0
template <>
hkVisualDebuggerClient* hkArrayBase<hkVisualDebuggerClient>::_expandBy(hkMemoryAllocator& alloc, int n) {
    const int oldSize = m_size;
    _reserve(alloc, oldSize + n);
    m_size += n;
    return m_data + oldSize;
}
}   // namespace ns_hkArrayBase_hkVisualDebuggerClient_expandBy

// @f4 0x1419c7560  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkVisualDebuggerTrackedObject_expandOne {
// src: PC_PDB_2019 0x1419c7560
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkVisualDebuggerTrackedObject
{
	char m_pad[24];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419c7560
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkVisualDebuggerTrackedObject>;
}   // namespace ns_hkArrayBase_hkVisualDebuggerTrackedObject_expandOne

// @f4 0x1419c75b0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkStringPtr_expandOne {
struct hkStringPtr {
    uint64_t m_stringAndFlag;
};

struct ElementArray {
    hkStringPtr* items;
    int32_t count;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, ElementArray* array, uint32_t itemSize);
void hkStringPtr_ctor(hkStringPtr* element);

hkStringPtr* hkArrayBase_hkStringPtr_expandOne(ElementArray* array, void* alloc)
{
    if (array->count == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 8);

    hkStringPtr* slot = &array->items[array->count];
    if (slot != 0)
        hkStringPtr_ctor(slot);

    return &array->items[array->count++];
}
}   // namespace ns_hkArrayBase_hkStringPtr_expandOne

// @f4 0x1419c7610  Havok/common/base/container/array/hkarray.inl:400
namespace ns_hkArrayBase_hkProcess_insertAt {
// src: PC_PDB_2019 0x1419c7610
// hkArrayBase<hkProcess*>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

class hkProcess;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int index, T const* p, int numtoinsert)
{
	_spliceInto(alloc, index, 0, p, numtoinsert);
}

template void hkArrayBase<hkProcess*>::_insertAt(hkMemoryAllocator& alloc, int i, hkProcess* const* t, int count);
}   // namespace ns_hkArrayBase_hkProcess_insertAt

// @f4 0x1419c7630  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_void_cdecl_void_hkClass_hkBool_unsigned_int64_void_pushBack {
class hkMemoryAllocator;

class hkClass;

// src: PC_PDB_2019 (hkBool: a one-byte bool)
class hkBool
{
public:
	char m_bool;
};
typedef void (*hkFinishLoadedObjectFunction)(void* object, const hkClass* klass, hkBool flag, unsigned __int64 size, void* userData);

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419c7630
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, t);
	m_size++;
}

template void hkArrayBase<hkFinishLoadedObjectFunction>::_pushBack(hkMemoryAllocator& alloc, hkFinishLoadedObjectFunction const& e);
}   // namespace ns_hkArrayBase_void_cdecl_void_hkClass_hkBool_unsigned_int64_void_pushBack

// @f4 0x1419c7680  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkProcessContext_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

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

class hkProcessContext;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419c7680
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

template void hkArrayBase<hkProcessContext*>::_pushBack(hkMemoryAllocator& alloc, hkProcessContext* const& t);
}   // namespace ns_hkArrayBase_hkProcessContext_pushBack

// @f4 0x1419c76d0  Havok/common/base/container/array/hkarray.inl:76
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkProcess_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x1419c7720  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkVisualDebuggerClient_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419c7720
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkVisualDebuggerClient_reserve

// @f4 0x1419c7770  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_hkProcess_spliceInto {


namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x1419c7770
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkProcess;

template void hkArrayBase<hkProcess*>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkProcess* const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkProcess_spliceInto

// @f4 0x1419c78b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkClass {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c78b0)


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
}   // namespace ns_hkArray_clearAndDeallocate_hkClass

// @f4 0x1419c7910  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkProcess_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c7910)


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
}   // namespace ns_hkArray_hkProcess_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419c7970  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkProcessContext_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c7970)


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
}   // namespace ns_hkArray_hkProcessContext_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419c79d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkVisualDebuggerClient {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c79d0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkVisualDebuggerClient

// @f4 0x1419c7a30  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkVisualDebuggerTrackedObject {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419c7a30)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkVisualDebuggerTrackedObject

// @f4 0x1419c7a90  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkVisualDebuggerClient_hkContainerHeapAllocator_expandBy {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkVisualDebuggerClient
{
    uint64_t m_socket;
    uint64_t m_processHandler;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1419c7a90
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkVisualDebuggerClient* hkArray<hkVisualDebuggerClient, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkVisualDebuggerClient_hkContainerHeapAllocator_expandBy

// @f4 0x1419c7b00  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkVisualDebuggerTrackedObject_hkContainerHeapAllocator_expandOne {
class hkClass;

struct hkVisualDebuggerTrackedObject
{
    void* m_ptr;
    const hkClass* m_class;
    unsigned __int64 m_tag;
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1419c7b00
template <>
hkVisualDebuggerTrackedObject& hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkVisualDebuggerTrackedObject));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkVisualDebuggerTrackedObject_hkContainerHeapAllocator_expandOne

// @f4 0x1419c7c00  Havok/common/base/system/stopwatch/hkStopwatch.inl:94
extern uint64_t hkStopwatch_getTickCounter(void);
extern uint64_t hkStopwatch_getTicksPerSecond(void);
extern void hkStopwatch_divide64(uint64_t, uint64_t);

void hkStopwatch_getElapsedSeconds(int64_t *self)
{
  int64_t tickCounter;
  uint64_t ticksPerSecond;
  int64_t value3;

  value3 = self[1];
  if ((char)self[4] != '\0') {
    tickCounter = hkStopwatch_getTickCounter();
    value3 = value3 + (tickCounter - *self);
  }
  ticksPerSecond = hkStopwatch_getTicksPerSecond();
  hkStopwatch_divide64((uint64_t)(value3), (uint64_t)(ticksPerSecond));
  return;
}

// @f4 0x1419c7c40  Havok/common/base/system/stopwatch/hkStopwatch.inl:84
struct hkStopwatch {
    uint64_t m_ticks_at_start;
    uint64_t m_ticks_total;
    uint8_t unk10[0x10];
    uint8_t m_running_flag;
    uint64_t getElapsedTicks();
};

uint64_t hkStopwatch_getTickCounter();

uint64_t hkStopwatch::getElapsedTicks()
{
    uint64_t result = m_ticks_total;
    if (m_running_flag)
    {
        uint64_t now = hkStopwatch_getTickCounter();
        result = now - m_ticks_at_start + result;
    }
    return result;
}

// @f4 0x1419c7d90  Havok/common/base/container/array/hkarray.inl:236
namespace ns_hkArrayBase_hkStringPtr_indexOf {
// src: Havok (hkString)
namespace hkString
{
    int strCmp(const char* s1, const char* s2);
}


// src: PC_PDB_2019 (hkArrayBase<T>)
template <typename T>
class hkArrayBase
{
public:
    int indexOf(const T& t, int startIdx, int endIdx) const;

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 0x1419c7d90
template <typename T>
int hkArrayBase<T>::indexOf(const T& t, int startIdx, int endIdx) const
{
    if (endIdx < 0)
        endIdx = m_size;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (m_data[i] == t)
            return i;
    }
    return -1;
}

template int hkArrayBase<hkStringPtr>::indexOf(const hkStringPtr& t, int startIdx, int endIdx) const;
}   // namespace ns_hkArrayBase_hkStringPtr_indexOf

// @f4 0x1419c7e30  Havok/common/base/container/array/hkarray.h:355
namespace ns_hkArray_hkProcess_hkContainerHeapAllocator_insertAt {
// src: PC_PDB_2019 0x1419c7e30
// hkArray<hkProcess*, hkContainerHeapAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};


class hkProcess;

// The engine's allocator instances.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* a, int numElems)
{
	_insertAt(hkContainerHeapAllocator_s_alloc, i, a, numElems);
}

template void hkArray<hkProcess*, hkContainerHeapAllocator>::insertAt(int i, hkProcess* const* t, int count);
}   // namespace ns_hkArray_hkProcess_hkContainerHeapAllocator_insertAt

// @f4 0x1419c7e60  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkClass {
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
}   // namespace ns_hkArray_pushBack_hkClass

// @f4 0x1419c7ec0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkProcessContext_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkProcessContext_hkContainerHeapAllocator_pushBack

// @f4 0x1419c8070  Havok/common/base/container/array/hkarray.inl:215
namespace ns_hkArrayBase_hkStringPtr_removeAtAndCopy {

namespace hkMemUtil
{
    // Copies numBytes bytes, one 8-byte word at a time, from the lowest address up.
    inline void memCpy8(void* dst, const void* src, int numBytes)
    {
        unsigned __int64* d = static_cast<unsigned __int64*>(dst);
        const unsigned __int64* s = static_cast<const unsigned __int64*>(src);
        int word = 0;
        for (int i = 0; i < numBytes; i += 8)
        {
            d[word] = s[word];
            ++word;
        }
    }
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void removeAtAndCopy(int index);
};

// src: PC_PDB_2019 0x1419c8070
template <>
void hkArrayBase<hkStringPtr>::removeAtAndCopy(int index)
{
    m_data[index].~hkStringPtr();
    m_size--;
    // Shift the following elements down by one, keeping their order.
    hkMemUtil::memCpy8(m_data + index, m_data + index + 1, (m_size - index) * (int)sizeof(hkStringPtr));
}
}   // namespace ns_hkArrayBase_hkStringPtr_removeAtAndCopy

// @f4 0x1419c8110  Havok/common/base/system/stopwatch/hkStopwatch.inl:26
extern uint64_t hkStopwatch_getTickCounter(void);

void hkStopwatch_start(uint64_t *self)
{
  uint64_t tickCounter;

  *(uint8_t *)(self + 4) = 1;
  tickCounter = hkStopwatch_getTickCounter();
  *self = tickCounter;
  self[2] = tickCounter;
  return;
}

// @f4 0x1419c8130  Havok/common/base/system/stopwatch/hkStopwatch.inl:34
namespace ns_hkStopwatch_stop {
// src: PC_PDB_2019 0x1419c8130

__int64 hkStopwatch_getTickCounter();

class hkStopwatch
{
public:
    void stop();

private:
    unsigned __int64 m_ticks_at_start;
    unsigned __int64 m_ticks_total;
    unsigned __int64 m_ticks_at_split;
    unsigned __int64 m_split_total;
    bool m_running_flag;
    int m_num_timings;
    const char* m_name;
};

void hkStopwatch::stop()
{
    __int64 ticks = hkStopwatch_getTickCounter();
    m_running_flag = false;
    m_ticks_total += ticks - m_ticks_at_start;
    m_split_total += ticks - m_ticks_at_split;
    ++m_num_timings;
}
}   // namespace ns_hkStopwatch_stop
