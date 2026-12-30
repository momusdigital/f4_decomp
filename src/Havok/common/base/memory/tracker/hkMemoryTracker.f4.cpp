// Functions of Havok/common/base/memory/tracker/hkMemoryTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "havok_base.h"

// @f4 0x141ac3320  Havok/common/base/memory/tracker/hkMemoryTracker.cpp:49
namespace ns_hkMemoryTracker_findTypeDefinition {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)



// src: Havok (hkAllocateStack / hkDeallocateStack)
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return (T*)stack.fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127);
}

template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkLocalBuffer<T>, a scratch buffer taken from the thread's LIFO allocator)
template <class T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int n) : m_size(n) { m_p = hkAllocateStack<T>(n); }
    ~hkLocalBuffer() { hkDeallocateStack(m_p, m_size); }

    T& operator[](int i) { return m_p[i]; }
    T* begin() { return m_p; }

    T* m_p;       // 00
    int m_size;   // 08
};

// src: Havok (hkSubString, a [start, end) slice of a string)
struct hkSubString
{
    int length() const { return int(m_end - m_start); }

    const char* m_start;   // 00
    const char* m_end;     // 08
};

// src: Havok (hkString)
namespace hkString
{
    void strNcpy(char* dst, const char* src, int n);
}

// src: PC_PDB_2019 (hkMemoryTracker, Havok/Common/Base/Memory/Tracker/hkMemoryTracker.h)
class hkMemoryTracker
{
public:
    // src: PC_PDB_2019 (hkMemoryTracker::TypeDefinition)
    struct TypeDefinition
    {
        const char* m_typeName;      // 00
        const char* m_library;       // 08
        unsigned short m_size;       // 10
        unsigned char m_alignment;   // 12
        unsigned char m_type;        // 13
    };

    virtual ~hkMemoryTracker() {}
    virtual void onNewReferencedObject(const char* typeName, unsigned __int64 size, void* ptr) = 0;
    virtual void onDeleteReferencedObject(void* ptr) = 0;
    virtual void onNewObject(const char* typeName, unsigned __int64 size, void* ptr) = 0;
    virtual void onDeleteObject(void* ptr) = 0;
    virtual void onNewRaw(const char* name, unsigned __int64 size, void* ptr) = 0;
    virtual void onDeleteRaw(void* ptr) = 0;
    virtual void addTypeDefinition(const TypeDefinition& def) = 0;
    virtual const TypeDefinition* findTypeDefinition(const char* name) = 0;

    const TypeDefinition* findTypeDefinition(const hkSubString& name);
};

// src: PC_PDB_2019 0x141ac3320
const hkMemoryTracker::TypeDefinition* hkMemoryTracker::findTypeDefinition(const hkSubString& name)
{
    hkLocalBuffer<char> buffer(name.length() + 1);
    hkString::strNcpy(buffer.begin(), name.m_start, name.length());
    buffer[name.length()] = 0;
    return findTypeDefinition(buffer.begin());
}
}   // namespace ns_hkMemoryTracker_findTypeDefinition
