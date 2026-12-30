// Functions of bsmain/BSIOStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include "shared/BSFixedString_dtor_.h"
#include "types/BSIOStreamTraits.h"

// @f4 0x141cc5880  bsmain/BSIOStream.cpp:17
namespace ns_BSIOStreamTraits_ctor_char {
// src: PC_PDB_2019 0x141cc5880

namespace BSResource {
    enum ErrorCode { ERROR_OK = 0 };
    class Stream;
    class Location;
}

struct BSTSmartPointerIntrusiveRefCount {};

template <typename T, typename Policy>
class BSTSmartPointer {
public:
    T* m_pObject;
    BSTSmartPointer() throw() : m_pObject(0) {}
};

class BSFixedString {
public:
    char const* m_data;
    BSFixedString(char const* text) throw();
    BSFixedString() throw() {}
};

namespace BSResource {
ErrorCode GetOrCreateStream(char const* name,
                            BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& out,
                            bool writeable,
                            Location* location) throw();
}

namespace BSResource {
class Location {
public:
    void** vtbl;
    bool bMounted;
};
}

namespace BSResource {
class Stream {
public:
    void** m_vtable;
    unsigned int m_pad08;
    volatile long m_refCount;

    int lockAndQuery() throw()
    {
        typedef int (*Fn)(Stream*);
        return ((Fn)m_vtable[1])(this);
    }
};
}

struct BSIOStreamTraits {
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    bool bValid;
    unsigned char pad[7];
    BSFixedString FileName;

    BSIOStreamTraits(char const* apNameText, bool abWriteable,
                     BSResource::Location* apOptionalStart, bool abFullReadHint) throw();
};

// src: PC_PDB_2019 0x141cc5880
BSIOStreamTraits::BSIOStreamTraits(char const* apNameText, bool abWriteable,
                                   BSResource::Location* apOptionalStart, bool abFullReadHint) throw()
    : spStream(), bValid(false), FileName(apNameText)
{
    BSResource::ErrorCode e = BSResource::GetOrCreateStream(apNameText, spStream, abWriteable, apOptionalStart);
    if (e == BSResource::ERROR_OK)
    {
        bool addHint;
        if (!abWriteable && abFullReadHint != abWriteable)
            addHint = true;
        else
            addHint = false;

        BSResource::Stream* pStream = spStream.m_pObject;
        unsigned int mask = addHint ? 14 : 10;

        long oldVal, newVal;
        do
        {
            oldVal = pStream->m_refCount;
            newVal = oldVal | mask;
        } while (_InterlockedCompareExchange(&pStream->m_refCount, newVal, oldVal) != oldVal);

        bValid = (pStream->lockAndQuery() == 0);
    }
}
}   // namespace ns_BSIOStreamTraits_ctor_char

// @f4 0x141cc5940  bsmain/BSIOStream.cpp:29
namespace ns_BSIOStreamTraits_ctor_BSTSmartPointer {
class BSFixedString
{
public:
    BSFixedString();

    const char* pData;
};

namespace BSResource
{
    enum ErrorCode
    {
        kErrorNone = 0,
        kErrorInvalidParameter = 6
    };

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;

        void IncRef()
        {
            long iOld = (long)uiFlags;
            long iExpected;
            do
            {
                iExpected = iOld;
                iOld = _InterlockedCompareExchange((long*)&uiFlags, iExpected + 0x1000, iExpected);
            } while (iOld != iExpected);
        }

        void SetFlags(unsigned int auiFlags)
        {
            long iOld;
            do
            {
                iOld = (long)uiFlags;
            } while (_InterlockedCompareExchange((long*)&uiFlags, iOld | auiFlags, iOld) != iOld);
        }

        bool QWritable() const { return (uiFlags & 1) != 0; }

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    class Stream : public StreamBase
    {
    public:
        virtual void v02();
        virtual void v03();
        virtual void v04();
        virtual void v05();
        virtual void v06();
        virtual void v07();
        virtual void v08();
        virtual void v09();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual bool GetName(BSFixedString& aName) const;

        ErrorCode Open(bool abWriteable, bool abFullReadHint)
        {
            if ((uiFlags & 1) != (unsigned int)abWriteable)
                return kErrorInvalidParameter;
            bool bFullRead = !abWriteable && abFullReadHint;
            unsigned int uiOpenFlags = bFullRead ? 0xe : 0xa;
            SetFlags(uiOpenFlags);
            return DoOpen();
        }
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr)
    {
        T* p = arPtr.pPtr;
        if (p)
            p->IncRef();
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSIOStreamTraits
{
public:
    BSIOStreamTraits(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, bool abWriteable, bool abFullReadHint);

    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;   // 00
    bool bValid;                                                                       // 08
    BSFixedString FileName;                                                            // 10
};

// src: PC_PDB_2019 0x141cc5940
BSIOStreamTraits::BSIOStreamTraits(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, bool abWriteable, bool abFullReadHint)
    : spStream(arspStream), bValid(spStream && spStream->Open(abWriteable, abFullReadHint) == BSResource::kErrorNone)
{
    if (spStream)
        spStream->GetName(FileName);
}
}   // namespace ns_BSIOStreamTraits_ctor_BSTSmartPointer

// @f4 0x141cc5a20  bsmain/BSIOStream.cpp:37
namespace ns_BSIOStreamTraits_Read {
namespace BSResource
{
    enum ErrorCode { kSuccess = 0 };

    class Stream
    {
    public:
        virtual ~Stream();
        virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;   // slot 6

        uint32_t uiTotalSize;       // 0x08
        uint32_t uiFlags;           // 0x0c

    };
}

template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

struct BSIOStreamTraits
{
    unsigned int Read(void* apDest, unsigned int auiBytes);

    BSTSmartPointer<BSResource::Stream> spStream;   // 0x00
    bool bValid;                                    // 0x08
    char pad09[7];
    void* FileName;                                 // 0x10
};

// src: PC_PDB_2019 0x141cc5a20
unsigned int BSIOStreamTraits::Read(void* apDest, unsigned int auiBytes)
{
    uint64_t uiread = 0;
    bValid = spStream && !(spStream->uiFlags & 1) && spStream->DoRead(apDest, auiBytes, uiread) == BSResource::kSuccess && uiread != 0;
    return (unsigned int)uiread;
}
}   // namespace ns_BSIOStreamTraits_Read

// @f4 0x141cc5a80  bsmain/BSIOStream.cpp:46
namespace ns_BSIOStreamTraits_Write {
namespace BSResource
{
enum ErrorCode
{
    kNone = 0
};

class Stream
{
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* aInfo);
    virtual ErrorCode DoClone(void* aspOut) const;
    virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;
    virtual ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead) const;
    virtual ErrorCode DoWrite(const void* apBuffer, uint64_t auiBytes, uint64_t& auiWrite) const;

    bool IsWritable() const { return (iFlags & 1) != 0; }

    uint32_t uiTotalSize;
    uint32_t iFlags;
};
}

template <class T, class RefManager>
struct BSTSmartPointer
{
    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

struct BSIOStreamTraits
{
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    bool bValid;
    BSFixedString FileName;

    unsigned int Write(const void* apSource, unsigned int auiBytes);
};

// src: PC_PDB_2019 0x141cc5a80
unsigned int BSIOStreamTraits::Write(const void* apSource, unsigned int auiBytes)
{
    uint64_t uiwrite = 0;
    BSResource::Stream* stream = spStream.pObject;
    bValid = stream && stream->IsWritable() && stream->DoWrite(apSource, auiBytes, uiwrite) == BSResource::kNone && uiwrite != 0;
    return static_cast<unsigned int>(uiwrite);
}
}   // namespace ns_BSIOStreamTraits_Write

// @f4 0x141cc5ae0  bsmain/BSIOStream.cpp:56
// The interface the stored object exposes; the tenth slot is queried.
struct Object
{
    virtual void slot0();                                  // 0x00
    virtual void slot1();                                  // 0x08
    virtual void slot2();                                  // 0x10
    virtual void slot3();                                  // 0x18
    virtual void slot4();                                  // 0x20
    virtual void slot5();                                  // 0x28
    virtual void slot6();                                  // 0x30
    virtual void slot7();                                  // 0x38
    virtual void slot8();                                  // 0x40
    virtual int32_t slot9(int64_t index, int32_t mode, int64_t* out);   // 0x48
};

// The lookup state.
struct Self
{
    Object* object;           // 0x00
    uint8_t found;            // 0x08
};

// Asks the stored object to resolve the index and records whether it did.
extern "C" int32_t BSIOStreamTraits_Seek(Self* self, int32_t index, int32_t mode)
{
    int64_t out = 0;
    if (self->object != 0 && self->object->slot9(index, mode, &out))
    {
        self->found = 1;
        return (int32_t)out;
    }
    self->found = 0;
    return (int32_t)out;
}

// @f4 0x141cc60c0  bsmain/BSIOStream.cpp:89
namespace ns_BSOStream_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Stream
{
    virtual void Destroy(uint32_t flags) throw();
    virtual void Pad1() throw();
    virtual void Close() throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

struct StreamPtr_141cc60c0
{
    ~StreamPtr_141cc60c0() throw()
    {
        Stream* s = stream;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    Stream* stream;
};
struct BSIOStreamTraits;

namespace BSTIOStream
{
    template <class T>
    class TOStream
    {
    public:
        virtual ~TOStream() throw() {}
        StreamPtr_141cc60c0 stream;    // 0x08
        char pad10[8];
        BSFixedString_dtor_ name;   // 0x18
    };
}

class BSOStream : public BSTIOStream::TOStream<BSIOStreamTraits>
{
public:
    virtual ~BSOStream() throw();
};

BSOStream::~BSOStream() throw()
{
    Stream* s = stream.stream;
    if (s)
    {
        long old, desired;
        do
        {
            old = s->refs;
            desired = old & 0xfffffff1;
        } while (_InterlockedCompareExchange(&s->refs, desired, old) != old);
        s->Close();
    }
}
}   // namespace ns_BSOStream_dtor

// @f4 0x141cc6190  bsmain/bstiostream.h:45
namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_ctor {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);
    const char* pData;
};


namespace BSTIOStream {

struct StreamRefCounted
{
    char pad0[0xc];
    volatile long iRefCount;

    void IncRef()
    {
        long iCur = iRefCount;
        long iExpected;
        do
        {
            iExpected = iCur;
            iCur = _InterlockedCompareExchange(&iRefCount, iExpected + 0x1000, iExpected);
        } while (iCur != iExpected);
    }
};

struct StreamPtr
{
    StreamPtr(const StreamPtr& aRhs) : p(aRhs.p) { if (aRhs.p) aRhs.p->IncRef(); }
    StreamRefCounted* p;
};

struct StreamBase
{
    StreamPtr spStream;
    bool bFlag;
    BSFixedString kName;
};

template <class T> class TIStream : public StreamBase
{
public:
    TIStream(const StreamBase& aRhs);
    virtual ~TIStream();
};

// src: PC_PDB_2019 0x141cc6190
template <class T> TIStream<T>::TIStream(const StreamBase& aRhs) : StreamBase(aRhs)
{
}

template TIStream<BSIOStreamTraits>::TIStream(const StreamBase&);

}
}   // namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_ctor

// @f4 0x141cc61f0  bsmain/bstiostream.h:166
namespace ns_BSTIOStream_TOStream_BSIOStreamTraits_ctor {
namespace BSResource {
class Stream {
public:
    virtual ~Stream();
    void IncRef() {
        long cur = refCount;
        long old;
        do {
            old = cur;
            cur = _InterlockedCompareExchange(&refCount, old + 0x1000, old);
        } while (cur != old);
    }
    uint32_t totalSize;
    volatile long refCount;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p) { p->IncRef(); }
};

template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& r) : pObj(r.pObj) {
        if (r.pObj)
            RefCount<T>::Acquire(r.pObj);
    }
    T* pObj;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);
    void* data;
};

struct BSIOStreamTraits {
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    bool bValid;
    BSFixedString FileName;
};

namespace BSTIOStream {
template <class Traits>
class TOStream : public Traits {
public:
    TOStream(const Traits& aRhs);
    virtual ~TOStream();
};

// src: PC_PDB_2019 0x141cc61f0
template <class Traits>
TOStream<Traits>::TOStream(const Traits& aRhs) : Traits(aRhs)
{
}

template TOStream<BSIOStreamTraits>::TOStream(const BSIOStreamTraits& aRhs);
}
}   // namespace ns_BSTIOStream_TOStream_BSIOStreamTraits_ctor

// @f4 0x141cc6250  bsmain/BSIOStream.h:39
// Stand-in for the string member at +0x10 (copied by the callee).
struct FixedStrHandle {
    void* handle;
};

// Stand-in for the refcounted target: the count lives in the upper 16 bits of refBits.
struct RefTarget {
    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    int32_t refBits;   // +0x0c
};

struct RefHandle {
    RefTarget*     target;  // +0x00
    uint8_t        flag;    // +0x08
    FixedStrHandle name;    // +0x10
};

FixedStrHandle* BSFixedString_ctor_2(FixedStrHandle* dst, const FixedStrHandle* src);

RefHandle* BSIOStreamTraits_ctor(RefHandle* dst, const RefHandle* src)
{
    dst->target = src->target;
    RefTarget* t = src->target;
    if (t != NULL) {
        uint32_t cur = (uint32_t)t->refBits;
        uint32_t exp;
        do {
            exp = cur;
            cur = (uint32_t)_InterlockedCompareExchange((long*)&t->refBits,
                                                        (long)(exp + 0x1000),
                                                        (long)exp);
        } while (cur != exp);
    }
    dst->flag = src->flag;
    BSFixedString_ctor_2(&dst->name, &src->name);
    return dst;
}

// @f4 0x141cc6320  bsmain/bstiostream.h:167
namespace ns_BSTIOStream_TOStream_BSIOStreamTraits_dtor {
struct Stream
{
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

struct StreamPtr_141cc6320
{
    ~StreamPtr_141cc6320() throw()
    {
        Stream* s = stream;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    Stream* stream;
};
struct BSIOStreamTraits;

namespace BSTIOStream
{
    template <class T>
    class TOStream
    {
    public:
        virtual ~TOStream() throw() {}
        StreamPtr_141cc6320 stream;    // 0x08
        char pad10[8];
        BSFixedString_dtor_ name;   // 0x18
    };

    template class TOStream<BSIOStreamTraits>;
}

void BSTIOStream_TOStream_BSIOStreamTraits_dtor(BSTIOStream::TOStream<BSIOStreamTraits>* stream) throw()
{
    stream->BSTIOStream::TOStream<BSIOStreamTraits>::~TOStream();
}
}   // namespace ns_BSTIOStream_TOStream_BSIOStreamTraits_dtor

// @f4 0x141cc6390  bsmain/BSIOStream.h:40
// Destructor of the engine fixed string type (src: RTTI).
void BSFixedString_dtor(void *self);

// Stand-in for the refcounted object held by the first member. Slot 0 is the
// virtual destructor; the count is kept in steps of 0x1000 in the high bits.
class RefCountedObject {
public:
    virtual void Release(int freeMemory);
    int unk08;
    long refCount;
};

// Stand-in holder: one refcounted pointer at +0x00 and a fixed string at +0x10.
struct RefCountedHolder {
    RefCountedObject *ref;
    int unk08;
    int unk0C;
    char name[0x10];
};

void BSIOStreamTraits_dtor(RefCountedHolder *self)
{
    BSFixedString_dtor(self->name);

    RefCountedObject *obj = self->ref;
    if (obj == 0) {
        return;
    }

    long expected = obj->refCount;
    long desired;
    long prev;
    do {
        prev = expected;
        desired = prev - 0x1000;
        expected = _InterlockedCompareExchange(&obj->refCount, desired, prev);
    } while (expected != prev);

    if ((desired & 0xfffff000) == 0) {
        obj->Release(1);
    }
}

// @f4 0x141cc63f0
namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Stream
{
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

struct StreamPtr_141cc63f0
{
    ~StreamPtr_141cc63f0() throw()
    {
        Stream* s = stream;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    Stream* stream;
};
struct BSIOStreamTraits;

namespace BSTIOStream
{
    template <class T>
    class TIStream
    {
    public:
        virtual ~TIStream() throw() {}
        static void operator delete(void* memory) throw()
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
        }
        void* BSTIOStream_TIStream_BSIOStreamTraits_scalar_deleting_dtor(uint32_t flags) throw();

        StreamPtr_141cc63f0 stream;    // 0x08
        char pad10[8];
        BSFixedString_dtor_ name;   // 0x18
    };

    template <class T>
    void* TIStream<T>::BSTIOStream_TIStream_BSIOStreamTraits_scalar_deleting_dtor(uint32_t flags) throw()
    {
        this->TIStream<T>::~TIStream();
        if (flags & 1)
            operator delete(this);
        return this;
    }
    template class TIStream<BSIOStreamTraits>;
}
}   // namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_scalar_deleting_dtor

// @f4 0x141cc6490
namespace ns_BSTIOStream_TOStream_BSIOStreamTraits_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Stream
{
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

struct StreamPtr_141cc6490
{
    ~StreamPtr_141cc6490() throw()
    {
        Stream* s = stream;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    Stream* stream;
};
struct BSIOStreamTraits;

namespace BSTIOStream
{
    template <class T>
    class TOStream
    {
    public:
        virtual ~TOStream() throw() {}
        static void operator delete(void* memory) throw()
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
        }
        void* BSTIOStream_TOStream_BSIOStreamTraits_scalar_deleting_dtor(uint32_t flags) throw();

        StreamPtr_141cc6490 stream;    // 0x08
        char pad10[8];
        BSFixedString_dtor_ name;   // 0x18
    };

    template <class T>
    void* TOStream<T>::BSTIOStream_TOStream_BSIOStreamTraits_scalar_deleting_dtor(uint32_t flags) throw()
    {
        this->TOStream<T>::~TOStream();
        if (flags & 1)
            operator delete(this);
        return this;
    }
    template class TOStream<BSIOStreamTraits>;
}
}   // namespace ns_BSTIOStream_TOStream_BSIOStreamTraits_scalar_deleting_dtor

// @f4 0x141cc6530
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSIStream_dtor(void*, int);

void* BSIStream_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSIStream_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141cc6590
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSOStream_dtor(void*, int);

void* BSOStream_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSOStream_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
