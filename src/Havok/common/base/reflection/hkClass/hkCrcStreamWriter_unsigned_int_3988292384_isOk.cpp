// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// src: Havok 2014.1 SDK, Common/Base/System/Io/Writer/hkStreamWriter.h and Crc/hkCrcStreamWriter.h/.inl
class hkStreamWriter : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int write(const void* buf, int nbytes) = 0;
};

template<typename T, T poly>
class hkCrcStreamWriter : public hkStreamWriter
{
public:
    virtual hkBool isOk() const;
    virtual int write(const void* ptr, int nbytes);
    static inline T calcPermute(T p);
protected:
    T m_crc;
};

template<typename T, T poly>
hkBool hkCrcStreamWriter<T, poly>::isOk() const
{
    return true;
}

template<typename T, T poly>
T hkCrcStreamWriter<T, poly>::calcPermute(T p)
{
    for (int i = 0; i < 8; ++i)
    {
        if (p & 1)
        {
            p = poly ^ (p >> 1);
        }
        else
        {
            p = p >> 1;
        }
    }
    return p;
}

template<typename T, T poly>
int hkCrcStreamWriter<T, poly>::write(const void* ptr, int nbytes)
{
    const hkUint8* buf = static_cast<const hkUint8*>(ptr);
    T crc = m_crc;
    for (int n = 0; n < nbytes; ++n)
    {
        T permute = calcPermute((crc ^ buf[n]) & 0xff);
        crc = permute ^ (crc >> 8);
    }
    m_crc = crc;
    return nbytes;
}

template class hkCrcStreamWriter<hkUint32, 0xedb88320>;
