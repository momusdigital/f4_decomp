// Functions of Havok/common/visualize/process/hkInspectProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "fields/hkInspectProcess.h"
#include "types/hkClass.h"

// @f4 0x141a8dab0  Havok/common/visualize/process/hkInspectProcess.cpp:40
namespace ns_hkInspectProcess_create {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkInspectProcess_ctor(uint64_t, uint64_t);

int64_t hkInspectProcess_create(uint64_t contexts)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  if (value1 != 0) {
    value1 = hkInspectProcess_ctor((uint64_t)(value1), (uint64_t)(contexts));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace ns_hkInspectProcess_create

// @f4 0x141a8db10  Havok/common/visualize/process/hkInspectProcess.cpp:45
extern int hkInspectProcess_m_tag;
extern void* hkSingleton_hkProcessFactory_s_instance;
int hkProcessFactory_registerProcess(void*, const char*, void (*)());
void hkInspectProcess_create();

void hkInspectProcess_registerProcess()
{
    hkInspectProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_hkProcessFactory_s_instance, "ObjectInspection", hkInspectProcess_create);
}

// @f4 0x141a8db40  Havok/common/visualize/process/hkInspectProcess.cpp:232
namespace ns_hkInspectProcess_getConsumableCommands {
class hkInspectProcess;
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

extern unsigned char inspectProcess_cmds[];

void* hkInspectProcess_getConsumableCommands(hkInspectProcess* apArg1, Object* commands, Object2* numCommands)
{
    commands->m0 = inspectProcess_cmds;
    numCommands->m0 = 5;
    return inspectProcess_cmds;
}
}   // namespace ns_hkInspectProcess_getConsumableCommands

// @f4 0x141a8dfb0  Havok/common/visualize/process/hkInspectProcess.cpp:132
namespace ns_hkInspectProcess_step {
struct Builder {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Object* entries;
    uint32_t count;
    uint32_t unk3c;
};

struct hkInspectProcess {
    uint64_t unk00;
    uint64_t unk08;
    Source source;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkMapBase_clear_uint64(Builder* builder);
void hkMapBase_clearAndDeallocate_uint64(Builder* builder, const char* text);
void hkMapBase_dtor_uint64(Builder* builder);
void hkInspectProcess_writeObject(hkInspectProcess* owner, uint64_t first, uint64_t second, uint32_t flags, Builder* builder);

void hkInspectProcess_step(Source* source)
{
    Builder writtenObjects = { 0, 0, 0xffffffff };

    for (int32_t i = 0; i < (int32_t)source->count; ++i) {
        hkMapBase_clear_uint64(&writtenObjects);
        const Object& entry = source->entries[i];
        hkInspectProcess_writeObject((hkInspectProcess*)((char*)source - 0x10), entry.unk00, entry.unk08, 0, &writtenObjects);
    }

    hkMapBase_clearAndDeallocate_uint64(&writtenObjects, reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc));
    hkMapBase_dtor_uint64(&writtenObjects);
}
}   // namespace ns_hkInspectProcess_step

// @f4 0x141a8e050  Havok/common/visualize/process/hkInspectProcess.cpp:81
namespace ns_hkInspectProcess_init {
struct ObjectPair {
    __int64 m0; // +0x0
    __int64 m1; // +0x8
    __int64 m2; // +0x10
};
extern unsigned char hkStructureLayout_MsvcWin32LayoutRules[];
extern unsigned char hkStructureLayout_HostLayoutRules[];
extern unsigned char hkStructureLayout_HostLayoutRules_m_littleEndian[];
extern unsigned char hkStructureLayout_HostLayoutRules_m_reusePaddingOptimization[];
extern unsigned char hkStructureLayout_HostLayoutRules_m_emptyBaseClassOptimization[];
extern unsigned char hkInspectProcess_s_specialClassClasses[];
extern unsigned char hkClassClass[];
void hkOArchive_write8u(__int64, int);
void hkOArchive_write8u(__int64, unsigned char);
void hkOArchive_write16u(__int64, int);
void hkOArchive_write32u(__int64, int);
__int64 hkOArchive_write64u(__int64, __int64);
void hkStructureLayout_ctor_LayoutRules(__int64, __int64);
__int64 hkPlatformObjectWriter_Cache_get(__int64, __int64, __int64);
void hkInspectProcess_addTopLevelObject(__int64, __int64, __int64, __int64);

void hkInspectProcess_init(__int64 self)
{
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1021;
    unsigned char v1022;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 get;
    __int64 v1068;
    __int64 v1069;
    unsigned int v1083;
    __int64 v1084;
    unsigned int v1098;
    __int64 v1099;
    unsigned int v1113;
    __int64 v1114;
    unsigned int v1128;
    __int64 v1129;
    __int64 v1143;
    unsigned int v1144;
    __int64 v1158;
    __int64 v1159;
    __int64 v1160;
    __int64 v1161;
    __int64 v1162;
    __int64 v1176;
    __int64 v1177;
    __int64 v1178;
    __int64 v1191;
    __int64 v1192;
    __int64 write64u;
    __int64 v1206;
    unsigned int v1207;
    __int64 v1208;
    unsigned __int64 v1209;
    __int64 v1210;
    __int64 v1211;
    __int64 v1212;
    __int64 v1213;
    __int64 v1214;
    __int64 v_lh0;
    v1005 = (__int64)((__int64)(self));
    if ((__int64)*(__int64*)((char*)((__int64)(self)) + 64) != (__int64)0) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 24));
        v1007 = (unsigned int)((int)47);
        hkOArchive_write32u((__int64)(v1006), (int)((int)(v1007)));
        v1021 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        v1022 = (unsigned char)((unsigned char)32);
        hkOArchive_write8u((__int64)(v1021), (unsigned char)(v1022));
        v1036 = (__int64)((__int64)hkClassClass);
        if ((__int64)*(__int64*)((char*)(v1005) + 72) != (__int64)0) {
            v1037 = (__int64)((__int64)hkStructureLayout_MsvcWin32LayoutRules);
            v1038 = (__int64)((__int64)&v_lh0);
            hkStructureLayout_ctor_LayoutRules((__int64)(v1038), (__int64)(v1037));
            v1052 = (__int64)(*(__int64*)((char*)(v1005) + 72));
            v1053 = (__int64)((__int64)&v_lh0);
            v1054 = (__int64)(v1036);
            get = (__int64)hkPlatformObjectWriter_Cache_get((__int64)(v1052), (__int64)(v1054), (__int64)(v1053));
            v1036 = (__int64)(get);
        }
        v1068 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        v1069 = (__int64)(v1036);
        hkOArchive_write64u((__int64)(v1068), (__int64)(v1069));
        v1083 = (unsigned int)((unsigned char)(*(unsigned char*)hkStructureLayout_HostLayoutRules));
        v1084 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        hkOArchive_write8u((__int64)(v1084), (int)((int)(v1083)));
        v1098 = (unsigned int)((unsigned char)(*(unsigned char*)hkStructureLayout_HostLayoutRules_m_littleEndian));
        v1099 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        hkOArchive_write8u((__int64)(v1099), (int)((int)(v1098)));
        v1113 = (unsigned int)((unsigned char)(*(unsigned char*)hkStructureLayout_HostLayoutRules_m_reusePaddingOptimization));
        v1114 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        hkOArchive_write8u((__int64)(v1114), (int)((int)(v1113)));
        v1128 = (unsigned int)((unsigned char)(*(unsigned char*)hkStructureLayout_HostLayoutRules_m_emptyBaseClassOptimization));
        v1129 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        hkOArchive_write8u((__int64)(v1129), (int)((int)(v1128)));
        v1143 = (__int64)(*(__int64*)((char*)(v1005) + 24));
        v1144 = (unsigned int)((int)4);
        hkOArchive_write16u((__int64)(v1143), (int)((int)(v1144)));
        v1158 = (__int64)((__int64)hkInspectProcess_s_specialClassClasses);
        v1159 = (__int64)((__int64)"!\"#$%");
        do {
            v1160 = (__int64)(*(__int64*)((char*)(v1158)));
            if ((__int64)*(__int64*)((char*)(v1005) + 72) != (__int64)0) {
                v1161 = (__int64)((__int64)hkStructureLayout_MsvcWin32LayoutRules);
                v1162 = (__int64)((__int64)&v_lh0);
                hkStructureLayout_ctor_LayoutRules((__int64)(v1162), (__int64)(v1161));
                v1176 = (__int64)(*(__int64*)((char*)(v1158)));
                v1177 = (__int64)(*(__int64*)((char*)(v1005) + 72));
                v1178 = (__int64)((__int64)&v_lh0);
                v1160 = (__int64)hkPlatformObjectWriter_Cache_get((__int64)(v1177), (__int64)(v1176), (__int64)(v1178));
            }
            v1191 = (__int64)(*(__int64*)((char*)(v1005) + 24));
            v1192 = (__int64)(v1160);
            write64u = (__int64)hkOArchive_write64u((__int64)(v1191), (__int64)(v1192));
            v1158 = (__int64)(v1158 + (__int64)8);
        } while (v1158 < v1159);
        v1206 = (__int64)(*(__int64*)((char*)(v1005) + 64));
        v1207 = (unsigned int)((unsigned int)0);
        if ((int)*(int*)((char*)(v1206) + 72) > (int)(v1207)) {
            v1208 = (__int64)(v1005 + (__int64)(-16));
            v1209 = (unsigned int)(v1207);
            do {
                v1210 = (__int64)(*(__int64*)((char*)(v1206) + 64));
                v1211 = (__int64)(v1208);
                ObjectPair* pair = (ObjectPair*)((char*)(v1210) + v1209);
                v1212 = pair->m2;
                v1213 = pair->m1;
                v1214 = pair->m0;
                hkInspectProcess_addTopLevelObject((__int64)(v1211), (__int64)(v1214), (__int64)(v1213), (__int64)(v1212));
                v1207 = (unsigned int)(v1207 + (unsigned int)1);
                v1209 = (__int64)(v1209 + (__int64)24);
            } while ((int)(v1207) < (int)*(int*)((char*)(v1206) + 72));
        }
    }
    return;
}
}   // namespace ns_hkInspectProcess_init

// @f4 0x141a8e1c0  Havok/common/visualize/process/hkInspectProcess.cpp:382
namespace ns_hkInspectProcess_writeObject {

namespace hkString { int strCmp(const char* left, const char* right); }

class hkDisplaySerializeOStream;
class hkDisplaySerializeIStream;
class hkProcessHandler;
class hkDebugDisplayHandler;
class hkProcessContext;

class hkProcess
{
public:
    virtual ~hkProcess();

protected:
    hkProcessHandler* m_processHandler;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessContext* m_context;
};

class hkVisualDebugger
{
public:
    const hkVtableClassRegistry* getVtableClassRegistry() const { return m_registry; }

private:
    uint64_t debuggerState[0x70 / sizeof(uint64_t)];
    const hkVtableClassRegistry* m_registry;
};

class hkPlatformObjectWriter
{
public:
    class Cache;
};

class hkObjectCopier
{
public:
    enum ObjectCopierFlagBits { CopyClassMetadata = 2 };
};

typedef hkPointerMap<const void*, const hkClass*, hkContainerHeapAllocator> WrittenObjects;

class hkObjectSerialize
{
public:
    static int writeObject(hkDisplaySerializeOStream* stream, uint8_t command,
        const void* object, const hkClass& klass, WrittenObjects& written,
        bool writeClass, bool recurse, bool writeLayout, const hkVtableClassRegistry* registry,
        hkPlatformObjectWriter::Cache* cache, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> flags);
};

extern const hkClass hkClassClass;

class hkInspectProcess : public hkReferencedObject, public hkProcess
{
public:
    int writeObject(const void* ptr, const hkClass& klass, hkBool recur, WrittenObjects& writtenObjects);

private:
    struct ObjectPair
    {
        const void* object;
        const hkClass* klass;
    };

    hkArray<ObjectPair> m_autoUpdateList;
    hkVisualDebugger* m_vdb;
    hkPlatformObjectWriter::Cache* m_cache;
};

// src: PC_PDB_2019 0x141a8e1c0
int hkInspectProcess::writeObject(const void* ptr, const hkClass& klass, hkBool recur, WrittenObjects& writtenObjects)
{
    if (hkString::strCmp(klass.getName(), "hkClass") == 0) {
        return hkObjectSerialize::writeObject(m_outStream, 0x24, ptr, hkClassClass, writtenObjects,
            true, recur, false, m_vdb->getVtableClassRegistry(), m_cache, hkObjectCopier::CopyClassMetadata);
    }
    return hkObjectSerialize::writeObject(m_outStream, 0x24, ptr, klass, writtenObjects,
        true, recur, false, m_vdb->getVtableClassRegistry(), m_cache, 0);
}
}   // namespace ns_hkInspectProcess_writeObject

// @f4 0x141a8e2a0  Havok/common/visualize/process/hkInspectProcess.cpp:335
namespace ns_hkInspectProcess_addTopLevelObject {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t hkClass_hasVtable(uint64_t, uint64_t);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);

uint64_t hkInspectProcess_addTopLevelObject(int64_t self,uint64_t ptr,int64_t klass,uint64_t tag)
{
  int64_t *value1;
  char *value2;
  int64_t value3;
  uint8_t buffer8 [8];

  hkOArchive_write32u((uint64_t)(*(uint64_t *)&((fields::hkInspectProcess *)self)->m_outStream), (uint64_t)(0x19));
  value3 = klass;
  if ((*(int64_t *)(*(int64_t *)&((fields::hkInspectProcess *)self)->m_vdb + 0x70) != 0) &&
     (value2 = (char *)hkClass_hasVtable((uint64_t)(klass), (uint64_t)(buffer8)), *value2 != '\0')) {
    value1 = *(int64_t **)(*(int64_t *)&((fields::hkInspectProcess *)self)->m_vdb + 0x70);
    value3 = ((Callback2R)(*(uint64_t *)(*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(ptr));
    if (value3 == 0) {
      value3 = klass;
    }
  }
  hkOArchive_write8u((uint64_t)(*(uint64_t *)&((fields::hkInspectProcess *)self)->m_outStream), (uint8_t)(0x21));
  hkOArchive_write64u((uint64_t)(*(uint64_t *)&((fields::hkInspectProcess *)self)->m_outStream), (uint64_t)(ptr));
  hkOArchive_write64u((uint64_t)(*(uint64_t *)&((fields::hkInspectProcess *)self)->m_outStream), (uint64_t)(value3));
  hkOArchive_write64u((uint64_t)(*(uint64_t *)&((fields::hkInspectProcess *)self)->m_outStream), (uint64_t)(tag));
  return 0x19;
}
}   // namespace ns_hkInspectProcess_addTopLevelObject

// @f4 0x141a8e360  Havok/common/visualize/process/hkInspectProcess.cpp:359
namespace ns_hkInspectProcess_removeTopLevelObject {
// src: Havok (hkMemUtil::memCpyOneAligned: copies one element of ELEMENTSIZE bytes in ALIGNMENT-sized words)
namespace hkMemUtil
{
    template <unsigned int ELEMENTSIZE, unsigned int ALIGNMENT>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        const unsigned __int64* s = src;
        unsigned __int64* d = dst;
        int i = 0;
        do {
            d[i] = s[i];
        } while (++i < int(ELEMENTSIZE / ALIGNMENT));
    }
}


// src: PC_PDB_2019 (hkOArchive; the pack names these callees write8u/write32u/write64u, which
// are bound elsewhere or unbound, so they are called by address)
class hkOArchive
{
public:
    void hkOArchive_write8u(unsigned char u);     // write8u
    void hkOArchive_write32u(unsigned int u);      // write32u
    void hkOArchive_write64u(unsigned __int64 u);  // write64u
};

// src: PC_PDB_2019 (hkInspectProcess, Havok/Common/Visualize/Process/hkInspectProcess.h)
class hkDisplaySerializeIStream;
class hkDebugDisplayHandler;
class hkProcessHandler;
class hkInspectProcess
{
public:
    struct ObjectPair
    {
        void* obj;      // 00
        void* klass;    // 08
    };

    int removeTopLevelObject(void* ptr);

    void* m_vtable;                         // 00 (hkReferencedObject)
    unsigned int m_memSizeAndRefCount;      // 08
    void* m_processVtable;                  // 10 (hkProcess base)
    bool m_selected;                        // 18
    hkDisplaySerializeIStream* m_inStream;                       // 20
    hkOArchive* m_outStream;                // 28
    hkDebugDisplayHandler* m_displayHandler;                 // 30
    hkProcessHandler* m_processHandler;                 // 38
    hkArray<ObjectPair> m_autoUpdateList;   // 40
};

// src: PC_PDB_2019 0x141a8e360
int hkInspectProcess::removeTopLevelObject(void* ptr)
{
    // packet: size, command, object id
    m_outStream->hkOArchive_write32u(9);
    m_outStream->hkOArchive_write8u(0x22);
    m_outStream->hkOArchive_write64u((unsigned __int64)ptr);

    for (int i = 0; i < m_autoUpdateList.getSize(); ++i)
    {
        if (m_autoUpdateList[i].obj == ptr)
        {
            m_autoUpdateList.removeAt(i);
            break;
        }
    }
    return 9;
}
}   // namespace ns_hkInspectProcess_removeTopLevelObject

// @f4 0x141a8e430  Havok/common/visualize/process/hkInspectProcess.cpp:51
namespace ns_hkInspectProcess_ctor {
struct hkReferencedObject {
    virtual void release();
    union {
        long initialWord;
        volatile long referenceWord;
        struct { short count; unsigned short sizeFlags; };
    };
    hkReferencedObject() : initialWord(-65535) {}
    void addReference() {
        if (sizeFlags) {
            long before, after;
            do {
                before = referenceWord;
                after = (before & ~0xffffL) | ((before + 1) & 0xffffL);
            } while (_InterlockedCompareExchange(&referenceWord, after, before) != before);
        }
    }
};
struct hkProcess {
    virtual void step();
    bool selectable;
    void* streams[4];
    hkProcess() : selectable(true) {}
};
struct hkVisualDebugger : hkReferencedObject {
    void addTrackedObjectCallback(void (*callback)(void*, const void*, char, uint64_t, void*), void* owner);
};
void myTrackedObjectCallback(void*, const void*, char, uint64_t, void*);
struct hkProcessContext { void* methods; hkVisualDebugger* owner; };
struct Contexts { hkProcessContext** data; int size; int capacity; };
struct Cache { Cache* hkPlatformObjectWriter_Cache_ctor(); char entries[64]; };
struct hkMemoryAllocator { virtual void release(); virtual void* allocate(int bytes); };
struct Router { char localStorage[0x58]; hkMemoryAllocator* heap; };
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
struct ObjectArray {
    void** data;
    int count, capacity;
    ObjectArray() : data(0), count(0), capacity(0x80000000) {}
};
struct hkInspectProcess : hkReferencedObject, hkProcess {
    virtual void release();
    virtual void step();
    ObjectArray objects;
    hkVisualDebugger* debugger;
    Cache* cache;
    hkInspectProcess(const Contexts& contexts);
};

// src: PC_PDB_2019 0x141a8e430
hkInspectProcess::hkInspectProcess(const Contexts& contexts) {
    debugger = contexts.size > 0 ? contexts.data[0]->owner : 0;
    if (debugger) {
        debugger->addReference();
        debugger->addTrackedObjectCallback(myTrackedObjectCallback, this);
    }
    Router* router = static_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    Cache* memory = static_cast<Cache*>(router->heap->allocate(sizeof(Cache)));
    cache = memory ? memory->hkPlatformObjectWriter_Cache_ctor() : 0;
}
}   // namespace ns_hkInspectProcess_ctor

// @f4 0x141a8e690  Havok/common/visualize/process/hkInspectProcess.cpp:24
namespace ns_myTrackedObjectCallback {
class hkClass;
class hkInspectProcess {
public:
    int addTopLevelObject(void* obj, const hkClass& klass, unsigned __int64 tag);
    int removeTopLevelObject(void* obj);
};

int myTrackedObjectCallback(void* ptr, const hkClass& klass, hkBool wasAdded, unsigned __int64 tagId, hkInspectProcess* userCallbackHandle) {
    if (wasAdded)
        return userCallbackHandle->addTopLevelObject(ptr, klass, tagId);
    return userCallbackHandle->removeTopLevelObject(ptr);
}
}   // namespace ns_myTrackedObjectCallback

// @f4 0x141a8e6d0  Havok/common/visualize/process/hkInspectProcess.cpp:150
namespace ns_FindMemberItem {
class hkClass {
public:
    const hkClassMember& getMember(int index) const;
};

// hkClassMember::getStructClass() const; the shared map has no name at this address, so it is declared by address.
const hkClass& hkClassMember_getStructClass(const hkClassMember* apMember);

// src: PC_PDB_2019 0x141a8e6d0
void* _FindMemberItem(void* memberPtr, const hkArray<hkUint16>& memberPath, int curMemberIndex, hkClassMember::Type t, hkClassMember::Type subType, const hkClassMember* member)
{
    switch (t) {
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16:
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
    case hkClassMember::TYPE_REAL:
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_ULONG:
    case hkClassMember::TYPE_FLAGS:
    case hkClassMember::TYPE_HALF:
        return memberPtr;
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM: {
        // a matrix or transform is stored as rows of four floats
        float* row = (float*)memberPtr + memberPath[curMemberIndex + 1] * 4;
        return _FindMemberItem(row, memberPath, curMemberIndex + 1, hkClassMember::TYPE_VECTOR4, subType, member);
    }
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_SIMPLEARRAY: {
        const int index = memberPath[curMemberIndex + 1];
        char* item = *(char**)memberPtr + member->getArrayMemberSize() * index;
        return _FindMemberItem(item, memberPath, curMemberIndex + 1, member->getSubType(), subType, member);
    }
    case hkClassMember::TYPE_POINTER:
        return 0;
    case hkClassMember::TYPE_STRUCT: {
        if (!member || !member->hasClass()) {
            return 0;
        }
        const hkClass* klass = &hkClassMember_getStructClass(member);
        if (!klass) {
            return 0;
        }
        const int index = memberPath[curMemberIndex + 1];
        const hkClassMember& next = klass->getMember(index);
        return _FindMemberItem((char*)memberPtr + next.getOffset(), memberPath, curMemberIndex + 1, next.getType(), subType, &next);
    }
    default:
        return 0;
    }
}
}   // namespace ns_FindMemberItem

// @f4 0x141a8e8f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkInspectProcess_ObjectPair_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a8e8f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_hkInspectProcess_ObjectPair_hkContainerHeapAllocator_dtor

// @f4 0x141a8e960  Havok/common/visualize/process/hkInspectProcess.h:26
namespace ns_hkInspectProcess_operator_new {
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

void hkInspectProcess_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkInspectProcess_operator_new

// @f4 0x141a8e990  Havok/common/visualize/process/hkInspectProcess.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkInspectProcess_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a8ea00
namespace ns_hkInspectProcess_vector_deleting_dtor {
struct hkInspectProcessPrimaryBase {
    virtual ~hkInspectProcessPrimaryBase();
    char pad[0x8];
};

struct hkInspectProcessSecondaryBase {
    virtual ~hkInspectProcessSecondaryBase();
};

class hkInspectProcess : public hkInspectProcessPrimaryBase, public hkInspectProcessSecondaryBase {
public:
    // src: RTTI 0x141a8ea00
    virtual ~hkInspectProcess();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<hkInspectProcess>();
}   // namespace ns_hkInspectProcess_vector_deleting_dtor

// @f4 0x141a8ea10
namespace ns_hkInspectProcess_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkInspectProcess_dtor(void* self);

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
    hkInspectProcess_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkInspectProcess_scalar_deleting_dtor

// @f4 0x141a8ea70  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkInspectProcess_ObjectPair_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141a8ea70)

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
}   // namespace ns_hkArrayBase_hkInspectProcess_ObjectPair_clearAndDeallocate

// @f4 0x141a8ead0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkInspectProcess_ObjectPair_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type


// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);


struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkInspectProcess_ObjectPair_expandOne(hkArrayBase* array, hkMemoryAllocator& alloc)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkInspectProcess_ObjectPair_expandOne

// @f4 0x141a8eb50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkInspectProcess {
// src: PC_PDB_2019 0x140060630 (twin 0x141a8eb50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkInspectProcess

// @f4 0x141a8ebb0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkInspectProcess_ObjectPair_hkContainerHeapAllocator_expandOne {
class hkClass;

class hkInspectProcess
{
public:
    struct ObjectPair
    {
        const void* obj;
        const hkClass* klass;
    };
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

// src: PC_PDB_2019 0x141a8ebb0
template <>
hkInspectProcess::ObjectPair& hkArray<hkInspectProcess::ObjectPair, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkInspectProcess::ObjectPair));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkInspectProcess_ObjectPair_hkContainerHeapAllocator_expandOne

// @f4 0x141a8ec30  Havok/common/visualize/process/hkInspectProcess.h:37
extern "C" int hkInspectProcess_m_tag;

class hkInspectProcess {
public:
    virtual int getProcessTag();
};

// src: PC_PDB_2019 0x141a8ec30
int hkInspectProcess::getProcessTag()
{
    return hkInspectProcess_m_tag;
}

// @f4 0x141a8ec40  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkInspectProcess_ObjectPair_getSize {
// src: PC_PDB_2019 0x141a8ec40  int hkArrayBase<hkInspectProcess::ObjectPair>::getSize() const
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
}   // namespace ns_hkArrayBase_hkInspectProcess_ObjectPair_getSize

// @f4 0x141a8ec50  Havok/common/visualize/hkVisualDebugger.h:163
struct Obj
{
    char pad[64];
    char f;
    void* hkVisualDebugger_getTrackedObjects();
};

void* Obj::hkVisualDebugger_getTrackedObjects()
{
    return &f;
}

// @f4 0x141a8ec60  Havok/common/base/system/io/iarchive/hkIArchive.inl:37
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkIArchive
{
public:
    uint8_t unknown000[0x18];
    uint8_t m_byteSwap;

    void readArrayGeneric(void* data, int count, int elementSize);
};

int hkIArchive_read32u(hkIArchive* archive)
{
    int t;
    archive->readArrayGeneric(&t, 4, 1);
    return t;
}

// @f4 0x141a8ec90  Havok/common/base/system/io/iarchive/hkIArchive.inl:47
void hkIArchive_readArrayGeneric(void* self, void** out, uint32_t count, uint32_t flags);

void* hkIArchive_read64u(void* self)
{
    void* result;
    hkIArchive_readArrayGeneric(self, &result, 8, 1);
    return result;
}
