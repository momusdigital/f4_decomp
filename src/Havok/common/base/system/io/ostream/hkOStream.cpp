// Functions of Havok/common/base/system/io/ostream/hkOStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <stdarg.h>
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkRefObj.h"
#include "shared/HashSlot.h"
#include "shared/HashTable.h"
#include "fields/hkOstream.h"

// @f4 0x14174cb40  Havok/common/base/system/io/ostream/hkOstream.cpp:42
namespace ns_hkOstream_ctor_hkStreamWriter {
struct hkOstream;

class hkStreamWriter;
struct hkOstream
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_writer_m_pntr; // +0x10
};

extern unsigned char hkOstream_vftable[];

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkOstream_ctor_hkStreamWriter(hkOstream* apThis, hkStreamWriter* sw)
{
    apThis->m_memSizeAndRefCount = 0xffff0001;
    apThis->m0 = hkOstream_vftable;
    if (sw != 0)
    {
        HkAddReference(sw);
    }
    apThis->m_writer_m_pntr = sw;
    return apThis;
}
}   // namespace ns_hkOstream_ctor_hkStreamWriter

// @f4 0x14174cba0  Havok/common/base/system/io/ostream/hkOstream.cpp:46
namespace ns_hkOstream_ctor_char {
// src: PC_PDB_2019 0x14174cba0
class __declspec(novtable) hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() { m_countAndSize = (long)0xFFFF0001; }
    virtual void V1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject() const; // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};


template <class T> class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    void operator=(hkRefNew<T> rp)
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.stealOwnership();
    }
    T* m_pntr;
};


class hkFileSystem
{
public:
    enum OpenFlags { OPEN_DEFAULT = 3 };
    virtual ~hkFileSystem();
    virtual void V1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void openReader();
    virtual hkRefNew<hkStreamWriter> openWriter(const char* name, OpenFlags flags); // slot 5
};
extern hkFileSystem* hkSingleton_hkFileSystem_s_instance; // hkSingleton<hkFileSystem>::s_instance

class hkOstream : public hkReferencedObject
{
public:
    hkOstream(const char* filename);
    virtual ~hkOstream();
    hkRefPtr<hkStreamWriter> m_writer;
};

hkOstream::hkOstream(const char* filename)
{
    m_writer = hkSingleton_hkFileSystem_s_instance->openWriter(filename, hkFileSystem::OPEN_DEFAULT);
}
}   // namespace ns_hkOstream_ctor_char

// @f4 0x14174cd20  Havok/common/base/system/io/ostream/hkOstream.cpp:56
namespace ns_hkOstream_ctor_hkArray {
struct hkOstream;
struct Object2;
struct hkMemoryAllocator;

class hkStreamWriter;
struct hkOstream
{
    void* m0;
    unsigned int m_memSizeAndRefCount;
    uint8_t padc[0x4];
    void* m_writer;
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkOstream_vftable[];
void* hkArrayStreamWriter_ctor(void*, void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, void*);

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

hkOstream* hkOstream_ctor_hkArray(hkOstream* apArg1, void* buf)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    (&apArg1->m0)[0] = hkOstream_vftable;
    apArg1->m_writer = 0;
    Object2* result = (Object2*)(TlsGetValue(hkMemoryRouter_s_memoryRouter, buf));
    void* result2 = result->m58->blockAlloc(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = hkArrayStreamWriter_ctor(result2, buf, 0 + 1);
        value4 = result3;
    }
    if (apArg1->m_writer != 0 && apArg1->m_writer != value4)
    {
        HkRemoveReference(apArg1->m_writer);
    }
    apArg1->m_writer = value4;
    return apArg1;
}
}   // namespace ns_hkOstream_ctor_hkArray

// @f4 0x14174ceb0  Havok/common/base/system/io/ostream/hkOstream.cpp:67
namespace ns_hkOstream_dtor {
struct hkOstream;

class hkStreamWriter;
struct hkOstream
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hkStreamWriter* m_writer; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkOstream_vftable[];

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

void* hkOstream_dtor(hkOstream* apArg1)
{
    apArg1->m0 = hkOstream_vftable;
    if (apArg1->m_writer != 0)
    {
        HkRemoveReference(apArg1->m_writer);
    }
    apArg1->m_writer = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkOstream_dtor

// @f4 0x14174cf30  Havok/common/base/system/io/ostream/hkOstream.cpp:71
namespace ns_hkOstream_isOk {
struct Object;
struct hkStreamWriter;
struct Object3;
struct Object4;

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


void* hkOstream_isOk(Object* apArg1, Object4* apArg2)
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
}   // namespace ns_hkOstream_isOk

// @f4 0x14174cf70  Havok/common/base/system/io/ostream/hkOstream.cpp:76
namespace ns_hkOstream_operator_shl {
extern const char str_p[];

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void hkString_snprintf(void* buffer, unsigned int size, const char* format, void* arg);
void writeString_hkOStream(void* owner, void* buffer);

Context* hkOstream_operator_shl(Context* context, void* p)
{
    char buf[0x2750 - 0x28];

    hkString_snprintf(buf, sizeof(buf), str_p, p);
    writeString_hkOStream(context->unk10, buf);

    return context;
}
}   // namespace ns_hkOstream_operator_shl

// @f4 0x14174cfc0  Havok/common/base/system/io/ostream/hkOstream.cpp:84
namespace ns_hkOstream_operator_shl_hkBool {
// src: Havok 2014.1.0 SDK, Common/Base/System/Io/OStream/hkOStream.h, Common/Base/System/Io/Writer/hkStreamWriter.h,
// Common/Base/Object/hkBaseObject.h, Common/Base/Object/hkReferencedObject.h, Common/Base/Types/hkRefPtr.h and
// hkRefPtr.inl, Common/Base/Types/hkBaseTypes.h

typedef unsigned int hkUint32;






// writeString(hkStreamWriter*, const char*), file-static in hkOStream (src: PDB 1.10.155)
void writeString_hkOStream(hkStreamWriter* sb, const char* s);

class hkOstream : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x14174cfc0
    hkOstream& operator<<(hkBool b);

protected:
    hkRefPtr<hkStreamWriter> m_writer;
};

// src: PC_PDB_2019 0x14174cfc0 (function name)
// src: PDB 1.10.155 (parameter names)
hkOstream& hkOstream::operator<<(hkBool b)
{
    writeString_hkOStream(m_writer, b ? "true" : "false");
    return *this;
}
}   // namespace ns_hkOstream_operator_shl_hkBool

// @f4 0x14174d000  Havok/common/base/system/io/ostream/hkOstream.cpp:90
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

int64_t hkOstream_operator_shl_char(int64_t self,uint8_t c)
{

  ((Callback3V)(*(uint64_t *)(**(int64_t * *)&((fields::hkOstream *)self)->m_writer_m_pntr + 0x28)))((uint64_t)(*(int64_t * *)&((fields::hkOstream *)self)->m_writer_m_pntr), (uint64_t)(&c), (uint64_t)(1));
  return self;
}

// @f4 0x14174d030  Havok/common/base/system/io/ostream/hkOstream.cpp:96
namespace ns_hkOstream_operator_shl_char_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void writeString_hkOStream(void*);

void* hkOstream_operator_shl_char_2(Object* apArg1)
{
    writeString_hkOStream(apArg1->m10);
    return apArg1;
}
}   // namespace ns_hkOstream_operator_shl_char_2

// @f4 0x14174d060  Havok/common/base/system/io/ostream/hkOstream.cpp:102
namespace ns_hkOstream_operator_shl_short {
extern uint8_t str_i;

struct WorkBuffer {
    uint8_t bytes[0x2730];
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void hkString_snprintf(void* buffer, uint32_t size, const uint8_t* data, int32_t value);
void writeString_hkOStream(void* target, const void* buffer);

Owner* hkOstream_operator_shl_short(Owner* owner, int16_t s)
{
    WorkBuffer buf;
    hkString_snprintf(&buf, 0x2728, &str_i, s);
    writeString_hkOStream(owner->unk10, &buf);
    return owner;
}
}   // namespace ns_hkOstream_operator_shl_short

// @f4 0x14174d0b0  Havok/common/base/system/io/ostream/hkOstream.cpp:110
namespace ns_hkOstream_operator_shl_ushort {
struct Self {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern uint8_t str_u;

void hkString_snprintf(void* buffer, uint32_t size, const void* data, uint16_t value);
void writeString_hkOStream(void* target, const void* buffer);

Self* hkOstream_operator_shl_ushort(Self* self, uint16_t s)
{
    uint8_t buf[0x2728];
    hkString_snprintf(buf, sizeof(buf), &str_u, s);
    writeString_hkOStream(self->unk10, buf);
    return self;
}
}   // namespace ns_hkOstream_operator_shl_ushort

// @f4 0x14174d100  Havok/common/base/system/io/ostream/hkOstream.cpp:118
namespace ns_hkOstream_operator_shl_int {
struct ParserContext
{
    uint64_t unk00;
    uint64_t unk08;
    void* destination;
};

extern char str_i[];
void hkString_snprintf(void*,unsigned int,const char*,void*);
void writeString_hkOStream(void*,void*);

ParserContext* hkOstream_operator_shl_int(ParserContext* context, uint32_t i)
{
    char buf[0x2728];
    hkString_snprintf(buf, sizeof(buf), str_i, (void*)i);
    writeString_hkOStream(context->destination, buf);
    return context;
}
}   // namespace ns_hkOstream_operator_shl_int

// @f4 0x14174d150  Havok/common/base/system/io/ostream/hkOstream.cpp:126
namespace ns_hkOstream_operator_shl_uint {
struct ParserContext
{
    uint64_t unk00;
    uint64_t unk08;
    void* destination;
};

extern char str_u[];
void hkString_snprintf(void*,unsigned int,const char*,void*);
void writeString_hkOStream(void*,void*);

ParserContext* hkOstream_operator_shl_uint(ParserContext* context, uint32_t u)
{
    char buf[0x2728];
    hkString_snprintf(buf, sizeof(buf), str_u, (void*)u);
    writeString_hkOStream(context->destination, buf);
    return context;
}
}   // namespace ns_hkOstream_operator_shl_uint

// @f4 0x14174d1a0  Havok/common/base/system/io/ostream/hkOstream.cpp:151
extern const char str_f[];
int hkString_snprintf(char*,int,const char*,...); void writeString_hkOStream(void*,void*);
void* FUN(void* self, float val);
void* FUN(void* self, float val)
{
    char buf[0x2730]; double d=val; hkString_snprintf(buf,0x2728,str_f,d); writeString_hkOStream(*(void**)((char*)self+0x10),buf); return self;
}

// @f4 0x14174d200  Havok/common/base/system/io/ostream/hkOstream.cpp:134
namespace ns_hkOstream_operator_shl_hkSimdFloat32 {
extern char str_f[];
extern int hkString_snprintf(char* buffer, int count, const char* format, ...);
extern void writeString_hkOStream(void* writer, char* text);

class hkSimdFloat32 {
public:
    float value;
};


class hkStreamWriter;
class hkOstream : public hkReferencedObject {
public:
    hkStreamWriter* m_writer;
    hkOstream& operator<<(hkSimdFloat32 const& f);
};

// src: PC_PDB_2019 0x14174d200
hkOstream& hkOstream::operator<<(hkSimdFloat32 const& f)
{
    char buf[0x2728];
    hkString_snprintf(buf, 0x2728, str_f, (double)f.value);
    writeString_hkOStream(m_writer, buf);
    return *this;
}
}   // namespace ns_hkOstream_operator_shl_hkSimdFloat32

// @f4 0x14174d260  Havok/common/base/system/io/ostream/hkOstream.cpp:174
namespace ns_hkOstream_operator_shl_hkVector4f {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern char str_g_g_g_g[];


struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

hkOstream& hkOstream_operator_shl_hkVector4f(hkOstream* object, const hkVector4f& v)
{
    object->printf(str_g_g_g_g, (double)v.x, (double)v.y, (double)v.z, (double)v.w);
    return *object;
}
}   // namespace ns_hkOstream_operator_shl_hkVector4f

// @f4 0x14174d2c0  Havok/common/base/system/io/ostream/hkOstream.cpp:188
namespace ns_hkOstream_operator_shl_hkQuaternionf {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern char str_f_f_f_f[];


struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

hkOstream& hkOstream_operator_shl_hkQuaternionf(hkOstream* object, const hkVector4f& q)
{
    object->printf(str_f_f_f_f, (double)q.x, (double)q.y, (double)q.z, (double)q.w);
    return *object;
}
}   // namespace ns_hkOstream_operator_shl_hkQuaternionf

// @f4 0x14174d320  Havok/common/base/system/io/ostream/hkOstream.cpp:200
namespace ns_hkOstream_operator_shl_hkMatrix3f {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern char str_f_f_f[];

class hkMatrix3f
{
public:
    float m[3][3];
};


hkOstream& hkOstream_operator_shl_hkMatrix3f(hkOstream* object, const hkMatrix3f& matrix)
{
    const float* element = &matrix.m[0][0] + 4;
    for (uint32_t row = 0; row < 3; ++row)
    {
        double a = element[0];
        double b = element[-4];
        double c = element[4];
        object->printf(str_f_f_f, b, a, c);
        element = &element[1];
    }
    return *object;
}
}   // namespace ns_hkOstream_operator_shl_hkMatrix3f

// @f4 0x14174d3a0  Havok/common/base/system/io/ostream/hkOstream.cpp:218
namespace ns_hkOstream_operator_shl_hkTransformf {
// src: PC_PDB_2019 0x14174d3a0
// hkOstream::operator<<(hkTransformf const&)
// Writes the rotation and then the translation of the transform.



struct hkTransformf
{
	hkMatrix3f m_rotation;     // 0x0
	hkVector4f m_translation;  // 0x30
};

class hkOstream
{
public:
	hkOstream& operator<<(hkTransformf const& t);
	hkOstream& operator<<(hkMatrix3f const& m);
	hkOstream& operator<<(hkVector4f const& v);
};

hkOstream& hkOstream::operator<<(hkTransformf const& t)
{
	return *this << t.m_rotation << t.m_translation;
}
}   // namespace ns_hkOstream_operator_shl_hkTransformf

// @f4 0x14174d3d0  Havok/common/base/system/io/ostream/hkOstream.cpp:142
namespace ns_hkOstream_operator_shl_hkSimdDouble64 {
struct hkSimdDouble64
{
    __m128d value;
};

struct hkRefPtr_hkStreamWriter
{
    uint64_t pad00[2];
};

class hkOstream
{
public:
    uint64_t pad00[2];
    hkRefPtr_hkStreamWriter m_writer;

    hkOstream& operator<<(hkSimdDouble64 const& f);
};

extern char str_f[];

extern "C" int __cdecl hkString_snprintf(char* buffer, int size, const char* format, ...);
extern void writeString_hkOStream(void* writer, const char* text);

// src: PC_PDB_2019 0x14174d3d0
hkOstream& hkOstream::operator<<(hkSimdDouble64 const& f)
{
    char buf[0x2728];
    __m128d v = f.value;
    hkString_snprintf(buf, 0x2728, str_f, _mm_cvtsd_f64(v));
    writeString_hkOStream(reinterpret_cast<void*>(m_writer.pad00[0]), buf);
    return *this;
}
}   // namespace ns_hkOstream_operator_shl_hkSimdDouble64

// @f4 0x14174d420  Havok/common/base/system/io/ostream/hkOstream.cpp:180
namespace ns_hkOstream_operator_shl_hkVector4d {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4d
{
public:
    double x;
    double y;
    double z;
    double w;
};


hkOstream& hkOstream_operator_shl_hkVector4d(hkOstream* object, hkVector4d const& v)
{
    object->printf("[%g,%g,%g,%g]", v.x, v.y, v.z, v.w);
    return *object;
}
}   // namespace ns_hkOstream_operator_shl_hkVector4d

// @f4 0x14174d470  Havok/common/base/system/io/ostream/hkOstream.cpp:194
namespace ns_hkOstream_operator_shl_hkQuaterniond {
class hkQuaterniond {
public:
    double m_x, m_y, m_z, m_w;
};

class hkStreamWriter;
class hkOstream {
public:
    hkOstream& operator<<(const hkQuaterniond& q);
    void printf(const char* format, ...);

    void* m_pad[2];
    hkStreamWriter* m_writer;
};

// src: PC_PDB_2019 0x14174d470
hkOstream& hkOstream::operator<<(const hkQuaterniond& q)
{
    printf("[%f,%f,%f,(%f)]", q.m_x, q.m_y, q.m_z, q.m_w);
    return *this;
}
}   // namespace ns_hkOstream_operator_shl_hkQuaterniond

// @f4 0x14174d550  Havok/common/base/system/io/ostream/hkOstream.cpp:223
namespace ns_hkOstream_operator_shl_hkTransformd {
// src: PC_PDB_2019 0x14174d550
// hkOstream::operator<<(hkTransformd const&)
// Writes the rotation and then the translation of the transform.



struct hkTransformd
{
	hkMatrix3d m_rotation;     // 0x0
	hkVector4d m_translation;  // 0x30
};

class hkOstream
{
public:
	hkOstream& operator<<(hkTransformd const& t);
	hkOstream& operator<<(hkMatrix3d const& m);
	hkOstream& operator<<(hkVector4d const& v);
};

hkOstream& hkOstream::operator<<(hkTransformd const& t)
{
	return *this << t.m_rotation << t.m_translation;
}
}   // namespace ns_hkOstream_operator_shl_hkTransformd

// @f4 0x14174d580  Havok/common/base/system/io/ostream/hkOstream.cpp:159
namespace ns_hkOstream_operator_shl_int64 {
extern const char str_I64i[];

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void hkString_snprintf(void* buffer, unsigned int size, const char* format, void* arg);
void writeString_hkOStream(void* owner, void* buffer);

Context* hkOstream_operator_shl_int64(Context* context, void* i)
{
    char buf[0x2750 - 0x28];

    hkString_snprintf(buf, sizeof(buf), str_I64i, i);
    writeString_hkOStream(context->unk10, buf);

    return context;
}
}   // namespace ns_hkOstream_operator_shl_int64

// @f4 0x14174d5d0  Havok/common/base/system/io/ostream/hkOstream.cpp:166
namespace ns_hkOstream_operator_shl_uint64 {
extern const char str_I64u[];

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void hkString_snprintf(void* buffer, unsigned int size, const char* format, void* arg);
void writeString_hkOStream(void* owner, void* buffer);

Context* hkOstream_operator_shl_uint64(Context* context, void* i)
{
    char buf[0x2750 - 0x28];

    hkString_snprintf(buf, sizeof(buf), str_I64u, i);
    writeString_hkOStream(context->unk10, buf);

    return context;
}
}   // namespace ns_hkOstream_operator_shl_uint64

// @f4 0x14174d6a0  Havok/common/base/system/io/ostream/hkOstream.cpp:253
struct PrintTarget
{
    uint64_t unk00;
    uint64_t unk08;
    void* printer;
};

struct Printer
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(const char* text, uint32_t length);
};

struct PrintArgs
{
    const char* text;
    uint32_t length;
};

struct Wrapper
{
    uint64_t unk00;
    uint64_t unk08;
    PrintTarget* target;
};

static inline void printNull(Printer* printer)
{
    printer->unk28("(null)", 6);
}

Wrapper* hkOstream_operator_shl_hkStringBuf(Wrapper* wrapper, PrintArgs* args)
{
    Printer* printer = (Printer*)*(void* *)&((fields::hkOstream *)wrapper)->m_writer_m_pntr;
    const char* text = args->text;

    if (text != 0)
    {
        printer->unk28(text, args->length - 1);
    }
    else
    {
        printNull(printer);
    }

    return wrapper;
}

// @f4 0x14174d6f0  Havok/common/base/system/io/ostream/hkOstream.cpp:272
namespace ns_hkOstream_write {
struct hkOstream;
struct hkStreamWriter;

struct hkOstream
{
    uint8_t pad0[0x10];
    hkStreamWriter* m_writer; // +0x10
    void write();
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


void hkOstream::write()
{
    m_writer->write();
}
}   // namespace ns_hkOstream_write

// @f4 0x14174d710  Havok/common/base/system/io/ostream/hkOstream.cpp:230
namespace ns_hkOstream_printf {
namespace hkString
{
    int vsnprintf(char* buf, int len, const char* fmt, void* args);
}

void writeString_hkOStream(hkStreamWriter* writer, const char* str);


class hkOstream : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x14174d710
    void printf(const char* fmt, ...);

    hkStreamWriter* m_writer;           // 0x10
};

void hkOstream::printf(const char* fmt, ...)
{
    char buf[10024];
    va_list args;
    va_start(args, fmt);
    hkString::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    writeString_hkOStream(m_writer, buf);
}
}   // namespace ns_hkOstream_printf

// @f4 0x14174d790  Havok/common/base/system/io/ostream/hkOstream.cpp:277
namespace ns_hkOstream_setStreamWriter {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkOstream : public hkReferencedObject
{
public:
    void setStreamWriter(hkStreamWriter* newWriter);


    hkRefPtr<hkStreamWriter> m_writer;
};

// src: PC_PDB_2019 0x14174d790
void hkOstream::setStreamWriter(hkStreamWriter* newWriter)
{
    m_writer = newWriter;
}
}   // namespace ns_hkOstream_setStreamWriter

// @f4 0x14174d820  Havok/common/base/system/io/ostream/hkOstream.cpp:283
extern unsigned char hkOstreamClass[];

void* hkOstream_getClassType()
{
    return hkOstreamClass;
}

// @f4 0x14174d830  Havok/common/base/system/io/ostream/hkOstream.cpp:28
namespace ns_writeString {
int hkString_strLen(const char* text);

struct hkOStream
{
    uint8_t pad00[0x28];
    void (*write)(void* stream, const char* text, int length);
};

struct hkStreamWriter
{
    hkOStream* vtable;
};

// src: PC_PDB_2019 0x14174d830
void writeString(hkStreamWriter* sb, const char* s)
{
    if (s != 0)
    {
        hkOStream* stream = sb->vtable;
        int length = hkString_strLen(s);
        stream->write(sb, s, length);
    }
    else
    {
        sb->vtable->write(sb, "(null)", 6);
    }
}
}   // namespace ns_writeString

// @f4 0x14174d900  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:206
namespace ns_hkArrayStreamWriter_ctor_hkArray {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};


struct hkArrayBaseChar
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
};


template <class T, class A>
class hkArray : public hkArrayBaseChar
{
};

class hkStreamWriter
{
public:
    void** m_vtable;
    int m_flags;
    int m_pad0c;
};

class hkArrayStreamWriter : public hkStreamWriter
{
public:
    enum ArrayOwnership
    {
        ARRAY_OWNERSHIP_NONE,
        ARRAY_OWNERSHIP_OWNS
    };

    hkArrayStreamWriter(hkArray<char, hkContainerHeapAllocator>* arr, ArrayOwnership o);

    hkArrayBaseChar* m_arr;
    hkMemoryAllocator* m_allocator;
    int m_offset;
    ArrayOwnership m_ownerShip;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern void* hkArrayStreamWriter_vftable[];
extern "C" void hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// src: PC_PDB_2019 0x14174d900
hkArrayStreamWriter::hkArrayStreamWriter(hkArray<char, hkContainerHeapAllocator>* arr, ArrayOwnership o)
{
    m_flags = 0xffff0001;
    m_arr = arr;
    m_vtable = hkArrayStreamWriter_vftable;
    m_allocator = &hkContainerHeapAllocator_s_alloc;
    int size = arr->m_size;
    m_ownerShip = o;
    m_offset = size;
    int wanted = arr->m_size;
    int capacity = arr->m_capacityAndFlags;
    wanted++;
    capacity &= 0x3fffffff;
    if (capacity < wanted) {
        int doubled = capacity + capacity;
        if (wanted < doubled)
            wanted = doubled;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, arr, wanted, 1);
    }
    hkArrayBaseChar* array = m_arr;
    array->m_data[array->m_size] = 0;
}
}   // namespace ns_hkArrayStreamWriter_ctor_hkArray

// @f4 0x14174d9a0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkStreamWriter_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkStreamWriter_dtor

// @f4 0x14174da00  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:218
namespace ns_hkArrayStreamWriter_dtor {
struct hkArrayStreamWriter;
struct Object2;
struct hkMemoryAllocator;

struct hkArrayStreamWriter
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m_arr; // +0x10
    uint8_t pad18[0xc];
    int m_ownerShip; // +0x24
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkArrayStreamWriter_vftable[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkArrayStreamWriter_dtor(hkArrayStreamWriter* apArg1)
{
    apArg1->m0 = hkArrayStreamWriter_vftable;
    if (apArg1->m_ownerShip == 0)
    {
        if (apArg1->m_arr != 0)
        {
            void* value = apArg1->m_arr;
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(value, 0x10);
            apArg1->m0 = hkBaseObject_vftable;
            return hkBaseObject_vftable;
        }
        apArg1->m0 = hkBaseObject_vftable;
        return hkBaseObject_vftable;
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkArrayStreamWriter_dtor

// @f4 0x14174da80  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:107
namespace ns_hkMemoryTrackStreamWriter_dtor {
struct hkMemoryTrackStreamWriter;
struct Object2;
struct hkMemoryAllocator;

struct hkMemoryTrackStreamWriter
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkMemoryTrackStreamWriter_vftable[];
void hkMemoryTrack_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkMemoryTrackStreamWriter_dtor(hkMemoryTrackStreamWriter* apArg1)
{
    apArg1->m0 = hkMemoryTrackStreamWriter_vftable;
    if (apArg1->m18 == 0)
    {
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m10;
            hkMemoryTrack_dtor(apArg1->m10);
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(value, 0x20);
            apArg1->m0 = hkBaseObject_vftable;
            return hkBaseObject_vftable;
        }
        apArg1->m0 = hkBaseObject_vftable;
        return hkBaseObject_vftable;
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkMemoryTrackStreamWriter_dtor

// @f4 0x14174db10  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:183
namespace ns_hkArrayStreamWriter_operator_new {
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

void hkArrayStreamWriter_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkArrayStreamWriter_operator_new

// @f4 0x14174db40  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:88
namespace ns_hkMemoryTrackStreamWriter_operator_new {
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

void hkMemoryTrackStreamWriter_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkMemoryTrackStreamWriter_operator_new

// @f4 0x14174db70  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_char_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_char_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_char_operator_delete

// @f4 0x14174dbb0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:183
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkArrayStreamWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14174dc00  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:24
namespace ns_hkMemoryTrack_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMemoryTrack_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkMemoryTrack_operator_delete

// @f4 0x14174dc40  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:88
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMemoryTrackStreamWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14174dc90  Havok/common/base/system/io/ostream/hkOstream.h:41
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkOstream_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14174dce0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkStreamWriter_operator_assign_hkOStream {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14174dce0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkStreamWriter_operator_assign_hkOStream

// @f4 0x14174dd70  Havok/common/base/types/hkrefptr.inl:97
struct hkRefNew_x { hkRefObj* m_pntr; };
struct hkRefPtr_x { hkRefObj* m_pntr; };
void hkRefPtr_hkStreamWriter_operator_assign(hkRefPtr_x* self, hkRefNew_x e)
{
    hkRefObj* old = self->m_pntr;
    if (old) {
        old->removeReference();
    }
    self->m_pntr = e.m_pntr;
}

// @f4 0x14174de40
namespace ns_hkArrayBase_char_scalar_deleting_dtor {
struct ThreadData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* allocator;
};

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* ptr, uint32_t flags);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkArrayBase_char_scalar_deleting_dtor(void* ptr, uint8_t flags)
{
    if ((flags & 1) != 0 && ptr != 0) {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)threadData->allocator;
        allocator->blockFree(ptr, 0x10);
    }
    return ptr;
}
}   // namespace ns_hkArrayBase_char_scalar_deleting_dtor

// @f4 0x14174de80
namespace ns_hkArrayStreamWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkArrayStreamWriter_dtor(void* self);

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
    hkArrayStreamWriter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkArrayStreamWriter_scalar_deleting_dtor

// @f4 0x14174dee0
namespace ns_hkMemoryTrack_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkMemoryTrack_dtor(void* object);

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct TlsBlock
{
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
    hkMemoryAllocator* context;
};

void* hkMemoryTrack_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkMemoryTrack_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->context->blockFree(object, 0x20);
    }

    return object;
}
}   // namespace ns_hkMemoryTrack_scalar_deleting_dtor

// @f4 0x14174df30
namespace ns_hkMemoryTrackStreamWriter_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkMemoryTrackStreamWriter_dtor(hkReferencedObject* self);

void* hkMemoryTrackStreamWriter_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkMemoryTrackStreamWriter_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkMemoryTrackStreamWriter_scalar_deleting_dtor

// @f4 0x14174df90
namespace ns_hkOstream_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkOstream_dtor(void* self);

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
    hkOstream_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkOstream_scalar_deleting_dtor

// @f4 0x14174dff0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:247
extern unsigned char hkArrayStreamWriterClass[];

void* hkArrayStreamWriter_getClassType()
{
    return hkArrayStreamWriterClass;
}

// @f4 0x14174e000  Havok/common/base/math/matrix/hkMatrix3d.inl:16
uint8_t* hkMatrix3d_getColumn(uint8_t* base, int32_t index)
{
    return base + (int64_t)index * 32;
}

// @f4 0x14174e010  Havok/common/base/object/hkSingleton.h:28
extern void* hkSingleton_hkFileSystem_s_instance;

void* hkSingleton_hkFileSystem_getInstance()
{
    return hkSingleton_hkFileSystem_s_instance;
}

// @f4 0x14174e020  Havok/common/base/math/vector/sse/hkssesimdreal_d.inl:66
namespace ns_hkSimdDouble64_getReal {
struct hkSimdDouble64
{
    double f;
    double getReal();
};

double hkSimdDouble64::getReal()
{
    return f;
}
}   // namespace ns_hkSimdDouble64_getReal

// @f4 0x14174e030  Havok/common/base/math/matrix/hkTransformd.inl:42
// src: PC_PDB_2019 0x14174e030  hkRotationd const& hkTransformd::getRotation() const
struct hkTransformd_getRotation
{
    hkTransformd_getRotation();
};

hkTransformd_getRotation::hkTransformd_getRotation()
{
}

// @f4 0x14174e040  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_unsigned_char_getSize {
// src: PC_PDB_2019 0x14174e040  int hkArrayBase<unsigned char*>::getSize() const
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
}   // namespace ns_hkArrayBase_unsigned_char_getSize

// @f4 0x14174e050  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:45
namespace ns_hkMemoryTrack_getSize {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkArray
{
    uint8_t unknown000[8];
    int unknown008;
    int unknown00c;
};

struct hkMemoryTrack
{
    int m_numBytesPerSector;
    int m_numBytesLastSector;
    int m_numBytesRead;
    int m_numSectorsUnloaded;
    hkArray m_sectors;
    int getSize() const;
};

int hkMemoryTrack::getSize() const
{
    return (m_numSectorsUnloaded - 1 + m_sectors.unknown008) * m_numBytesPerSector + m_numBytesLastSector;
}
}   // namespace ns_hkMemoryTrack_getSize

// @f4 0x14174e060  Havok/common/base/math/matrix/hkTransformd.inl:136
namespace ns_hkTransformd_getTranslation {
// src: PC_PDB_2019 0x14174e060
class hkTransformd {
public:
    class hkVector4d const & getTranslation() const;
};

class hkVector4d const & hkTransformd::getTranslation() const
{
    return *reinterpret_cast<class hkVector4d const*>(reinterpret_cast<const char*>(this) + 0x60);
}
}   // namespace ns_hkTransformd_getTranslation

// @f4 0x14174e070  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:230
unsigned char* hkArrayStreamWriter_isOk(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x14174e080  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:119
unsigned char* hkMemoryTrackStreamWriter_isOk(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x14174e090  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:191
namespace ns_hkArrayStreamWriter_nullTerminate {

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    uint8_t* data;
    int32_t size;
    uint32_t capacity;
};

struct hkArrayStreamWriter
{
    uint64_t unk00;
    uint64_t unk08;
    LocalHashTable* m_arr;
    void* m_allocator;
    void nullTerminate();
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

void hkArrayStreamWriter::nullTerminate()
{
    LocalHashTable* table = m_arr;
    int needed = table->size + 1;
    const int capacity = table->capacity & 0x3FFFFFFF;

    if (capacity < needed)
    {
        LocalHashSlot slot;
        const int doubled = capacity + capacity;
        if (needed < doubled)
            needed = doubled;
        hkArrayUtil_reserve((HashSlot*)&slot, m_allocator, (HashTable*)table, needed, 1);
    }

    m_arr->data[m_arr->size] = 0;
}
}   // namespace ns_hkArrayStreamWriter_nullTerminate

// @f4 0x14174e0f0  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:124
namespace ns_hkMemoryTrackStreamWriter_seek {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemoryTrackStreamWriter_seek(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkMemoryTrackStreamWriter_seek

// @f4 0x14174e100  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:235
unsigned char* hkArrayStreamWriter_seekTellSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x14174e110  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:123
unsigned char* hkMemoryTrackStreamWriter_seekTellSupported(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}

// @f4 0x14174e120  Havok/common/base/types/hkrefptr.h:26
namespace ns_hkRefNew_hkStreamWriter_stealOwnership {
struct Object;

struct Object
{
    void* m0; // +0x0
};


void* hkRefNew_hkStreamWriter_stealOwnership(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m0 = 0;
    return value;
}
}   // namespace ns_hkRefNew_hkStreamWriter_stealOwnership

// @f4 0x14174e130  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:242
// src: PC_PDB_2019 0x14174e130
struct hkArrayStreamWriter_tell
{
    uint8_t pad0[0x20];   // 0x00
    int value;                // 0x20
    int get() const;
};

int hkArrayStreamWriter_tell::get() const
{
    return value;
}

// @f4 0x14174e140  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:125
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TrackData
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x8];
    uint32_t unknown018;
};

struct hkMemoryTrackStreamWriter
{
    uint8_t unknown000[0x10];
    TrackData* data;
};

int hkMemoryTrackStreamWriter_tell(const hkMemoryTrackStreamWriter* object)
{
    TrackData* data = object->data;
    uint32_t value = data->unknown00c - 1;
    value += data->unknown018;
    value *= data->unknown000;
    value += data->unknown004;
    return value;
}

// @f4 0x14174e160  Havok/common/base/types/hkrefptr.inl:127
namespace ns_hkRefPtr_hkStreamWriter_val {
// src: PC_PDB_2019 0x14174e160  hkRefPtr<hkStreamWriter>::val
struct hkRefPtr
{
    void* ptr;                // 0x00
    void* val() const;
};

void* hkRefPtr::val() const
{
    return ptr;
}
}   // namespace ns_hkRefPtr_hkStreamWriter_val

// @f4 0x142ae19c0  Havok/common/base/system/io/ostream/hkOstream.cpp:24
extern unsigned char hkOstreamClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkOstreamClass()
{
    hkClass_ctor(hkOstreamClass, "hkOstream", 0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
