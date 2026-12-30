// src/f4staging/f4blk_141bb0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiObject.h"
#include "MemoryManager.h"

// @f4 0x141bba480
namespace f4m_141bba480 {
// src: PC_PDB_2019 0x141bba480

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern void* DAT_145c0a208;
    extern void* DAT_145c0a210;
    extern unsigned char DAT_145c0a218;
}

void FUN_141b0f450(char* cbuffer, unsigned int* fence);
void* NiMalloc(size_t size);

class NiStream;

typedef NiObject* (*CreateFn)();
typedef void (__cdecl *LoadFn)(NiStream&, NiObject*);

class NiMemObject {
public:
    static void* operator new(size_t uiSize) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)DAT_1438cc980)->Allocate(uiSize, 0, false);
    }
};

template <class T>
class NiTPointerAllocator {
};

template <class TKey, class TVAL>
class NiTMapItem {
public:
    NiTMapItem* m_pkNext;
    TKey m_key;
    TVAL m_val;
};

template <class TheAllocator, class TKey, class TVAL>
class NiTMapBase : public NiMemObject {
public:
    NiTMapBase(unsigned int uiHashSize) {
        m_uiHashSize = uiHashSize;
        m_uiCount = 0;
        m_ppkHashTable = (void**)NiMalloc(uiHashSize * sizeof(void*));
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(void*));
    }
    virtual ~NiTMapBase() throw() {}

    unsigned int m_uiHashSize;   // +0x08
    char m_pad0[4];              // +0x0c
    void** m_ppkHashTable;       // +0x10
    unsigned int m_uiCount;      // +0x18
    char m_pad1[4];              // +0x1c
};

template <class T>
class NiTStringPointerMap : public NiTMapBase<NiTPointerAllocator<size_t>, char const*, T> {
public:
    NiTStringPointerMap(unsigned int uiHashSize)
        : NiTMapBase<NiTPointerAllocator<size_t>, char const*, T>(uiHashSize) {
        m_bAutoGrow = false;
    }

    bool m_bAutoGrow;   // +0x20
    char m_pad2[7];     // +0x21
};

template <class T, class Alloc>
class NiTArray : public NiMemObject {
public:
    NiTArray() {
        m_usMaxSize = 0;
        m_usSize = 0;
        m_usESize = 0;
        m_usGrowBy = 3;
        m_pBase = 0;
    }
    virtual ~NiTArray() throw() {}

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTMallocInterface {
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray() throw() {
    }
};

class NiStream {
public:
    static void _SDMInit() throw();
};

void NiStream::_SDMInit() throw()
{
    DAT_145c0a208 = new NiTStringPointerMap<CreateFn>(59);
    DAT_145c0a210 = new NiTPrimitiveArray<LoadFn>();
    DAT_145c0a218 = 1;
}
}   // namespace f4m_141bba480
