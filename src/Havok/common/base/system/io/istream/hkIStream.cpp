// Functions of Havok/common/base/system/io/istream/hkIStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "types/hkStreamReader.h"
#include "types/hkMemoryTrackStreamReader.h"

// @f4 0x1417c9410  Havok/common/base/system/io/istream/hkIstream.cpp:28
namespace ns_hkIstream_ctor_hkStreamReader {
struct hkIstream;

class hkStreamReader;
struct hkIstream
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_streamReader; // +0x10
};

extern unsigned char hkIstream_vftable[];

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

void* hkIstream_ctor_hkStreamReader(hkIstream* apArg1, hkStreamReader* sb)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkIstream_vftable;
    if (sb != 0)
    {
        HkAddReference(sb);
    }
    apArg1->m_streamReader = sb;
    return apArg1;
}
}   // namespace ns_hkIstream_ctor_hkStreamReader

// @f4 0x1417c9510  Havok/common/base/system/io/istream/hkIstream.cpp:38
namespace ns_hkIstream_ctor_int {
struct hkIstream;
struct Object2;
struct hkMemoryAllocator;

class hkStreamReader;
struct hkIstream
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_streamReader; // +0x10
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
extern unsigned char hkIstream_vftable[];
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

hkIstream* hkIstream_ctor_int(hkIstream* apArg1, void* mem, int memSize)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    (&apArg1->m0)[0] = hkIstream_vftable;
    apArg1->m_streamReader = 0;
    Object2* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->blockAlloc(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = hkMemoryStreamReader_ctor(result2, mem, memSize, 0 + 2);
        value4 = result3;
    }
    if (apArg1->m_streamReader != 0 && apArg1->m_streamReader != value4)
    {
        HkRemoveReference(apArg1->m_streamReader);
    }
    apArg1->m_streamReader = value4;
    return apArg1;
}
}   // namespace ns_hkIstream_ctor_int

// @f4 0x1417c95e0  Havok/common/base/system/io/istream/hkIstream.cpp:43
namespace ns_hkIstream_ctor_hkMemoryTrack {
class hkMemoryTrack;
struct hkIstream;
struct Object2;
struct hkMemoryAllocator;

struct hkIstream
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m_streamReader;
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
extern unsigned char hkIstream_vftable[];
void* hkMemoryTrackStreamReader_ctor(void*, void*, int, int);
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

hkIstream* hkIstream_ctor_hkMemoryTrack(hkIstream* apArg1, void* track)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = hkIstream_vftable;
    apArg1->m_streamReader = 0;
    Object2* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->blockAlloc(0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = hkMemoryTrackStreamReader_ctor(result2, track, hkMemoryTrackStreamReader::MEMORY_INPLACE, 0);
        value4 = result3;
    }
    if (apArg1->m_streamReader != 0 && apArg1->m_streamReader != value4)
    {
        HkRemoveReference(apArg1->m_streamReader);
    }
    apArg1->m_streamReader = value4;
    return apArg1;
}
}   // namespace ns_hkIstream_ctor_hkMemoryTrack

// @f4 0x1417c96a0  Havok/common/base/system/io/istream/hkIstream.cpp:48
namespace ns_hkIstream_dtor {
struct hkIstream;

struct hkIstream
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkIstream_vftable[];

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

void* hkIstream_dtor(hkIstream* apArg1)
{
    apArg1->m0 = hkIstream_vftable;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkIstream_dtor

// @f4 0x1417c9720  Havok/common/base/system/io/istream/hkIstream.cpp:52
namespace ns_hkIstream_isOk {
struct Result {
    uint8_t value;
};

struct hkStreamReader {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual Result* isOk(Result* out);
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    hkStreamReader* provider;
};

Result* hkIstream_isOk(Holder* holder, Result* out) {
    hkStreamReader* provider = holder->provider;
    if (provider != 0) {
        provider->isOk(out);
    } else {
        out->value = 0;
    }
    return out;
}
}   // namespace ns_hkIstream_isOk

// @f4 0x1417c9760  Havok/common/base/system/io/istream/hkIstream.cpp:225
namespace ns_hkIstream_operator_shr_hkBool {
class hkBool {
public:
    unsigned char m_value;
};

class hkStreamReader {
public:
    virtual ~hkStreamReader() {}
    virtual void reservedFirst() {}
    virtual void reservedSecond() {}
    virtual void reservedThird() {}
    virtual void reservedFourth() {}
    virtual void reservedFifth() {}
    virtual int skip(int n) { return n; }
    virtual int peek(void* buf, int n) { return n; }
};

namespace hkString {
int strNcmp(const char* a, const char* b, int n);
}

void eatWhiteSpace(hkStreamReader& reader);

class hkIstream {
    char m_base[16];

public:
    hkStreamReader* m_streamReader;
    hkIstream& operator>>(hkBool& b);
};

hkIstream& hkIstream::operator>>(hkBool& b)  // src: PC_PDB_2019 0x1417c9760
{
    eatWhiteSpace(*m_streamReader);
    char buf[6];
    int len = m_streamReader->peek(buf, 6);

    if (len >= 4 && hkString::strNcmp(buf, "true", 4) == 0) {
        char c = buf[4];
        if (len == 4 || c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            b.m_value = 1;
            m_streamReader->skip(4);
            return *this;
        }
    }

    if (len >= 5 && hkString::strNcmp(buf, "false", 4) == 0) {
        char c = buf[5];
        if (len == 5 || c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            b.m_value = 0;
            m_streamReader->skip(5);
            return *this;
        }
    }

    if (len == 0) m_streamReader->skip(len + 1);
    b.m_value = 0;
    return *this;
}
}   // namespace ns_hkIstream_operator_shr_hkBool

// @f4 0x1417c9870  Havok/common/base/system/io/istream/hkIstream.cpp:259
namespace ns_hkIstream_operator_shr_char {
struct Object;
struct hkStreamReader;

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
    virtual void isOk();
    virtual void read(void*, int);
};


void* hkIstream_operator_shr_char(Object* apArg1, void* c)
{
    apArg1->m10->read(c, 1);
    return apArg1;
}
}   // namespace ns_hkIstream_operator_shr_char

// @f4 0x1417c98a0  Havok/common/base/system/io/istream/hkIstream.cpp:281
extern uint64_t readInteger64_hkIStream(uint64_t, uint64_t);

int64_t hkIstream_operator_shr_short(int64_t argument1,short *argument2)
{
  short value1;
  char buffer8 [8];

  value1 = (short)readInteger64_hkIStream((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(buffer8));
  if (buffer8[0] != '\0') {
    value1 = -value1;
  }
  *argument2 = value1;
  return argument1;
}

// @f4 0x1417c98e0  Havok/common/base/system/io/istream/hkIstream.cpp:287
extern uint64_t readInteger64_hkIStream(uint64_t, uint64_t);

int64_t hkIstream_operator_shr_ushort(int64_t argument1,short *argument2)
{
  short value1;
  char buffer8 [8];

  value1 = (short)readInteger64_hkIStream((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(buffer8));
  if (buffer8[0] != '\0') {
    value1 = -value1;
  }
  *argument2 = value1;
  return argument1;
}

// @f4 0x1417c9920  Havok/common/base/system/io/istream/hkIstream.cpp:294
namespace ns_hkIstream_operator_shr_int {
struct Context {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

struct ResultSlot {
    uint8_t flag;
};

int readInteger64_hkIStream(void* inner, ResultSlot* out);

Context* hkIstream_operator_shr_int(Context* context, int* i)
{
    ResultSlot slot;
    int value = readInteger64_hkIStream(context->inner, &slot);
    if (slot.flag != 0)
        value = -value;
    *i = value;
    return context;
}
}   // namespace ns_hkIstream_operator_shr_int

// @f4 0x1417c9960  Havok/common/base/system/io/istream/hkIstream.cpp:300
namespace ns_hkIstream_operator_shr_uint {
struct ResultSlot;

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

struct LocalResultSlot {
    uint8_t flag;
};
int readInteger64_hkIStream(void*,ResultSlot*);

Context* hkIstream_operator_shr_uint(Context* context, int* i)
{
    LocalResultSlot slot;
    int value = readInteger64_hkIStream(context->inner, (ResultSlot*)&slot);
    if (slot.flag != 0)
        value = -value;
    *i = value;
    return context;
}
}   // namespace ns_hkIstream_operator_shr_uint

// @f4 0x1417c99a0  Havok/common/base/system/io/istream/hkIstream.cpp:306
namespace ns_hkIstream_operator_shr_float {
struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

float readFloat(void* inner);

Holder* hkIstream_operator_shr_float(Holder* self, float* f)
{
    *f = readFloat(self->inner);
    return self;
}
}   // namespace ns_hkIstream_operator_shr_float

// @f4 0x1417c99e0  Havok/common/base/system/io/istream/hkIstream.cpp:312
namespace ns_hkIstream_operator_shr_double {
struct DataHolder {
    void* unk00;
    void* unk08;
    void* source;
};

float readFloat(void* source);

DataHolder* hkIstream_operator_shr_double(DataHolder* holder, double* d)
{
    float value = readFloat(holder->source);
    *d = (double)value;
    return holder;
}
}   // namespace ns_hkIstream_operator_shr_double

// @f4 0x1417c9a20  Havok/common/base/system/io/istream/hkIstream.cpp:320
namespace ns_hkIstream_operator_shr_int64 {
struct ResultHolder
{
    uint8_t flag;
};

struct SourceObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* provider;
};

int64_t readInteger64_hkIStream(void* provider, ResultHolder* result);

SourceObject* hkIstream_operator_shr_int64(SourceObject* source, int64_t* i)
{
    ResultHolder result;
    int64_t value = readInteger64_hkIStream(source->provider, &result);
    if (result.flag != 0)
        value = -value;
    *i = value;
    return source;
}
}   // namespace ns_hkIstream_operator_shr_int64

// @f4 0x1417c9a60  Havok/common/base/system/io/istream/hkIstream.cpp:326
extern uint64_t readInteger64_hkIStream(uint64_t, uint64_t);

int64_t hkIstream_operator_shr_uint64(int64_t argument1,int64_t *argument2)
{
  int64_t value1;
  char buffer8 [8];

  value1 = readInteger64_hkIStream((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(buffer8));
  if (buffer8[0] != '\0') {
    value1 = -value1;
  }
  *argument2 = value1;
  return argument1;
}

// @f4 0x1417c9ca0  Havok/common/base/system/io/istream/hkIstream.cpp:378

void eatWhiteSpace(hkStreamReader& reader);

class hkIstream : public hkReferencedObject
{
public:
    int getline(char* str, int maxsize, char delim = '\n');

protected:
    hkRefPtr<hkStreamReader> m_streamReader;
};

// Reads up to the delimiter; returns chars read, or -1 if maxsize was reached first.
// src: PC_PDB_2019 0x1417c9ca0
int hkIstream::getline(char* str, int maxsize, char delim)
{
    eatWhiteSpace(*m_streamReader);
    int nbytes = m_streamReader->peek(str, maxsize);
    for (int i = 0; i < nbytes; ++i)
    {
        if (str[i] == delim)
        {
            str[i] = 0;
            m_streamReader->skip(i + 1);
            return i;
        }
    }
    if (nbytes > 0 && nbytes < maxsize)
    {
        // end of file before the delimiter
        m_streamReader->skip(nbytes);
        str[nbytes] = 0;
        return nbytes;
    }
    if (nbytes == 0 && maxsize > 0)
    {
        m_streamReader->skip(1);
    }
    m_streamReader->skip(nbytes);
    if (maxsize)
    {
        str[0] = 0;
    }
    return -1;
}

// @f4 0x1417c9d90  Havok/common/base/system/io/istream/hkIstream.cpp:413
namespace ns_hkIstream_read {
struct hkIstream;
struct hkStreamReader;

struct hkIstream
{
    uint8_t pad0[0x10];
    hkStreamReader* m_streamReader; // +0x10
    void read();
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


void hkIstream::read()
{
    m_streamReader->read();
}
}   // namespace ns_hkIstream_read

// @f4 0x1417c9db0  Havok/common/base/system/io/istream/hkIstream.cpp:418
namespace ns_hkIstream_setStreamReader {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkIstream : public hkReferencedObject
{
public:
    void setStreamReader(hkStreamReader* newReader);


    hkRefPtr<hkStreamReader> m_streamReader;
};

// src: PC_PDB_2019 0x1417c9db0
void hkIstream::setStreamReader(hkStreamReader* newReader)
{
    m_streamReader = newReader;
}
}   // namespace ns_hkIstream_setStreamReader

// @f4 0x1417c9e40  Havok/common/base/system/io/istream/hkIstream.cpp:71
namespace ns_eatWhiteSpace {
// src: PC_PDB_2019 0x1417c9e40


inline bool isWhiteSpace(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

void eatWhiteSpace(hkStreamReader& reader)
{
    char buf[0x40];
    int n;
    while ((n = reader.peek(buf, 0x40)) != 0)
    {
        int numSkipped = 0;
        int i = 0;
        while (i < n)
        {
            if (!isWhiteSpace(buf[i]))
            {
                reader.skip(numSkipped);
                return;
            }
            ++i;
            ++numSkipped;
        }
        reader.skip(n);
    }
}
}   // namespace ns_eatWhiteSpace

// @f4 0x1417c9ef0  Havok/common/base/system/io/istream/hkIstream.cpp:93
namespace ns_readInteger64 {
class hkBool;
class hkStreamReader : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buffer, int size) = 0;
    virtual int skip(int size);
    virtual int peek(void* buffer, int size);
};

void eatWhiteSpace(hkStreamReader& reader);

// src: PC_PDB_2019 0x1417c9ef0
uint64_t readInteger64(hkStreamReader& reader, bool& negOut)
{
    eatWhiteSpace(reader);
    negOut = false;

    char storage[256]; // Lookahead buffer for the numeric token.
    uint64_t result = 0;
    int index = 0;
    int length = reader.peek(storage, sizeof(storage) - 1);
    if (length != 0) {
        if (storage[0] == '+') {
            index = 1;
        } else if (storage[0] == '-') {
            negOut = true;
            index = 1;
        }

        unsigned base;
        if (index + 3 < length && storage[index] == '0' &&
            (storage[index + 1] == 'X' || storage[index + 1] == 'x') &&
            ((storage[index + 2] >= '0' && storage[index + 2] <= '9') ||
             (storage[index + 2] >= 'A' && storage[index + 2] <= 'F') ||
             (storage[index + 2] >= 'a' && storage[index + 2] <= 'f'))) {
            base = 16;
            index += 2;
        } else if (index + 2 < length && storage[index] == '0' &&
                   storage[index + 1] >= '0' && storage[index + 1] <= '9') {
            base = 8;
            ++index;
        } else {
            base = 10;
        }

        for (; index < length; ++index) {
            char c = storage[index];
            unsigned digit = -1;
            if (c >= '0' && c <= '9')
                digit = c - '0';
            else if (c > 'A' && c <= 'F')
                digit = c - 'A' + 10;
            else if (c > 'a' && c <= 'f')
                digit = c - 'a' + 10;
            if (digit >= base)
                break;
            result = result * base + digit;
        }
        reader.skip(index);
        return result;
    }
    reader.skip(1);
    return 0;
}
}   // namespace ns_readInteger64

// @f4 0x1417ca070  Havok/common/base/system/io/istream/hkIstream.cpp:181
namespace ns_readFloat {
class hkStreamReader {
public:
    virtual ~hkStreamReader();
    virtual void vfunc08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void isOk() = 0;
    virtual void read() = 0;
    virtual int skip(int nbytes) = 0;
    virtual int peek(void* buf, int nbytes) = 0;
};

// Note: vtable offsets:
// +0x00: dtor
// +0x08..+0x28: 5 virtuals
// +0x30: skip(int)
// +0x38: peek(void*, int)

namespace hkString {
    float atof(const char* s);
}

void eatWhiteSpace(hkStreamReader& reader);

extern float real_bf800000;

// src: PC_PDB_2019 0x1417ca070
float readFloat(hkStreamReader& reader)
{
    eatWhiteSpace(reader);

    char storage[256];
    int len = 0;
    int nread = reader.peek(storage, 255);
    if (nread != 0 && ((storage[0] >= '0' && storage[0] <= '9') || storage[0] == '+' || storage[0] == '-' || storage[0] == '.' || storage[0] == ',')) {
        for (len = 1; len < nread; ++len) {
            char ch = storage[len];
            if ((ch >= '0' && ch <= '9') || ch == '+' || ch == '-' || ch == 'e' || ch == 'E' || ch == '.' || ch == ',') {
                if (ch == '.' || ch == ',') {
                    storage[len] = '.';
                }
            } else {
                break;
            }
        }
        reader.skip(len);
    } else {
        reader.skip(1);
    }

    storage[len] = '\0';

    if (len > 0) {
        return hkString::atof(storage);
    }
    return real_bf800000;
}
}   // namespace ns_readFloat

// @f4 0x1417ca160  Havok/common/base/system/io/istream/hkIstream.cpp:270
uint16_t readInteger64_hkIStream(uint64_t address, bool* negative);

void readInteger_short(uint64_t address, uint16_t* out)
{
    bool negative;
    uint16_t value = readInteger64_hkIStream(address, &negative);
    if (negative)
        value = -value;
    *out = value;
}

// @f4 0x1417ca190  Havok/common/base/system/io/istream/hkIstream.cpp:270
uint16_t readInteger64_hkIStream(uint64_t address, bool* negative);

void readInteger_unsigned_short(uint64_t address, uint16_t* out)
{
    bool negative;
    uint16_t value = readInteger64_hkIStream(address, &negative);
    if (negative)
        value = -value;
    *out = value;
}

// @f4 0x1417ca1c0  Havok/common/base/system/io/istream/hkIstream.cpp:270
struct ResultSlot;
int readInteger64_hkIStream(void*,ResultSlot*);

void readInteger_int(void* self, int* result)
{
    uint8_t flag;
    int value = readInteger64_hkIStream(self, (ResultSlot*)&flag);
    if (flag != 0)
        value = -value;
    *result = value;
}

// @f4 0x1417ca1f0  Havok/common/base/system/io/istream/hkIstream.cpp:270
struct ResultSlot;
int readInteger64_hkIStream(void*,ResultSlot*);

void readInteger_unsigned_int(void* self, int* result)
{
    uint8_t flag;
    int value = readInteger64_hkIStream(self, (ResultSlot*)&flag);
    if (flag != 0)
        value = -value;
    *result = value;
}

// @f4 0x1417ca220  Havok/common/base/system/io/istream/hkIstream.cpp:270
struct Object;

int64_t readInteger64_hkIStream(Object* object, bool* flag);

void readInteger_int64(Object* object, int64_t* result)
{
    bool flag;
    int64_t value = readInteger64_hkIStream(object, &flag);
    if (flag)
        value = -value;
    *result = value;
}

// @f4 0x1417ca250  Havok/common/base/system/io/istream/hkIstream.cpp:270
struct Object;

int64_t readInteger64_hkIStream(Object* object, bool* flag);

void readInteger_unsigned_int64(Object* object, int64_t* result)
{
    bool flag;
    int64_t value = readInteger64_hkIStream(object, &flag);
    if (flag)
        value = -value;
    *result = value;
}

// @f4 0x1417ca2e0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkStreamReader_dtor {



template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr() throw();
    T* m_pntr;
};

// src: PC_PDB_2019 0x1417ca2e0
template <class T>
hkRefPtr<T>::~hkRefPtr() throw()
{
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = 0;
}

template class hkRefPtr<hkStreamReader>;
}   // namespace ns_hkRefPtr_hkStreamReader_dtor

// @f4 0x1417ca340  Havok/common/base/system/io/reader/memory/hkMemoryStreamReader.h:17
namespace ns_hkMemoryStreamReader_operator_new {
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

void hkMemoryStreamReader_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkMemoryStreamReader_operator_new

// @f4 0x1417ca370  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:141
namespace ns_hkMemoryTrackStreamReader_operator_new {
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

void hkMemoryTrackStreamReader_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkMemoryTrackStreamReader_operator_new

// @f4 0x1417ca3a0  Havok/common/base/system/io/istream/hkIstream.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkIstream_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1417ca3f0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkStreamReader_operator_assign_hkIStream {


class hkStreamReader : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    void operator=(T* e);
    T* m_pntr;
};

// src: PC_PDB_2019 0x1417ca3f0
template <class T>
void hkRefPtr<T>::operator=(T* e)
{
    if (e)
        e->addReference();
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = e;
}

template void hkRefPtr<hkStreamReader>::operator=(hkStreamReader* e);
}   // namespace ns_hkRefPtr_hkStreamReader_operator_assign_hkIStream

// @f4 0x1417ca480  Havok/common/base/types/hkrefptr.inl:97
namespace ns_hkRefPtr_hkStreamReader_operator_assign_hkRefNew {


template <typename T>
class hkRefNew {
public:
    T* m_pntr;
};

template <typename T>
class hkRefPtr {
public:
    void operator=(hkRefNew<T> e);
    T* m_pntr;
};

// src: PC_PDB_2019 0x1417ca480
template <>
void hkRefPtr<hkStreamReader>::operator=(hkRefNew<hkStreamReader> e) {
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e.m_pntr;
}
}   // namespace ns_hkRefPtr_hkStreamReader_operator_assign_hkRefNew

// @f4 0x1417ca4f0
namespace ns_hkIstream_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417ca4f0
// hkIstream's scalar deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkIstream : public hkReferencedObject
{
public:
    virtual ~hkIstream();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkIstream) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkIstream_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x18 - 0x10];
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkIstream::hkIstream_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkIstream::~hkIstream();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkIstream_scalar_deleting_dtor

// @f4 0x1417ca550  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkStreamReader_setAndDontIncrementRefCount {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

class hkStreamReader : public hkReferencedObject
{
};

template <class T> class hkRefPtr;

template <> class hkRefPtr<hkStreamReader>
{
public:
    void setAndDontIncrementRefCount(hkStreamReader* e);

    hkStreamReader* m_pntr;
};

// src: PC_PDB_2019 0x1417ca550
void hkRefPtr<hkStreamReader>::setAndDontIncrementRefCount(hkStreamReader* e)
{
    hkStreamReader* old = m_pntr;
    if (old && old != e && old->m_memSize != 0)
        old->removeReference();
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkStreamReader_setAndDontIncrementRefCount
