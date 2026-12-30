// Functions of Havok/common/base/system/io/iarchive/hkIArchive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "shared/HkReferencedObject.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "havok_base.h"
#include "types/hkStreamReader.h"

// @f4 0x141941100  Havok/common/base/system/io/iarchive/hkIArchive.cpp:16
namespace ns_hkIArchive_ctor_hkStreamReader {

extern void* hkIArchive_vftable; // hkIArchive vtable (unnamed in the symbol map)

// hkBaseObject's vtable pointer is written by hand because the game's vtable has no symbol.
class hkReferencedObject
{
public:
    hkReferencedObject(void** vtable) : m_countAndSize(0xFFFF0001) { vtbl = vtable; }
    void** vtbl;
    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                long old = m_countAndSize;
                long updated = ((old + 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
        }
    }
    union
    {
        mutable volatile long m_countAndSize; // 0x08
        struct
        {
            unsigned short m_referenceCount;  // 0x08
            unsigned short m_memSizeAndFlags; // 0x0A
        };
    };
};



class hkIArchive : public hkReferencedObject
{
public:
    hkIArchive(hkStreamReader* sb, hkBool bs);
    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

hkIArchive::hkIArchive(hkStreamReader* sb, hkBool bs) : hkReferencedObject(&hkIArchive_vftable), m_streamReader(sb), m_byteSwap(bs)
{
}
}   // namespace ns_hkIArchive_ctor_hkStreamReader

// @f4 0x141941200  Havok/common/base/system/io/iarchive/hkIArchive.cpp:27
namespace ns_hkIArchive_ctor_int {
struct hkIArchive;
struct Object2;
struct hkMemoryAllocator;

struct hkIArchive
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkIArchive_vftable[];
void* hkMemoryStreamReader_ctor(void*, void*, int, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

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

hkIArchive* hkIArchive_ctor_int(hkIArchive* apArg1, void* mem, int memSize, unsigned char byteswap)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkIArchive_vftable;
    (&apArg1->m10)[0] = 0;
    apArg1->m18 = byteswap;
    Object2* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->blockAlloc(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = hkMemoryStreamReader_ctor(result2, mem, memSize, 0 + 2);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && apArg1->m10 != value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace ns_hkIArchive_ctor_int

// @f4 0x141941360  Havok/common/base/system/io/iarchive/hkIArchive.cpp:43
namespace ns_hkIArchive_readArrayFloat32 {
class hkStreamReader;


class hkIArchive : public hkReferencedObject {
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
    void readArrayFloat32(double* buf, int nelem);

    hkStreamReader* m_streamReader;
    char m_byteSwap;
};

// src: PC_PDB_2019 0x141941360
void hkIArchive::readArrayFloat32(double* buf, int nelem)
{
    for (int i = 0; i < nelem; ++i) {
        float f;
        readArrayGeneric(&f, sizeof(float), 1);
        buf[i] = f;
    }
}
}   // namespace ns_hkIArchive_readArrayFloat32

// @f4 0x1419413e0  Havok/common/base/system/io/iarchive/hkIArchive.cpp:53
// src: PC_PDB_2019 0x1419413e0


class hkIArchive {
public:
    void readArrayGeneric(void* array, int elemSize, int numElem);

    uint8_t m_unk00[0x10];
    hkStreamReader* m_streamReader;
    uint8_t m_byteSwap;
};

static inline void swapBytes(uint8_t& a, uint8_t& b) {
    uint8_t tmp = a;
    a = b;
    b = tmp;
}

void hkIArchive::readArrayGeneric(void* array, int elemSize, int numElem) {
    m_streamReader->read(array, elemSize * numElem);
    if (m_byteSwap) {
        switch (elemSize) {
        case 2: {
            uint8_t* p = (uint8_t*)array;
            for (int i = 0; i < numElem; ++i, p += 2) {
                swapBytes(p[0], p[1]);
            }
            break;
        }
        case 4: {
            uint8_t* p = (uint8_t*)array;
            for (int i = 0; i < numElem; ++i, p += 4) {
                swapBytes(p[0], p[3]);
                swapBytes(p[1], p[2]);
            }
            break;
        }
        case 8: {
            uint8_t* p = (uint8_t*)array;
            for (int i = 0; i < numElem; ++i, p += 8) {
                swapBytes(p[0], p[7]);
                swapBytes(p[1], p[6]);
                swapBytes(p[2], p[5]);
                swapBytes(p[3], p[4]);
            }
            break;
        }
        }
    }
}

// @f4 0x141941500  Havok/common/base/system/io/iarchive/hkIArchive.cpp:119
namespace ns_hkIArchive_readRaw {
struct hkIArchive;
struct hkStreamReader;

struct hkIArchive
{
    uint8_t pad0[0x10];
    hkStreamReader* m_streamReader; // +0x10
    void readRaw();
};

struct hkStreamReader
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk();
    virtual void read();
};


void hkIArchive::readRaw()
{
    m_streamReader->read();
}
}   // namespace ns_hkIArchive_readRaw

// @f4 0x141941520  Havok/common/base/system/io/iarchive/hkIArchive.cpp:124
namespace ns_hkIArchive_isOk {
struct Object;
struct hkStreamReader;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    hkStreamReader* m10; // +0x10
};

struct hkStreamReader
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual Object3* isOk(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};

struct Object4
{
    unsigned char m0; // +0x0
};


void* hkIArchive_isOk(Object* apArg1, Object4* apArg2)
{
    __int64 tmp;
    if (apArg1->m10 != 0)
    {
        if (apArg1->m10->isOk(&tmp)->m0 != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkIArchive_isOk

// @f4 0x141941560  Havok/common/base/system/io/iarchive/hkIArchive.cpp:129
uint64_t hkIArchive_getStreamReader(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x141941570  Havok/common/base/system/io/iarchive/hkIArchive.cpp:134
namespace ns_hkIArchive_setStreamReader {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkIArchive : public hkReferencedObject
{
public:
    void setStreamReader(hkStreamReader* newBuf);


    hkRefPtr<hkStreamReader> m_streamReader;
};

// src: PC_PDB_2019 0x141941570
void hkIArchive::setStreamReader(hkStreamReader* newBuf)
{
    m_streamReader = newBuf;
}
}   // namespace ns_hkIArchive_setStreamReader

// @f4 0x141941610  Havok/common/base/system/io/iarchive/hkIArchive.h:20
namespace ns_hkIArchive_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkIArchive : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141941610 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkIArchive::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace ns_hkIArchive_operator_delete

// @f4 0x141941660
namespace ns_hkIArchive_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkIArchive_dtor(hkReferencedObject* self);

void* hkIArchive_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkIArchive_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkIArchive_scalar_deleting_dtor
