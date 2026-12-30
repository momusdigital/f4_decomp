// Functions of bsresource/BSResourceEntryDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/BSEventFlag.h"

// @f4 0x141b6d200  bsresource/BSResourceEntryDB.cpp:115
namespace ns_BSResource_IEntryDB_GetOrCreateStream {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {

enum ErrorCode {
    EC_NONE = 0,
    EC_INVALID_PARAM = 2
};

class Stream;

class ID {
public:
    ID(const char* apName);

    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};

class Location {
public:
    virtual void* DeleteThis(uint32_t flags);
    virtual ErrorCode DoMount();
    virtual void DoUnmount();
    virtual ErrorCode DoCreateStream(const char* apName, BSTSmartPointer<Stream>& arspStream, Location*& apTextHint, bool abWritable, void* apInfo);

    bool bMounted;
};

namespace SDirectory2 {
struct Cursor;
}
}

void BSResource_SDirectory2_HandlePolicy_ReleaseReader(BSResource::SDirectory2::Cursor* apCursor);
void BSResource_SDirectory2_HandlePolicy_ReleaseWriter(BSResource::SDirectory2::Cursor* apCursor);

namespace BSResource {
namespace SDirectory2 {

struct ReaderPointer {
    Cursor* pCursor;
    ~ReaderPointer() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(pCursor); }
};

struct WriterPointer {
    Cursor* pCursor;
    ~WriterPointer() { BSResource_SDirectory2_HandlePolicy_ReleaseWriter(pCursor); }
};

}
}

BSResource::SDirectory2::ReaderPointer BSResource_SDirectory2_GetReader();
BSResource::SDirectory2::WriterPointer BSResource_SDirectory2_GetWriter();
bool BSResource_SDirectory2_Retrieve_ID_Stream(BSResource::SDirectory2::Cursor& arCursor, const BSResource::ID& arID, BSTSmartPointer<BSResource::Stream>& arspStream);
void BSResource_SDirectory2_Register(const BSResource::SDirectory2::WriterPointer& arWriter, const BSResource::ID& arID, const char* apName, BSResource::Location* apLocation);

namespace BSResource {

class IEntryDB {
public:
    virtual void* DeleteThis(uint32_t flags);

    ErrorCode GetOrCreateStream(const char* apNameText, Location& arLocation, BSTSmartPointer<Stream>& arspStream);
};

// src: PC_PDB_2019 0x141b6d200
ErrorCode IEntryDB::GetOrCreateStream(const char* apNameText, Location& arLocation, BSTSmartPointer<Stream>& arspStream)
{
    ID id(apNameText);
    ErrorCode result = EC_NONE;
    if (!BSResource_SDirectory2_Retrieve_ID_Stream(*BSResource_SDirectory2_GetReader().pCursor, id, arspStream)) {
        Location* plocation = 0;
        if (apNameText) {
            result = arLocation.DoCreateStream(apNameText, arspStream, plocation, false, 0);
            if (result == EC_NONE)
                BSResource_SDirectory2_Register(BSResource_SDirectory2_GetWriter(), id, apNameText, plocation);
        } else {
            result = EC_INVALID_PARAM;
        }
    }
    return result;
}

}
}   // namespace ns_BSResource_IEntryDB_GetOrCreateStream

// @f4 0x141b6d750  bsresource/BSResourceEntryDB.cpp:412
namespace ns_BSResource_EntryDBBaseUtil_RequestEntryAction {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template<class T> class BSTAtomicValue {
public:
    T Value;
    typedef volatile long InterlockedWord;

    T load() const { return Value; }
    T compareExchange(T expected, T desired) {
        return _InterlockedCompareExchange(reinterpret_cast<InterlockedWord*>(&Value), desired, expected);
    }
};

struct BSSafeSleep {
    unsigned retries;

    BSSafeSleep() : retries(0) {}
    void Wait() {
        if (retries < 10000) {
            ++retries;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;
namespace BSResource {
struct Info;
enum SeekMode { Set, Current, End };
class Stream;
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
enum ErrorCode { Success, NotExist, Busy = 6 };

class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual unsigned long long DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info &);
    unsigned uiTotalSize;
    unsigned uiFlags;

    bool IsWritable() const { return (uiFlags & 1) != 0; }

    unsigned IncRef() {
        unsigned observed = uiFlags;
        unsigned previous, next;
        do {
            previous = observed;
            next = previous + 0x1000;
            observed = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, previous);
        } while (observed != previous);
        return next >> 12;
    }

    unsigned DecRef() {
        unsigned observed = uiFlags;
        unsigned previous, next;
        do {
            previous = observed;
            next = previous - 0x1000;
            observed = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, previous);
        } while (observed != previous);
        return next >> 12;
    }
};

class Stream : public StreamBase {
public:
    virtual void DoClone(StreamPtr &) const = 0;
    virtual ErrorCode DoRead(void *, unsigned long long, unsigned long long &) const = 0;
    virtual ErrorCode DoReadAt(void *, unsigned long long, unsigned long long, unsigned long long &) const;
    virtual ErrorCode DoWrite(const void *, unsigned long long, unsigned long long &) const = 0;
    virtual ErrorCode DoSeek(long long, SeekMode, unsigned long long &) const = 0;
    virtual ErrorCode DoSetEndOfStream();
    virtual ErrorCode DoPrefetchAt(unsigned long long, unsigned long long, unsigned) const;
    virtual ErrorCode DoStartTaggedPrioritizedRead(void *, unsigned long long, unsigned long long, unsigned,
                                                   volatile unsigned *, unsigned &, BSEventFlag *) const;
    virtual ErrorCode DoWaitTags(volatile unsigned *, unsigned, BSEventFlag *) const;
    // Slot 14 takes just the priority when requesting the entire stream.
    virtual ErrorCode DoPrefetchAll(unsigned priority) const;
};
}

template<> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
public:
    typedef BSResource::Stream Stream;
    Stream* pPtr;

    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        if (rhs.pPtr != pPtr) {
            Stream* previous = pPtr;
            pPtr = rhs.pPtr;
            if (pPtr) pPtr->IncRef();
            if (previous && previous->DecRef() == 0)
                delete previous;
        }
        return *this;
    }
};

namespace BSResource {
struct FileID { unsigned uiFile, uiExt; };
struct ID : FileID { unsigned uiDir; };
class Location;

struct EntryBase {
    enum : unsigned { stateMask = 0x70000000, payloadMask = 0x07ffffff };
    ID NameID;
    BSTAtomicValue<volatile unsigned> Ctrl;
    StreamPtr pStream;
};

struct EntryDBBaseUtil {
    enum RequestAction { NoAction, Load };
    ErrorCode RequestEntryAction(EntryBase*, RequestAction&, unsigned) const;
    Location* pRootLocation;
    unsigned ResourcePriorityBase;
};

// src: PC_PDB_2019 0x141b6d750
ErrorCode EntryDBBaseUtil::RequestEntryAction(EntryBase* apEntry, RequestAction& arResult,
    unsigned aPriority) const {
    StreamPtr stream;
    bool done = false;
    arResult = NoAction;
    unsigned expected = apEntry->Ctrl.load();
    BSSafeSleep wait;
    ErrorCode result = NotExist;
    unsigned current = expected;
    unsigned state = expected & EntryBase::stateMask;

    do {
        if (state == 0) {
            stream = apEntry->pStream;
            if (stream.pPtr) {
                unsigned desired = ((expected & EntryBase::payloadMask) + 1) | 0x20000000;
                current = apEntry->Ctrl.compareExchange(expected, desired);
                if (current == expected) {
                    if (!stream.pPtr->IsWritable()) {
                        stream.pPtr->DoPrefetchAll(ResourcePriorityBase | (aPriority << 8));
                        done = true;
                    } else {
                        done = true;
                    }
                    arResult = Load;
                    result = Busy;
                }
            } else if (pRootLocation) {
                unsigned desired = ((expected & EntryBase::payloadMask) + 1) | 0x10000000;
                current = apEntry->Ctrl.compareExchange(expected, desired);
                if (current == expected) {
                    arResult = Load;
                    result = Busy;
                    done = true;
                }
            } else {
                result = NotExist;
                done = true;
            }
        } else if (state == 0x50000000) {
            stream = apEntry->pStream;
            if (!stream.pPtr) {
                result = NotExist;
                done = true;
            } else {
                unsigned desired = ((expected & EntryBase::payloadMask) + 1) | 0x20000000;
                current = apEntry->Ctrl.compareExchange(expected, desired);
                if (current == expected) {
                    if (!stream.pPtr->IsWritable()) {
                        stream.pPtr->DoPrefetchAll(ResourcePriorityBase | (aPriority << 8));
                        done = true;
                    } else {
                        done = true;
                    }
                    arResult = Load;
                    result = Busy;
                }
            }
        } else if (state == 0x70000000) {
            wait.Wait();
            current = apEntry->Ctrl.load();
        } else {
            result = state == 0x30000000 || state == 0x40000000 ? Success : Busy;
            done = true;
        }
        state = current & EntryBase::stateMask;
        expected = current;
    } while (!done);
    return result;
}

}
}   // namespace ns_BSResource_EntryDBBaseUtil_RequestEntryAction
