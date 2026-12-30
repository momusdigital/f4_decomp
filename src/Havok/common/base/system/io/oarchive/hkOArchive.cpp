// Functions of Havok/common/base/system/io/oarchive/hkOArchive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <algorithm>
#include <string.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/ThreadData.h"
#include "havok_base.h"
#include "fields/hkOArchive.h"

// @f4 0x1417c5600  Havok/common/base/system/io/oarchive/hkOArchive.cpp:18
namespace ns_hkOArchive_ctor_hkStreamWriter {
class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(hkStreamWriter* sw, hkBool bs);

private:
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// src: PC_PDB_2019 0x1417c5600
hkOArchive::hkOArchive(hkStreamWriter* sw, hkBool bs) : m_writer(sw), m_byteSwap(bs)
{
}
}   // namespace ns_hkOArchive_ctor_hkStreamWriter

// @f4 0x1417c57e0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:35
namespace ns_hkOArchive_ctor_hkArray {
struct hkOArchive;
struct Object2;
struct hkMemoryAllocator;

struct hkOArchive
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
extern unsigned char hkOArchive_vftable[];
void* hkArrayStreamWriter_ctor(void*, void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, void*, unsigned char);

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

hkOArchive* hkOArchive_ctor_hkArray(hkOArchive* apArg1, void* arr, unsigned char bs)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkOArchive_vftable;
    (&apArg1->m10)[0] = 0;
    apArg1->m18 = bs;
    Object2* result = (Object2*)(TlsGetValue(hkMemoryRouter_s_memoryRouter, arr, bs));
    void* result2 = result->m58->blockAlloc(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = hkArrayStreamWriter_ctor(result2, arr, 0 + 1);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && apArg1->m10 != value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace ns_hkOArchive_ctor_hkArray

// @f4 0x1417c5920  Havok/common/base/system/io/oarchive/hkOArchive.cpp:48
namespace ns_hkOArchive_write8 {
class hkOArchive : public hkReferencedObject {
public:
    void write8u(signed char u);
    hkRefPtr<hkStreamWriter> m_writer;   // 10
    bool m_byteSwap;                     // 18
};

// src: PC_PDB_2019 0x1417c5920
void hkOArchive::write8u(signed char c) {
    m_writer->write(&c, 1);
}
}   // namespace ns_hkOArchive_write8

// @f4 0x1417c5950  Havok/common/base/system/io/oarchive/hkOArchive.cpp:53
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void hkOArchive_write8u(int64_t self,uint8_t u)
{

  ((Callback3V)(*(uint64_t *)(**(int64_t * *)&((fields::hkOArchive *)self)->m_writer_m_pntr + 0x28)))((uint64_t)(*(int64_t * *)&((fields::hkOArchive *)self)->m_writer_m_pntr), (uint64_t)(&u), (uint64_t)(1));
  return;
}

// @f4 0x1417c5980  Havok/common/base/system/io/oarchive/hkOArchive.cpp:58
namespace ns_hkOArchive_write16 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const *, int, int);
public:
    void write16(short value);
};

void hkOArchive::write16(short i)
{
    writeArrayGeneric(&i, 2, 1);
}
}   // namespace ns_hkOArchive_write16

// @f4 0x1417c59b0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:63
namespace ns_hkOArchive_write16u {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const *, int, int);
public:
    void write16u(uint16_t value);
};

void hkOArchive::write16u(uint16_t u)
{
    writeArrayGeneric(&u, 2, 1);
}
}   // namespace ns_hkOArchive_write16u

// @f4 0x1417c59e0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:68
namespace ns_hkOArchive_write32 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const * data, int count, int size);
public:
    void write32(int value);
};

void hkOArchive::write32(int i)
{
    writeArrayGeneric(&i, 4, 1);
}
}   // namespace ns_hkOArchive_write32

// @f4 0x1417c5a10  Havok/common/base/system/io/oarchive/hkOArchive.cpp:73
namespace ns_hkOArchive_write32u {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const * data, int count, int size);
public:
    void write32u(unsigned int value);
};

void hkOArchive::write32u(unsigned int u)
{
    writeArrayGeneric(&u, 4, 1);
}
}   // namespace ns_hkOArchive_write32u

// @f4 0x1417c5a40  Havok/common/base/system/io/oarchive/hkOArchive.cpp:78
namespace ns_hkOArchive_write64 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const* data, int count, int elementSize);
public:
    void write64(void const* value);
};

void hkOArchive::write64(void const* i)
{
    (this)->writeArrayGeneric(&i, 8, 1);
}
}   // namespace ns_hkOArchive_write64

// @f4 0x1417c5a70  Havok/common/base/system/io/oarchive/hkOArchive.cpp:83
namespace ns_hkOArchive_write64u {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const* data, int count, int elementSize);
public:
    void write64u(void const* value);
};

void hkOArchive::write64u(void const* u)
{
    (this)->writeArrayGeneric(&u, 8, 1);
}
}   // namespace ns_hkOArchive_write64u

// @f4 0x1417c5aa0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:88
void hkOArchive_writeArrayGeneric(void*,double*,int,int);

void hkOArchive_writeFloat32(void* owner, float value)
{
    hkOArchive_writeArrayGeneric(owner, (double*)&value, 4, 1);
}

// @f4 0x1417c5ad0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:93
void hkOArchive_writeArrayGeneric(void* owner, double* value, int count, int flags);

void hkOArchive_writeDouble64(void* owner, double value)
{
    hkOArchive_writeArrayGeneric(owner, &value, 8, 1);
}

// @f4 0x1417c5b60  Havok/common/base/system/io/oarchive/hkOArchive.cpp:117
void hkOArchive_writeArrayGeneric(void*, void*, int, int);

void hkOArchive_writeArray16u(void* apArg1, void* apArg2, int apArg3)
{
    hkOArchive_writeArrayGeneric(apArg1, apArg2, 2, apArg3);
}

// @f4 0x1417c5b80  Havok/common/base/system/io/oarchive/hkOArchive.cpp:122
void hkOArchive_writeArrayGeneric(void*, void*, int, int);

void hkOArchive_writeArray32(void* apArg1, void* apArg2, int apArg3)
{
    hkOArchive_writeArrayGeneric(apArg1, apArg2, 4, apArg3);
}

// @f4 0x1417c5ba0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:127
void hkOArchive_writeArrayGeneric(void*, void*, int, int);

void hkOArchive_writeArray32u(void* apArg1, void* apArg2, int apArg3)
{
    hkOArchive_writeArrayGeneric(apArg1, apArg2, 4, apArg3);
}

// @f4 0x1417c5bc0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:132
void hkOArchive_writeArrayGeneric(void*, void*, int, int);

void hkOArchive_writeArray64(void* apArg1, void* apArg2, int apArg3)
{
    hkOArchive_writeArrayGeneric(apArg1, apArg2, 8, apArg3);
}

// @f4 0x1417c5be0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:137
void hkOArchive_writeArrayGeneric(void*, void*, int, int);

void hkOArchive_writeArray64u(void* apArg1, void* apArg2, int apArg3)
{
    hkOArchive_writeArrayGeneric(apArg1, apArg2, 8, apArg3);
}

// @f4 0x1417c5c00  Havok/common/base/system/io/oarchive/hkOArchive.cpp:142
void hkOArchive_writeArrayGeneric(void*, void*, int, int);

void hkOArchive_writeArrayFloat32(void* apArg1, void* apArg2, int apArg3)
{
    hkOArchive_writeArrayGeneric(apArg1, apArg2, 4, apArg3);
}

// @f4 0x1417c5c20  Havok/common/base/system/io/oarchive/hkOArchive.cpp:147
namespace ns_hkOArchive_writeArrayFloat32_double {


class hkOArchive : public hkReferencedObject
{
public:
    void hkOArchive_writeFloat32(float f);
    void writeArrayFloat32(const double* array, int nelem);
    hkStreamWriter* m_writer;   // 0x10
    char m_byteSwap;            // 0x18
};

// src: PC_PDB_2019 0x1417c5c20
void hkOArchive::writeArrayFloat32(const double* array, int nelem)
{
    for (int i = 0; i < nelem; i++)
        hkOArchive_writeFloat32((float)array[i]);
}
}   // namespace ns_hkOArchive_writeArrayFloat32_double

// @f4 0x1417c5ca0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:172
namespace ns_hkOArchive_writeArrayGeneric {
class hkOArchive : public hkReferencedObject
{
public:
    void writeArrayGeneric(const void* ptr, int elemSize, int arraySize);
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// Byte copy with an int count; the game calls it at this address, which the symbol map does not tie to hkString::memCpy.
void hkString_memCpy(void* dst, const void* src, int nbytes);

// src: PC_PDB_2019 0x1417c5ca0
void hkOArchive::writeArrayGeneric(const void* ptr, int elemSize, int arraySize)
{
    if (!m_byteSwap)
    {
        m_writer->write(ptr, elemSize * arraySize);
    }
    else
    {
        hkUint8 buf[512]; // Scratch buffer for byte-swapped output.
        const hkUint8* source = static_cast<const hkUint8*>(ptr);
        int remaining = elemSize * arraySize;
        const int capacity = sizeof(buf);
        int bytes = capacity;
        int elements = bytes / elemSize;
        const int tail = remaining % capacity;
        const int tailElements = tail / elemSize;

        while (remaining > 0)
        {
            if (remaining < capacity)
            {
                bytes = tail;
                elements = tailElements;
            }

            hkString_memCpy(buf, source, bytes);
            switch (elemSize)
            {
            case 2:
            {
                hkUint8* element = buf;
                for (int i = 0; i < elements; ++i)
                {
                    std::swap(element[0], element[1]);
                    element += 2;
                }
                break;
            }
            case 4:
            {
                hkUint8* element = buf;
                for (int i = 0; i < elements; ++i)
                {
                    std::swap(element[0], element[3]);
                    std::swap(element[1], element[2]);
                    element += 4;
                }
                break;
            }
            case 8:
            {
                hkUint8* element = buf;
                for (int i = 0; i < elements; ++i)
                {
                    std::swap(element[0], element[7]);
                    std::swap(element[1], element[6]);
                    std::swap(element[2], element[5]);
                    std::swap(element[3], element[4]);
                    element += 8;
                }
                break;
            }
            }
            m_writer->write(buf, bytes);
            source += bytes;
            remaining -= bytes;
        }
    }
}
}   // namespace ns_hkOArchive_writeArrayGeneric

// @f4 0x1417c5ea0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:262
namespace ns_hkOArchive_writeRaw {
struct hkOArchive;
struct hkStreamWriter;

struct hkOArchive
{
    uint8_t pad0[0x10];
    hkStreamWriter* m10; // +0x10
    void writeRaw();
};

struct hkStreamWriter
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk();
    virtual void write();
};


void hkOArchive::writeRaw()
{
    m10->write();
}
}   // namespace ns_hkOArchive_writeRaw

// @f4 0x1417c5ec0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:267
// src: PC_PDB_2019 0x1417c5ec0  hkOArchive::setByteSwap
struct hkOArchive
{
    uint8_t pad0[0x18];       // 0x00
    uint8_t byteSwap;         // 0x18
    void setByteSwap(int on);
};

void hkOArchive::setByteSwap(int on)
{
    byteSwap = (uint8_t)on;
}

// @f4 0x1417c5ed0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:272
namespace ns_hkOArchive_getByteSwap {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkOArchive_getByteSwap(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m18;
    return apArg2;
}
}   // namespace ns_hkOArchive_getByteSwap

// @f4 0x1417c5ee0  Havok/common/base/system/io/oarchive/hkOArchive.cpp:277
namespace ns_hkOArchive_isOk {
struct Object;
struct hkStreamWriter;

struct Object
{
    uint8_t pad0[0x10];
    hkStreamWriter* m10; // +0x10
};

struct hkStreamWriter
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk(void*);
};


void* hkOArchive_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m10->isOk(apArg2);
    return apArg2;
}
}   // namespace ns_hkOArchive_isOk

// @f4 0x1417c5f10  Havok/common/base/system/io/oarchive/hkOArchive.cpp:282
uint64_t hkOArchive_getStreamWriter(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1417c5f20  Havok/common/base/system/io/oarchive/hkOArchive.cpp:287
namespace ns_hkOArchive_setStreamWriter {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;


class hkOArchive : public hkReferencedObject
{
public:
    void setStreamWriter(hkStreamWriter* newWriter);


    hkRefPtr<hkStreamWriter> m_writer;
};

// src: PC_PDB_2019 0x1417c5f20
void hkOArchive::setStreamWriter(hkStreamWriter* newWriter)
{
    m_writer = newWriter;
}
}   // namespace ns_hkOArchive_setStreamWriter

// @f4 0x1417c5fc0  Havok/common/base/system/io/oarchive/hkOArchive.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkOArchive_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1417c6010
namespace ns_hkOArchive_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


extern void hkOArchive_dtor(hkReferencedObject* self);

void* hkOArchive_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkOArchive_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkOArchive_scalar_deleting_dtor
