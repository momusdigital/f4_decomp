// Functions of game/ai/FaceEmotionalIdles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include <stdlib.h>
#include "types/MemoryManager.h"

// @f4 0x1409c25f0  game/ai/FaceEmotionalIdles.cpp:567
namespace ns_SetupStateMachineData {
void* operator new[](size_t);

namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
    unsigned int QLength() const;

private:
    BSStringPool::Entry* pData;
};

// Field names describe their uses in the file format.
struct EmotionalStateData
{
    unsigned int uiUnknown00; // meaning unknown
    unsigned int stateCount;
    BSFixedString* names;
    unsigned int* records;
    unsigned int* offsets;
    unsigned int* values;
};

extern unsigned char* pRawData; // pRawData
extern EmotionalStateData state_2; // state

namespace {
enum StateMachineResult { kError = -1, kSuccess = 0 };

// src: PC_PDB_2019 0x1409c25f0
StateMachineResult SetupStateMachineData(unsigned char* apData, unsigned int auiSize)
{
    StateMachineResult result = kError;
    if (apData) {
        const unsigned int* header = reinterpret_cast<const unsigned int*>(apData);
        if (*header++ == 0x57a7face) {
            EmotionalStateData building;
            building.uiUnknown00 = (*header++ == 1) ? 20 : *header++;
            building.stateCount = *header++;
            unsigned int recordOffset = *header++;
            if (recordOffset < auiSize) {
                building.records = reinterpret_cast<unsigned int*>(apData + recordOffset);
                const size_t offsetsStart = recordOffset + sizeof(unsigned int) * (building.stateCount * 54);
                building.offsets = reinterpret_cast<unsigned int*>(apData + offsetsStart);
                building.values = building.offsets + (building.stateCount + 1);
                building.names = new BSFixedString[building.stateCount];
                const char* name = reinterpret_cast<const char*>(header);
                for (unsigned int i = 0; i < building.stateCount; ++i) {
                    BSFixedString strtemp(name);
                    building.names[i] = strtemp;
                    name += strtemp.QLength() + 1;
                }

                pRawData = apData;
                state_2 = building;
                result = kSuccess;
            }
        }
    }
    return result;
}
}
}   // namespace ns_SetupStateMachineData

// @f4 0x1409c2bd0  game/ai/FaceEmotionalIdles.cpp:832
// Loads the emotional idle states from a file: reads the whole file into a buffer, parses it and rebuilds the
// phoneme and modifier tables from the states.


extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSResource {

// src: PC_PDB_2019 (BSResource::ErrorCode)
enum ErrorCode {
    kNone = 0
};

// src: PC_PDB_2019 (BSResource::Location)
class Location;

// The shared part of every resource stream.  src: modding community (BSResource::StreamBase)
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;

    // src: modding community
    void DecRef()
    {
        uint32_t expected;
        uint32_t newFlags;
        uint32_t current = flags;
        do {
            expected = current;
            newFlags = expected - 0x1000;
            current = _InterlockedCompareExchange(reinterpret_cast<long*>(&flags), newFlags, expected);
        } while (current != expected);
        if ((newFlags & 0xFFFFF000) == 0) {
            delete this;
        }
    }

    // Marks the stream open (flag bits 1 to 3) and opens it.  src: reasoned name
    ErrorCode Open()
    {
        uint32_t oldFlags;
        do {
            oldFlags = flags;
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&flags), oldFlags | 0xE, oldFlags) !=
                 static_cast<long>(oldFlags));
        return DoOpen();
    }

    // Clears the open bits and closes the stream.  src: reasoned name
    void Close()
    {
        uint32_t oldFlags;
        do {
            oldFlags = flags;
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&flags), oldFlags & ~0xEu, oldFlags) !=
                 static_cast<long>(oldFlags));
        DoClose();
    }

    uint32_t totalSize;
    uint32_t flags;
};

// A readable resource stream.  src: modding community (BSResource::Stream)
class Stream : public StreamBase {
public:
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* info);
    virtual void DoClone(void* out) const = 0;
    virtual ErrorCode DoRead(void* buffer, uint64_t bytes, uint64_t& read) const = 0;
};

}  // namespace BSResource

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object) { object->DecRef(); }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}
    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* operator->() const { return object; }

    T* object;
};

namespace BSResource {

// src: PC_PDB_2019 0x141b7d440
ErrorCode GetOrCreateStream(const char* fileName, BSTSmartPointer<Stream>& stream, bool writable, Location* location);

}  // namespace BSResource

void FreeRawData();
uint32_t SetupStateMachineData_uchar_uint(char* buffer, uint32_t size);

// The text of the emotional idles file.
extern char* pRawData;

namespace FaceEmotionalIdles {

// src: PC_PDB_2019 0x1409c2a40
void FillPhonemesAndModifiersFromStates();

void ReadFromFilename(const char* fileName);

}  // namespace FaceEmotionalIdles

// src: PC_PDB_2019 0x1409c2bd0
void FaceEmotionalIdles::ReadFromFilename(const char* fileName)
{
    BSTSmartPointer<BSResource::Stream> stream;
    if (BSResource::GetOrCreateStream(fileName, stream, false, 0) == BSResource::kNone) {
        FreeRawData();
        if (stream->Open() == BSResource::kNone) {
            uint32_t size = stream->totalSize;
            pRawData = static_cast<char*>(MemoryManager::Instance().Allocate(size, 0, false));
            size = stream->totalSize;
            uint64_t bytesRead = 0;
            if (!(stream->flags & 1) && stream->DoRead(pRawData, size, bytesRead) == BSResource::kNone) {
                if (SetupStateMachineData_uchar_uint(pRawData, stream->totalSize)) {
                    delete[] pRawData;
                }
            }
            FillPhonemesAndModifiersFromStates();
            stream->Close();
        }
    }
}
