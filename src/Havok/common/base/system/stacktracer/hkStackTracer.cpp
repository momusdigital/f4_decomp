// Functions of Havok/common/base/system/stacktracer/hkStackTracer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/HashSlot.h"
#include "havok_base.h"

// @f4 0x1418e4400  Havok/common/base/system/stacktracer/hkStackTracer.cpp:114
namespace ns_hkStackTracer_CallTree_ctor {
struct CallTree
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t flags;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

struct Source
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

void hkArrayBase_hkStackTracer_CallTree_Node_insertAt(CallTree* output, uint64_t value, uint32_t zero, uint64_t first, uint32_t count);

CallTree* hkStackTracer_CallTree_ctor(CallTree* output, Source* rhs)
{
    output->flags = 0x80000000;
    memset(output, 0, 8);
    output->unk08 = 0;

    uint64_t value = rhs->unk10;
    output->unk10 = value;

    uint32_t count = rhs->unk08;
    uint64_t first = rhs->unk00;
    hkArrayBase_hkStackTracer_CallTree_Node_insertAt(output, value, 0, first, count);

    output->unk18 = rhs->unk18;
    output->unk1c = rhs->unk1c;
    return output;
}
}   // namespace ns_hkStackTracer_CallTree_ctor

// @f4 0x1418e4460  Havok/common/base/system/stacktracer/hkStackTracer.cpp:121
namespace ns_hkStackTracer_CallTree_operator_assign {
class hkMemoryAllocator;

namespace hkStackTracer
{
class CallTree
{
 public:
    struct Node
    {
        uint64_t data[3];
    };

    void operator=(CallTree const& rhs);

 private:
    Node* m_nodes;
    int m_count;
    int m_capacity;
    hkMemoryAllocator* m_allocator;
    int m_rootNode;
    int m_firstFreeNode;
};
}

extern "C" void hkArrayBase_hkStackTracer_CallTree_Node_insertAt(hkStackTracer::CallTree* tree, hkMemoryAllocator& allocator, int index, const hkStackTracer::CallTree::Node* nodes, int count);

// src: PC_PDB_2019 0x1418e4460
void hkStackTracer::CallTree::operator=(CallTree const& rhs)
{
    hkMemoryAllocator* allocator = m_allocator;
    int capacity = m_capacity;
    m_count = 0;
    if (capacity >= 0) {
        void** vtable = *(void***)allocator;
        Node* nodes = m_nodes;
        int size = (capacity & 0x3fffffff) * 24;
        ((void (__fastcall *)(hkMemoryAllocator*, Node*, int))vtable[4])(allocator, nodes, size);
    }
    m_nodes = 0;
    m_capacity = (int)0x80000000;
    m_allocator = rhs.m_allocator;
    int count = rhs.m_count;
    Node* rhsNodes = rhs.m_nodes;
    hkArrayBase_hkStackTracer_CallTree_Node_insertAt(this, *m_allocator, 0, rhsNodes, count);
    m_rootNode = rhs.m_rootNode;
    m_firstFreeNode = rhs.m_firstFreeNode;
}
}   // namespace ns_hkStackTracer_CallTree_operator_assign

// @f4 0x1418e44f0  Havok/common/base/system/stacktracer/hkStackTracer.cpp:13
void hkStackTracer_CallTree_quit();

void hkStackTracer_CallTree_dtor(void)
{
    hkStackTracer_CallTree_quit();
    return;
}

// @f4 0x1418e4500  Havok/common/base/system/stacktracer/hkStackTracer.cpp:18
namespace ns_hkStackTracer_CallTree_quit {

struct CallTree {
    void* data;
    uint32_t field08;
    int32_t count;
    hkMemoryAllocator* allocator;
    uint64_t field18;
    void quit();
};

void CallTree::quit()
{
    hkMemoryAllocator* allocator = this->allocator;
    if (allocator != 0)
    {
        int32_t count = this->count;
        field08 = 0;
        if (count >= 0)
        {
            uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 24;
            allocator->bufFree(data, bytes);
        }
        data = 0;
        this->count = static_cast<int32_t>(0x80000000u);
        this->allocator = 0;
        field18 = 0xffffffffffffffffull;
    }
}
}   // namespace ns_hkStackTracer_CallTree_quit

// @f4 0x1418e4570  Havok/common/base/system/stacktracer/hkStackTracer.cpp:182
namespace ns_hkStackTracer_CallTree_insertCallStack {
int hkStackTracer_getStackTrace(void* buffer, char* data, int size, int flags);
int hkStackTracer_CallTree_insertCallStack_uint64(void* destination, const char* source, int maxLength);

int hkStackTracer_CallTree_insertCallStack(void* destination, void* tracer)
{
    char trace[0x400];

    int length = hkStackTracer_getStackTrace(tracer, trace, 0x80, 0);
    if (length > 0) {
        return hkStackTracer_CallTree_insertCallStack_uint64(destination, trace + 8, length - 1);
    }
    return -1;
}
}   // namespace ns_hkStackTracer_CallTree_insertCallStack

// @f4 0x1418e45d0  Havok/common/base/system/stacktracer/hkStackTracer.cpp:29
namespace ns_hkStackTracer_CallTree_insertCallStack_uint64 {
typedef uint64_t hkUlong;


class hkStackTracer
{
public:
    class CallTree
    {
    public:
        struct Node
        {
            hkUlong m_value;
            int m_parent;
            int m_firstChild;
            int m_next;
            int m_usageCount;
        };

        int insertCallStack(const hkUlong* addrs, int numAddrs);

    protected:
        int getFreeNode();

    public:
        hkArrayBase<Node> m_nodes;
        hkMemoryAllocator* m_allocator;
        int m_rootNode;
        int m_firstFreeNode;
    };
};

// Adds a call stack (outermost frame last in addrs) to the tree and returns its leaf node.
// src: PC_PDB_2019 0x1418e45d0
int hkStackTracer::CallTree::insertCallStack(const hkUlong* addrs, int numAddrs)
{
    if (m_rootNode == -1)
        m_rootNode = getFreeNode();

    int parent = m_rootNode;
    for (int i = numAddrs - 1; i >= 0; i--)
    {
        const hkUlong addr = addrs[i];
        int child = -1;
        for (int c = m_nodes[parent].m_firstChild; c > 0; c = m_nodes[c].m_next)
        {
            if (m_nodes[c].m_value == addr)
            {
                child = c;
                break;
            }
        }
        if (child == -1)
        {
            child = getFreeNode();
            Node& node = m_nodes[child];
            node.m_value = addr;
            node.m_parent = parent;
            node.m_firstChild = -1;
            node.m_next = m_nodes[parent].m_firstChild;
            m_nodes[parent].m_firstChild = child;
        }
        parent = child;
    }
    m_nodes[parent].m_usageCount++;
    return parent;
}
}   // namespace ns_hkStackTracer_CallTree_insertCallStack_uint64

// @f4 0x1418e46e0  Havok/common/base/system/stacktracer/hkStackTracer.cpp:132
namespace ns_hkStackTracer_CallTree_getCallStack {
namespace hkStackTracer
{

// src: PC_PDB_2019 (hkStackTracer::CallTree)
class CallTree
{
public:
    struct Node
    {
        unsigned __int64 m_value;
        int m_parent;
        int m_firstChild;
        int m_next;
        int m_usageCount;
    };

    int getCallStack(int id, unsigned __int64* addrs, int maxAddrs) const;

    hkArrayBase<Node> m_nodes;
    hkMemoryAllocator* m_allocator;
    int m_rootNode;
    int m_firstFreeNode;
};

// src: PC_PDB_2019 0x1418e46e0
int CallTree::getCallStack(int id, unsigned __int64* addrs, int maxAddrs) const
{
    int i = 0;
    int cur = id;
    for (; i < maxAddrs && cur > 0; ++i)
    {
        addrs[i] = m_nodes[cur].m_value;
        cur = m_nodes[cur].m_parent;
    }
    return i;
}

}
}   // namespace ns_hkStackTracer_CallTree_getCallStack

// @f4 0x1418e4740  Havok/common/base/system/stacktracer/hkStackTracer.cpp:144
int hkStackTracer_CallTree_getCallStackSize(int64_t *self,int id)
{
  int index;

  index = 0;
  if (0 < id) {
    do {
      index = index + 1;
      id = *(int *)(*self + 8 + (int64_t)id * 0x18);
    } while (0 < id);
  }
  return index;
}

// @f4 0x1418e4770  Havok/common/base/system/stacktracer/hkStackTracer.cpp:66
namespace ns_hkStackTracer_CallTree_getTraces {
class hkMemoryAllocator { public: virtual void v0(); };
struct hkContainerHeapAllocator : hkMemoryAllocator {};

struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n)
        {
            int grown = cap * 2;
            hkArrayUtil::_reserve(alloc, this, n < grown ? grown : n, sizeof(T));
        }
        m_size = n;
    }
    T& operator[](int i) { return m_data[i]; }
};

template <class T, class A>
struct hkArray : hkArrayBase<T>
{
};

namespace hkStackTracer {
class CallTree
{
public:
    struct Node
    {
        unsigned __int64 m_value;
        int m_parent;
        int m_children;
        int m_pad[2];
    };
    hkArrayBase<Node> m_nodes;
    hkMemoryAllocator* m_allocator;
    int m_rootNode;
    int m_firstFreeNode;

    void getTraces(hkArray<unsigned __int64, hkContainerHeapAllocator>& addrs, hkArray<int, hkContainerHeapAllocator>& parents) const;
};

// src: PC_PDB_2019 0x1418e4770
void CallTree::getTraces(hkArray<unsigned __int64, hkContainerHeapAllocator>& addrs, hkArray<int, hkContainerHeapAllocator>& parents) const
{
    int n = m_nodes.m_size;
    addrs._setSize(hkContainerHeapAllocator_s_alloc, n);
    parents._setSize(hkContainerHeapAllocator_s_alloc, n);
    if (n != 0)
    {
        addrs[0] = 0;
        parents[0] = -1;
        for (int i = 1; i < n; i++)
        {
            const Node& node = m_nodes.m_data[i];
            addrs[i] = node.m_value;
            parents[i] = node.m_parent;
        }
    }
}
}
}   // namespace ns_hkStackTracer_CallTree_getTraces

// @f4 0x1418e4880  Havok/common/base/system/stacktracer/hkStackTracer.cpp:164
namespace ns_hkStackTracer_CallTree_dumpTrace {
struct hkOstream;

extern "C" {
extern const char str_No_stack_trace[];
int hkStackTracer_CallTree_getCallStack(const void*, int, uint64_t*, int);
void hkStackTracer_dumpStackTrace(const void*, const uint64_t*, int, void (__cdecl*)(const char*, void*), void*);
void __cdecl dumpStackTrace_hkStackTracer(const char*, void*);
void hkOstream_operator_shl_char_2(void*, const char*);
}

struct hkStackTracer
{
    struct CallTree
    {
        void dumpTrace(int id, hkOstream& stream) const;
    };
};

void hkStackTracer::CallTree::dumpTrace(int id, hkOstream& stream) const
{
    if (id >= 0)
    {
        uint64_t addrs[16];
        hkStackTracer* tracer = (hkStackTracer*)((uint8_t*)addrs + 0xa8);
        int numAddresses = hkStackTracer_CallTree_getCallStack(this, id, addrs, 16);
        hkStackTracer_dumpStackTrace(tracer, addrs, numAddresses, dumpStackTrace_hkStackTracer, &stream);
    }
    else
    {
        hkOstream_operator_shl_char_2(&stream, str_No_stack_trace);
    }
}
}   // namespace ns_hkStackTracer_CallTree_dumpTrace

// @f4 0x1418e4980  Havok/common/base/system/stacktracer/hkStackTracer.cpp:259
namespace ns_hkStackTracer_CallTree_isEmpty {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkStackTracer_CallTree_isEmpty(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m18 == -1);
    return apArg2;
}
}   // namespace ns_hkStackTracer_CallTree_isEmpty

// @f4 0x1418e49a0  Havok/common/base/system/stacktracer/hkStackTracer.cpp:232
namespace ns_hkStackTracer_CallTree_getFreeNode {
typedef uint64_t hkUlong;


class hkStackTracer
{
public:
    class CallTree
    {
    public:
        struct Node
        {
            hkUlong m_value;
            int m_parent;
            int m_firstChild;
            int m_next;
            int m_usageCount;
        };

    protected:
        int getFreeNode();

    public:
        hkArrayBase<Node> m_nodes;
        hkMemoryAllocator* m_allocator;
        int m_rootNode;
        int m_firstFreeNode;
    };
};

// Takes a node from the free list (or appends one) and resets it.
// src: PC_PDB_2019 0x1418e49a0
int hkStackTracer::CallTree::getFreeNode()
{
    if (m_firstFreeNode != -1)
    {
        const int id = m_firstFreeNode;
        m_firstFreeNode = m_nodes[id].m_next;
        m_nodes[id].m_value = 0;
        m_nodes[id].m_parent = -1;
        m_nodes[id].m_firstChild = -1;
        m_nodes[id].m_next = -1;
        m_nodes[id].m_usageCount = 0;
        return id;
    }
    else
    {
        const int id = m_nodes.getSize();
        m_nodes._expandOne(*m_allocator);
        m_nodes[id].m_value = 0;
        m_nodes[id].m_parent = -1;
        m_nodes[id].m_firstChild = -1;
        m_nodes[id].m_next = -1;
        m_nodes[id].m_usageCount = 0;
        return id;
    }
}
}   // namespace ns_hkStackTracer_CallTree_getFreeNode

// @f4 0x1418e4a80  Havok/common/base/system/stacktracer/hkStackTracer.cpp:202
namespace ns_hkStackTracer_CallTree_removeNodeIfUnused {


class hkStackTracer
{
public:
    class CallTree
    {
    public:
        struct Node
        {
            uint64_t m_value;
            int m_parent;
            int m_firstChild;
            int m_next;
            int m_usageCount;
        };

        void removeNodeIfUnused(int id);

        hkArray<Node> m_nodes;
        hkMemoryAllocator* m_allocator;
        int m_rootNode;
        int m_firstFreeIndex;
    };
};

// src: PC_PDB_2019 0x1418e4a80
void hkStackTracer::CallTree::removeNodeIfUnused(int id)
{
    Node& node = m_nodes[id];
    if (node.m_usageCount == 0 && node.m_firstChild == -1)
    {
        if (node.m_parent != -1)
        {
            int* link = &m_nodes[node.m_parent].m_firstChild;
            while (*link != id)
            {
                link = &m_nodes[*link].m_next;
            }
            *link = node.m_next;
            removeNodeIfUnused(node.m_parent);
        }
        else
        {
            m_rootNode = -1;
        }
        node.m_next = m_firstFreeIndex;
        m_firstFreeIndex = id;
    }
}
}   // namespace ns_hkStackTracer_CallTree_removeNodeIfUnused

// @f4 0x1418e4b20  Havok/common/base/system/stacktracer/impl/hkstacktracerwin32.cxx:172
namespace ns_hkStackTracer_ctor {
struct hkStackTracer;

struct hkStackTracer
{
    void* m0; // +0x0
};

extern unsigned char hkStackTracer_vftable[];

hkStackTracer* hkStackTracer_ctor(hkStackTracer* apArg1)
{
    apArg1->m0 = hkStackTracer_vftable;
    return apArg1;
}
}   // namespace ns_hkStackTracer_ctor

// @f4 0x1418e4b40  Havok/common/base/system/stacktracer/impl/hkstacktracerwin32.cxx:176
namespace ns_hkStackTracer_dtor {
struct hkStackTracer;

struct hkStackTracer
{
    void* m0; // +0x0
};

extern unsigned char hkStackTracer_vftable[];

void* hkStackTracer_dtor(hkStackTracer* apArg1)
{
    apArg1->m0 = hkStackTracer_vftable;
    return hkStackTracer_vftable;
}
}   // namespace ns_hkStackTracer_dtor

// @f4 0x1418e4b60  Havok/common/base/system/stacktracer/impl/hkstacktracerwin32.cxx:180
// Layout of SYMBOL_INFO with the name storage that follows it.  src: PDB 1.10.155
struct SymbolInfo
{
    unsigned long SizeOfStruct;     // 0x00
    unsigned long TypeIndex;        // 0x04
    unsigned __int64 Reserved[2];   // 0x08
    unsigned long Index;            // 0x18
    unsigned long Size;             // 0x1c
    unsigned __int64 ModBase;       // 0x20
    unsigned long Flags;            // 0x28
    unsigned __int64 Value;         // 0x30
    unsigned __int64 Address;       // 0x38
    unsigned long Register;         // 0x40
    unsigned long Scope;            // 0x44
    unsigned long Tag;              // 0x48
    unsigned long NameLen;          // 0x4c
    unsigned long MaxNameLen;       // 0x50
    char Name[1];                   // 0x54
};

struct SymbolInfoPackage
{
    SymbolInfo si;
    char name[2001];
};

// Record filled in by the line lookup.  src: PDB 1.10.155
struct LineInfo
{
    unsigned long SizeOfStruct;     // 0x00
    unsigned char pad0[4];          // 0x04
    unsigned __int64 reserved8;     // 0x08
    unsigned long LineNumber;       // 0x10
    unsigned char pad1[4];          // 0x14
    const char* FileName;           // 0x18
    unsigned __int64 reserved20;    // 0x20
};

// The implementation object owns the two dbghelp entry points.  src: PDB 1.10.155
struct StackTracerImpl
{
    unsigned char pad0[0x60];
    int (*pSymFromAddr)(void*, unsigned __int64, unsigned __int64*, SymbolInfo*);   // 0x60
    unsigned char pad1[0x18];
    int (*pSymGetLineFromAddr64)(void*, unsigned __int64, unsigned __int64*, LineInfo*);  // 0x80
};

extern "C" {
    __declspec(dllimport) void* GetCurrentProcess(void);
    __declspec(dllimport) void OutputDebugStringA(const char* text);
    __declspec(dllimport) int _snprintf(char* buffer, size_t count, const char* format, ...);
}

extern "C" void hkStackTracerImpl_ensureInitialized(void* impl);  // hkStackTracerImpl::ensureInitialized  // src: PDB 1.10.155

extern StackTracerImpl* s_impl;  // hkStackTracerImpl* s_impl  // src: PDB 1.10.155
extern bool haveWarned;              // bool haveWarned  // src: PDB 1.10.155

class hkStackTracer  // src: PDB 1.10.155
{
public:
    void dumpStackTrace(const unsigned __int64* trace, int maxtrace,
                        void (*pfunc)(const char*, void*), void* context) const;  // src: PC_PDB_2019 0x1418e4b60
};

void hkStackTracer::dumpStackTrace(const unsigned __int64* trace, int maxtrace,
                                   void (*pfunc)(const char*, void*), void* context) const  // src: PC_PDB_2019 0x1418e4b60
{
    hkStackTracerImpl_ensureInitialized(s_impl);

    SymbolInfoPackage sym;
    sym.si.SizeOfStruct = sizeof(sym.si);
    sym.si.MaxNameLen = sizeof(sym.name);

    void* const curproc = GetCurrentProcess();

    for (int i = 0; i < maxtrace; ++i)
    {
        const unsigned __int64 symaddress = trace[i];

        unsigned __int64 displacement = 0;
        const int ok_symbol = s_impl->pSymFromAddr(curproc, symaddress, &displacement, &sym.si);
        if (!ok_symbol)
        {
            if (!haveWarned)
            {
                OutputDebugStringA(
                    "**************************************************************\n"
                    "* Cannot find symbol for an address\n"
                    "* Either debug information was not found or your version of\n"
                    "* dbghelp.dll may be too old to understand the debug format.\n"
                    "* For more information, see comments in hkStackTracerWin32.cxx\n"
                    "* G:\\Projects\\rlea-x64_Institute\\Havok\\Source\\Common/Base/System/StackTracer/Impl/hkStackTracerWin32.cxx\n"
                    "**************************************************************");
                haveWarned = true;
            }
            strcpy(sym.si.Name, "(unknown - see comments in hkStackTracerWin32.cxx)");
        }

        LineInfo line;
        memset(&line, 0, sizeof(line));
        line.SizeOfStruct = sizeof(line);

        s_impl->pSymGetLineFromAddr64(curproc, symaddress, &displacement, &line);

        char traceBuffer[2048];
        _snprintf(traceBuffer, 2048, "%s(%i):'%s'\n", line.FileName, line.LineNumber, sym.si.Name);
        pfunc(traceBuffer, context);
    }
}

// @f4 0x1418e4d50  Havok/common/base/system/stacktracer/impl/hkstacktracerwin32.cxx:237
namespace ns_hkStackTracer_getStackTrace {
class hkStackTracer;
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};

extern Object* s_impl;
void hkStackTracerImpl_ensureInitialized(void*, void*, int, int);

int hkStackTracer_getStackTrace(hkStackTracer* apArg1, void* trace, int maxtrace, int framesToSkip)
{
    hkStackTracerImpl_ensureInitialized(s_impl, trace, maxtrace, framesToSkip);
    if (s_impl->m90 != 0)
    {
        return ((unsigned short (*)(int, int, void*, int))s_impl->m90)(framesToSkip, maxtrace, trace, 0);
    }
    return 0;
}
}   // namespace ns_hkStackTracer_getStackTrace

// @f4 0x1418e4dc0  Havok/common/base/system/stacktracer/impl/hkstacktracerwin32.cxx:253
namespace ns_hkStackTracer_refreshSymbols {
struct Manager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void (*callback)(void* handle);
};

extern Manager* s_impl;

void hkStackTracerImpl_ensureInitialized(Manager* manager);

void hkStackTracer_refreshSymbols()
{
    hkStackTracerImpl_ensureInitialized(s_impl);
    Manager* manager = s_impl;
    if (manager->callback != 0)
        manager->callback(GetCurrentProcess());
}
}   // namespace ns_hkStackTracer_refreshSymbols

// @f4 0x1418e4e10  Havok/common/base/system/stacktracer/impl/hkstacktracerwin32.cxx:263
namespace ns_hkStackTracer_getModuleInfo {
class hkStackTracer;
extern void* s_impl;
void hkString_snprintf(void*, int, const char*, void*);
void hkStackTracerImpl_ensureInitialized(void*, void*, void*);
extern "C" __declspec(dllimport) int __stdcall GetModuleFileNameA(int, void*, int);

void hkStackTracer_getModuleInfo(const hkStackTracer* apArg1, void* pfunc, void* context)
{
    unsigned char module[1024];
    unsigned char buf[1024];
    hkStackTracerImpl_ensureInitialized(s_impl, pfunc, context);
    if ((GetModuleFileNameA(0, module, 0x400)) != 0)
    {
        hkString_snprintf(buf, 0x400, "Win32 \"%s\"", module);
        ((void (*)(void*, void*))pfunc)(buf, context);
    }
}
}   // namespace ns_hkStackTracer_getModuleInfo

// @f4 0x1418e4ed0  Havok/common/base/system/stacktracer/hkStackTracer.cpp:91
int capacityOrFlag(int apArg1)
{
    return (apArg1 != 0 ? apArg1 : 0x80000000);
}

// @f4 0x1418e4ef0  Havok/common/base/system/stacktracer/hkStackTracer.cpp:158
namespace ns_dumpStackTrace {
void hkOstream_operator_shl_char_2(void*, void*);

void dumpStackTrace_hkStackTracer(void* text, void* context)
{
    hkOstream_operator_shl_char_2(context, text);
}
}   // namespace ns_dumpStackTrace

// @f4 0x1418e4f00  Havok/common/base/container/array/hkArrayUtil.inl:10
namespace ns_hkArrayUtil_construct_hkStackTracer_CallTree_Node {
namespace hkStackTracer {
struct CallTree {
    // src: PC_PDB_2019 (hkStackTracer::CallTree::Node), 24 bytes
    struct Node {
        uint8_t m_data[24];
    };
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// A Node has a non-trivial construction path.
template <>
struct TraitValue<hkStackTracer::CallTree::Node> {
    enum { value = 1 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1418e4f00
template void hkArrayUtil::construct<hkStackTracer::CallTree::Node>(hkStackTracer::CallTree::Node* t, int n, hkTrait::TraitBool<true>);
}   // namespace ns_hkArrayUtil_construct_hkStackTracer_CallTree_Node

// @f4 0x1418e4f10  Havok/common/base/container/array/hkArrayUtil.inl:43
struct Element
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void hkArrayUtil_constructWithArray_hkStackTracer_CallTree_Node(Element* destination, int32_t count, Element* source)
{
    for (int32_t i = 0; i < count; ++i)
        destination[i] = source[i];
}

// @f4 0x1418e4f50  Havok/common/base/container/array/hkArrayUtil.inl:61
void hkArrayUtil_destruct_hkStackTracer_CallTree_Node()
{
}

// @f4 0x1418e4f60  Havok/common/base/math/functions/hkmathfuncs.h:1255
namespace ns_hkMath_swap_hkMemoryAllocator {
class hkMemoryAllocator;

namespace hkMath {
template <typename T>
void swap(T& x, T& y);
}

// src: PC_PDB_2019 0x1418e4f60
template <>
void hkMath::swap<hkMemoryAllocator*>(hkMemoryAllocator*& x, hkMemoryAllocator*& y) {
    hkMemoryAllocator* a = y;
    hkMemoryAllocator* b = x;
    x = a;
    y = b;
}
}   // namespace ns_hkMath_swap_hkMemoryAllocator

// @f4 0x1418e4f70  Havok/common/base/system/stacktracer/impl/hkstacktracerwin32.cxx:77
namespace ns_hkStackTracerImpl_ctor {
// src: PC_PDB_2019 0x1418e4f70
// hkStackTracerImpl::hkStackTracerImpl

struct _RTL_CRITICAL_SECTION
{
    unsigned char m_data[0x28];
};

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);

class hkStackTracerImpl
{
public:
    hkStackTracerImpl();

private:
    _RTL_CRITICAL_SECTION m_lock;    // 0x00
    bool m_lockInitialized;         // 0x28
    bool m_needsSymInitialize;      // 0x29
    bool m_initialized;             // 0x2A
};

hkStackTracerImpl::hkStackTracerImpl()
{
    m_needsSymInitialize = true;
    m_initialized = false;
    InitializeCriticalSection(&m_lock);
    m_lockInitialized = true;
}
}   // namespace ns_hkStackTracerImpl_ctor

// @f4 0x1418e4fb0  Havok/common/base/system/stacktracer/hkStackTracer.h:21
namespace ns_hkStackTracer_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkStackTracer_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkStackTracer_operator_delete

// @f4 0x1418e5010
namespace ns_hkStackTracer_scalar_deleting_dtor {
extern DWORD hkMemoryRouter_s_memoryRouter;

void hkStackTracer_dtor();

struct hkMemoryAllocator {
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* object, uint32_t size) = 0;
};

struct ThreadData {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkMemoryAllocator* reporter;
};

void* hkStackTracer_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkStackTracer_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData* data = (ThreadData*)TlsGetValue((*&hkMemoryRouter_s_memoryRouter));
        data->reporter->blockFree(object, 8);
    }
    return object;
}
}   // namespace ns_hkStackTracer_scalar_deleting_dtor

// @f4 0x1418e5060  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_clearAndDeallocate {
// src: PC_PDB_2019 0x1418e5060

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
}   // namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_clearAndDeallocate

// @f4 0x1418e50b0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkStackTracer
{
	namespace CallTree
	{
		struct Node
		{
			char m_pad[24];
		};
	}
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1418e50b0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkStackTracer::CallTree::Node>;
}   // namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_expandOne

// @f4 0x1418e5100  Havok/common/base/container/array/hkarray.inl:400
namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_insertAt {
// src: PC_PDB_2019 0x1418e5100
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.


namespace hkStackTracer
{
class CallTree
{
public:
    struct Node;
};
} // namespace hkStackTracer

typedef hkStackTracer::CallTree::Node CallTreeNode;

// The engine's dynamic array base: the storage, its size and its capacity with
// flags.
struct hkArrayBase
{
    CallTreeNode* m_data;   // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// The engine's splice routine, called by its original address.
extern void hkArrayBase_hkStackTracer_CallTree_Node_spliceInto(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, int j,
                          CallTreeNode const* t, int count);

// Inserts a run of nodes at an index: the run is spliced in at the front.
void hkArrayBase_hkStackTracer_CallTree_Node_insertAt(hkArrayBase* pArray, hkMemoryAllocator& alloc, int index, CallTreeNode const* p,
                   int numtoinsert)
{
    hkArrayBase_hkStackTracer_CallTree_Node_spliceInto(pArray, alloc, index, 0, p, numtoinsert);
}
}   // namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_insertAt

// @f4 0x1418e5120  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkStackTracer_CallTree_Node_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x1418e5180  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_spliceInto {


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
    // src: PC_PDB_2019 0x1418e5180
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

namespace hkStackTracer { namespace CallTree {
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};
} }

template void hkArrayBase<hkStackTracer::CallTree::Node>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkStackTracer::CallTree::Node const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkStackTracer_CallTree_Node_spliceInto

// @f4 0x1418e52a0  Havok/common/base/system/stacktracer/impl/hkstacktracerwin32.cxx:89
namespace ns_hkStackTracerImpl_ensureInitialized {
typedef uint64_t vfunc_t(...);

class hkStackTracerImpl;
class hkStackTracerImpl {
public:
    void ensureInitialized();
};

extern uint8_t * hkStackTracerDbghelpPath;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) vfunc_t * __stdcall GetProcAddress(uint8_t *, char *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall LoadLibraryA(char *);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(char *);

// src: PC_PDB_2019 0x1418e52a0
void hkStackTracerImpl::ensureInitialized()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v1;
    uint8_t * v2;
    vfunc_t * v3;
    uint8_t * v4;

    if (self[0x2a] == (uint8_t)0x0) {
        EnterCriticalSection(self);
        if (self[0x2a] == (uint8_t)0x0) {
            v2 = LoadLibraryA((char *)(hkStackTracerDbghelpPath));
            *(uint8_t * *)(self + 0x30) = v2;
            if (v2 == (uint8_t *)0x0) {
                OutputDebugStringA("Havok StackTracer: hkStackTracer: Unable to load dbghelp.dll\r\n");
            }
            if (*(int64_t *)(self + 0x30) != 0) {
                v2 = LoadLibraryA("kernel32.dll");
                *(uint8_t * *)(self + 0x38) = v2;
                if (v2 == (uint8_t *)0x0) {
                    OutputDebugStringA("Havok StackTracer: hkStackTracer: Unable to load kernel32.dll\r\n");
                }
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymInitialize");
                *(vfunc_t * *)(self + 0x40) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymRefreshModuleList");
                *(vfunc_t * *)(self + 0x48) = v3;
                if (v3 == (vfunc_t *)0x0) {
                    OutputDebugStringA("Havok StackTracer: Could not load symbol SymRefreshModuleList from dbghelp.dll, version too old, but will continue without it.\r\n");
                }
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymGetOptions");
                *(vfunc_t * *)(self + 0x50) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymSetOptions");
                *(vfunc_t * *)(self + 0x58) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymFromAddr");
                *(vfunc_t * *)(self + 0x60) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"StackWalk64");
                *(vfunc_t * *)(self + 0x68) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymFunctionTableAccess64");
                *(vfunc_t * *)(self + 0x70) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymGetModuleBase64");
                *(vfunc_t * *)(self + 0x78) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x30),"SymGetLineFromAddr64");
                *(vfunc_t * *)(self + 0x80) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x38),"RtlCaptureContext");
                *(vfunc_t * *)(self + 0x88) = v3;
                v3 = GetProcAddress(*(uint8_t * *)(self + 0x38),"RtlCaptureStackBackTrace");
                *(vfunc_t * *)(self + 0x90) = v3;
                if (self[0x29] != (uint8_t)0x0) {
                    v1 = (uint32_t)((*(vfunc_t *)(*(vfunc_t **)(self + 0x50)))());
                    (*(vfunc_t *)(*(vfunc_t **)(self + 0x58)))(v1 | 0x80000014);
                    v4 = GetCurrentProcess();
                    (*(vfunc_t *)(*(vfunc_t **)(self + 0x40)))(v4,0,1);
                }
                self[0x2a] = (uint8_t)0x1;
            }
        }

        LeaveCriticalSection(self);
        return;
    }
    return;
}
}   // namespace ns_hkStackTracerImpl_ensureInitialized

// @f4 0x142ae3070  Havok/common/base/system/stacktracer/impl/hkstacktracerwin32.cxx:165
namespace ns_init_stackTracerWin32DataBuf {
extern unsigned char stackTracerWin32DataBuf[];
extern bool stackTracerWin32DataBuf_m_lockInitialized;

void atexit_atonexit(void (*)());
void atexit_stackTracerWin32DataBuf();
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void init_stackTracerWin32DataBuf()
{
    InitializeCriticalSection(stackTracerWin32DataBuf);
    stackTracerWin32DataBuf_m_lockInitialized = true;
    atexit_atonexit(atexit_stackTracerWin32DataBuf);
}
}   // namespace ns_init_stackTracerWin32DataBuf

// @f4 0x142bfcaf0
namespace ns_atexit_stackTracerWin32DataBuf {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION stackTracerWin32DataBuf;
extern bool stackTracerWin32DataBuf_m_lockInitialized;

void atexit_stackTracerWin32DataBuf()
{
    stackTracerWin32DataBuf_m_lockInitialized = false;
    DeleteCriticalSection(&stackTracerWin32DataBuf);
}
}   // namespace ns_atexit_stackTracerWin32DataBuf
