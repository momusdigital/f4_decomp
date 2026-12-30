// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "havok_base.h"
#include "types/hkClass.h"
#include "types/hkImage.h"
#include "types/hkMeshTexture.h"

// @f4 0x141f5d3f0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:114
// Empty stub: returns immediately without touching any state.
void hkMemoryMeshTexture_Sampler_sample() {
}

// @f4 0x141f5d400  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:123
namespace ns_hkMemoryMeshTexture_Sampler_getImage {
// src: PC_PDB_2019 0x141f5d400
// hkMemoryMeshTexture::Sampler::getImage


// A string that keeps static data as a tagged pointer; c_str() clears the tag.
class hkStringPtr
{
public:
    const char* c_str() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_string) & ~static_cast<uintptr_t>(1));
    }

private:
    const char* m_string;
};

class hkImageDecoderUtil
{
public:
    static hkImage* loadFromFile(const char* filename);
};

class hkMeshTexture
{
public:
    class Sampler
    {
    public:
        virtual ~Sampler();

    private:
        void* m_params;         // 0x08
    };
};

class hkMemoryMeshTexture
{
public:
    class Sampler : public hkMeshTexture::Sampler
    {
    public:
        virtual void reservedSlot();
        virtual hkImage* getImage(int mipLevel) const;

    private:
        hkStringPtr m_imgFilename;      // 0x10
    };
};

hkImage* hkMemoryMeshTexture::Sampler::getImage(int mipLevel) const
{
    return hkImageDecoderUtil::loadFromFile(m_imgFilename.c_str());
}
}   // namespace ns_hkMemoryMeshTexture_Sampler_getImage

// @f4 0x141f5d420  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:108
extern uint8_t hkMemoryMeshTexture_Sampler_vftable[];
extern void hkStringPtr_ctor_2(uint64_t, uint64_t);
extern void hkMeshTexture_Sampler_ctor(void);

uint64_t * hkMemoryMeshTexture_Sampler_ctor(uint64_t *self,uint64_t imgFilename)
{
  hkMeshTexture_Sampler_ctor();
  *self = reinterpret_cast<uint64_t>(hkMemoryMeshTexture_Sampler_vftable);
  hkStringPtr_ctor_2((uint64_t)(self + 2), (uint64_t)(imgFilename));
  return self;
}

// @f4 0x141f5d4b0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:25
namespace ns_hkMemoryMeshTexture_getData {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkMeshTexture {
public:
    enum Format {
        INVALID = 0,
        RGBA8 = 1
    };
    uint8_t unknown000[8];
    uint8_t unknown008[8];
};

class hkMemoryMeshTexture : public hkMeshTexture {
public:
    uint8_t unknown010[8];
    unsigned char* data;
    int size;
    uint8_t unknown024[4];
    signed char format;
    uint8_t unknown029[7];
};

void hkMemoryMeshTexture_getData(hkMemoryMeshTexture* object, unsigned char*& data, int& size, hkMeshTexture::Format& format)
{
    data = object->data;
    size = object->size;
    format = (hkMeshTexture::Format)object->format;
}
}   // namespace ns_hkMemoryMeshTexture_getData

// @f4 0x141f5d4d0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:32
namespace ns_hkMemoryMeshTexture_setData {
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int numElem, int sizeElem);
};

template <typename T> struct hkArrayBase {
    void _append(hkMemoryAllocator& alloc, const T* src, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMeshTexture {
public:
    enum Format { F0, F1, F2, F3, F4, F5 };
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void getData();
    virtual void setData(unsigned char* data, int size, Format format) = 0;
    uint64_t pad8;
};

class hkMemoryMeshTexture : public hkMeshTexture {
public:
    virtual void setData(unsigned char* data, int size, Format format);
    void* m_filename;                        // 0x10
    hkArrayBase<unsigned char> m_data;       // 0x18
    signed char m_format;                    // 0x28
};

// src: PC_PDB_2019 0x141f5d4d0
void hkMemoryMeshTexture::setData(unsigned char* data, int size, Format format)
{
    m_format = (signed char)format;
    if (format == ::hkMeshTexture::RAW)
    {
        hkArrayBase<unsigned char>& arr = m_data;
        int capacity = arr.m_capacityAndFlags & 0x3fffffff;
        if (capacity < 0)
        {
            int newCapacity = capacity * 2 > 0 ? capacity * 2 : 0;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &arr, newCapacity, 1);
        }
        arr.m_size = 0;
        arr._append(hkContainerHeapAllocator_s_alloc, data, size);
    }
    else
    {
        m_data.m_data = data;
        m_data.m_size = size;
        m_data.m_capacityAndFlags = size | 0x80000000;
    }
}
}   // namespace ns_hkMemoryMeshTexture_setData

// @f4 0x141f5d570  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:48
namespace ns_hkMemoryMeshTexture_getFormat {
struct hkMemoryMeshTexture { char pad[40]; signed char f; int hkMemoryMeshTexture_getFormat(); };
int hkMemoryMeshTexture::hkMemoryMeshTexture_getFormat() { return f; }
}   // namespace ns_hkMemoryMeshTexture_getFormat

// @f4 0x141f5d580  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:53
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t hkMemoryMeshTexture_getFilename(UnkObject* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}

// @f4 0x141f5d590  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:58
namespace ns_hkMemoryMeshTexture_setFilename {
struct hkMemoryMeshTexture;

struct hkMemoryMeshTexture
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_operator_assign_char(void*);

void hkMemoryMeshTexture_setFilename(hkMemoryMeshTexture* apArg1)
{
    hkStringPtr_operator_assign_char(&apArg1->m10);
}
}   // namespace ns_hkMemoryMeshTexture_setFilename

// @f4 0x141f5d5a0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:63
namespace ns_hkMemoryMeshTexture_getHasMipMaps {
struct hkMemoryMeshTexture;

struct hkMemoryMeshTexture
{
    uint8_t pad0[0x29];
    unsigned char m29; // +0x29
};


bool hkMemoryMeshTexture_getHasMipMaps(const hkMemoryMeshTexture* apArg1)
{
    return (apArg1->m29 != 0);
}
}   // namespace ns_hkMemoryMeshTexture_getHasMipMaps

// @f4 0x141f5d5b0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:68
namespace ns_hkMemoryMeshTexture_setHasMipMaps {
struct hkMemoryMeshTexture
{
    char pad[41];
    char m_filterMode;
};

void hkMemoryMeshTexture_setHasMipMaps(hkMemoryMeshTexture* p, bool hasMipMaps)
{
    p->m_filterMode = hasMipMaps;
}
}   // namespace ns_hkMemoryMeshTexture_setHasMipMaps

// @f4 0x141f5d5c0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:73
namespace ns_hkMemoryMeshTexture_getFilterMode {
struct hkMemoryMeshTexture { char pad[42]; signed char f; int hkMemoryMeshTexture_getFilterMode(); };
int hkMemoryMeshTexture::hkMemoryMeshTexture_getFilterMode() { return f; }
}   // namespace ns_hkMemoryMeshTexture_getFilterMode

// @f4 0x141f5d5d0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:78
namespace ns_hkMemoryMeshTexture_setFilterMode {
struct hkMemoryMeshTexture
{
    char pad[42];
    char m_usageHint;
};

void hkMemoryMeshTexture_setFilterMode(hkMemoryMeshTexture* p, char filterMode)
{
    p->m_usageHint = filterMode;
}
}   // namespace ns_hkMemoryMeshTexture_setFilterMode

// @f4 0x141f5d5e0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:83
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned short unk28;
    unsigned char unk2a;
    signed char value;
};
int hkMemoryMeshTexture_getUsageHint(const Record* record)
{
    return record->value;
}

// @f4 0x141f5d5f0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:88
namespace ns_hkMemoryMeshTexture_setUsageHint {
struct hkMemoryMeshTexture
{
    char pad[43];
    char f;
};

void hkMemoryMeshTexture_setUsageHint(hkMemoryMeshTexture* p, char hint)
{
    p->f = hint;
}
}   // namespace ns_hkMemoryMeshTexture_setUsageHint

// @f4 0x141f5d600  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:93
// src: PC_PDB_2019 0x141f5d600
class hkMemoryMeshTexture {
public:
    virtual int getTextureCoordChannel() const;
};

int hkMemoryMeshTexture::getTextureCoordChannel() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x2c);
}

// @f4 0x141f5d610  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:98
namespace ns_hkMemoryMeshTexture_setTextureCoordChannel {
// src: PC_PDB_2019 0x141f5d610
class hkMemoryMeshTexture {
public:
    virtual void setTextureCoordChannel(int);
};

void hkMemoryMeshTexture::setTextureCoordChannel(int channelIndex)
{
    *reinterpret_cast<int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x2c) = channelIndex;
}
}   // namespace ns_hkMemoryMeshTexture_setTextureCoordChannel

// @f4 0x141f5d620  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:132
namespace ns_hkMemoryMeshTexture_createSampler {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryMeshTexture_Sampler_ctor(uint64_t, uint64_t);

void hkMemoryMeshTexture_createSampler(int64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  if (value1 == 0) {
    return;
  }
  hkMemoryMeshTexture_Sampler_ctor((uint64_t)(value1), (uint64_t)(self + 0x10));
  return;
}
}   // namespace ns_hkMemoryMeshTexture_createSampler

// @f4 0x141f5d670  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:140
namespace ns_hkMemoryMeshTexture_equals {
// src: PC_PDB_2019 0x141f5d670 (hkMemoryMeshTexture::equals)


extern const hkClass hkMemoryMeshTextureClass;   // hkMemoryMeshTextureClass

// src: Havok (hkString)
class hkString
{
public:
    static int __cdecl memCmp(const void* buf1, const void* buf2, int n);
};

// src: Havok (hkString::strCmp; bound as a namespace-level function, so it cannot sit beside the class above)
int hkString_strCmp(const char* a, const char* b);




// src: Havok (hkString::strCmp on strings that may be null)
inline int compareStrings(const char* a, const char* b)
{
    if (a) {
        if (b)
            return hkString_strCmp(a, b);
        return 1;
    }
    return b ? -1 : 0;
}



// src: PC_PDB_2019 (hkMeshTexture)
class hkMeshTexture : public hkReferencedObject
{
public:
    enum Format {};
    enum FilterMode {};
    enum TextureUsageType {};
};

// src: PC_PDB_2019 (hkMemoryMeshTexture)
class hkMemoryMeshTexture : public hkMeshTexture
{
public:
    virtual bool equals(const hkMeshTexture* other) const;

    hkStringPtr m_filename;                                   // 10
    hkArray<unsigned char> m_data;                            // 18
    hkEnum<hkMeshTexture::Format, signed char> m_format;      // 28
    hkBool m_hasMipMaps;                                      // 29
    hkEnum<hkMeshTexture::FilterMode, signed char> m_filterMode;        // 2a
    hkEnum<hkMeshTexture::TextureUsageType, signed char> m_usageHint;   // 2b
    int m_textureCoordChannel;                                // 2c
};

bool hkMemoryMeshTexture::equals(const hkMeshTexture* other) const
{
    if (!other || !hkMemoryMeshTextureClass.equals(other->getClassType())) {
        return false;
    }
    const hkMemoryMeshTexture* otherTexture = static_cast<const hkMemoryMeshTexture*>(other);
    if (m_format != otherTexture->m_format || m_hasMipMaps != otherTexture->m_hasMipMaps
        || m_filterMode != otherTexture->m_filterMode || m_usageHint != otherTexture->m_usageHint
        || m_data.getSize() != otherTexture->m_data.getSize()
        || compareStrings(m_filename.cString(), otherTexture->m_filename.cString()) != 0
        || m_textureCoordChannel != otherTexture->m_textureCoordChannel) {
        return false;
    }
    return hkString::memCmp(m_data.begin(), otherTexture->m_data.begin(), m_data.getSize()) == 0;
}
}   // namespace ns_hkMemoryMeshTexture_equals

// @f4 0x141f5d770  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.cpp:166
extern unsigned char hkMemoryMeshTextureClass[];

void* hkMemoryMeshTexture_getClassType()
{
    return hkMemoryMeshTextureClass;
}

// @f4 0x141f5d780  Havok/common/base/container/array/hkArrayUtil.inl:43
void hkArrayUtil_constructWithArray_unsigned_char(uint8_t *t,int n,int64_t tcopy)
{
  uint8_t *value1;
  int64_t value2;

  value2 = (int64_t)n;
  if (0 < n) {
    value1 = t;
    do {
      *value1 = value1[tcopy - (int64_t)t];
      value2 = value2 + -1;
      value1 = value1 + 1;
    } while (value2 != 0);
  }
  return;
}

// @f4 0x141f5d7b0  Havok/common/base/types/hkBaseTypes.h:753
namespace ns_hkEnum_hkMeshTexture_FilterMode_signed_char_ctor {
// src: PC_PDB_2019 0x141f5d7b0

namespace hkMeshTexture {
    enum TextureUsageType {
        TEXTURE_USAGE_UNKNOWN = 0
    };
}


template struct hkEnum<hkMeshTexture::TextureUsageType, signed char>;
}   // namespace ns_hkEnum_hkMeshTexture_FilterMode_signed_char_ctor

// @f4 0x141f5d7c0  Havok/common/base/types/hkBaseTypes.h:753
unsigned char* hkEnum_hkMeshTexture_Format_signed_char_ctor(unsigned char* destination, unsigned char value)
{
    *destination = value;
    return destination;
}

// @f4 0x141f5d7d0  Havok/common/base/types/hkBaseTypes.h:753
unsigned char* hkEnum_hkMeshTexture_TextureUsageType_signed_char_ctor(unsigned char* destination, unsigned char value)
{
    *destination = value;
    return destination;
}

// @f4 0x141f5d7e0  Havok/common/geometryutilities/mesh/hkMeshTexture.h:72
namespace ns_hkMeshTexture_ctor {
struct hkMeshTexture;

struct hkMeshTexture
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
};

extern unsigned char hkMeshTexture_vftable[];

hkMeshTexture* hkMeshTexture_ctor(hkMeshTexture* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkMeshTexture_vftable;
    return apArg1;
}
}   // namespace ns_hkMeshTexture_ctor

// @f4 0x141f5d800
namespace ns_hkMemoryMeshTexture_Sampler_dtor {
struct Sampler;

struct Sampler
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkMemoryMeshTexture_Sampler_dtor(Sampler* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkMemoryMeshTexture_Sampler_dtor

// @f4 0x141f5d840  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.h:27
namespace ns_hkMemoryMeshTexture_Sampler_operator_new {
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

void hkMemoryMeshTexture_Sampler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkMemoryMeshTexture_Sampler_operator_new

// @f4 0x141f5d870  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshTexture.h:27
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMemoryMeshTexture_Sampler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f5d950
namespace ns_hkMemoryMeshTexture_Sampler_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// TLS slot holding the calling thread's hkMemoryRouter.
extern unsigned long hkMemoryRouter_s_memoryRouter;
// hkBaseObject vtable.
extern const void* hkBaseObject_vftable[];


// The router's heap allocator pointer sits at +0x58.
inline hkMemoryAllocator& GetThreadHeap()
{
    void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return **reinterpret_cast<hkMemoryAllocator**>(static_cast<uint8_t*>(router) + 0x58);
}


class hkMemoryMeshTexture
{
public:
    struct Sampler
    {
        const void* const* vtable;
        uint16_t m_referenceCount;
        uint16_t m_memSize;
        hkStringPtr m_imgFilename;

        static void Free(void* p, size_t nbytes)
        {
            Sampler* object = static_cast<Sampler*>(p);
            if (object->m_memSize != 0xffff)
            {
                nbytes = object->m_memSize;
            }
            GetThreadHeap().blockFree(p, static_cast<int>(nbytes));
        }

        void* hkMemoryMeshTexture_Sampler_scalar_deleting_dtor(unsigned int flags);
    };
};

void* hkMemoryMeshTexture::Sampler::hkMemoryMeshTexture_Sampler_scalar_deleting_dtor(unsigned int flags)
{
    m_imgFilename.~hkStringPtr();
    vtable = hkBaseObject_vftable;
    if (flags & 1)
    {
        Free(this, sizeof(Sampler));
    }
    return this;
}
}   // namespace ns_hkMemoryMeshTexture_Sampler_scalar_deleting_dtor

// @f4 0x141f5d9c0  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_unsigned_char_append {



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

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

    // src: PC_PDB_2019 0x141f5d9c0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned char>::_append(hkMemoryAllocator& alloc, unsigned char const* a, int numtoinsert);
}   // namespace ns_hkArrayBase_unsigned_char_append
