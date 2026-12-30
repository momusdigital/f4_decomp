// Functions of bscompanion/BSCompanionConnection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include "shared/BSTListHeapAllocator.h"

// @f4 0x141b0b120  bscompanion/BSCompanionConnection.cpp:132
namespace ns_BSCompanionConnection_QueueMessage {
typedef void* HANDLE;
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE hSemaphore, long lReleaseCount, long* lpPreviousCount);


extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, uint32_t* apState);  // MemoryManager::UpdateInitState

class BSSemaphore {
public:
    void Signal(long aiCount = 1) { ReleaseSemaphore(hSemaphore, aiCount, nullptr); }

    HANDLE hSemaphore;
};


template <class T, class Allocator>
class BSTList {
public:
    bool AddBack(const T& arItem);

    void* pHead;
};

class BSCompanionConnection {
public:
    enum MESSAGE_TYPE : uint8_t {  // values not needed here
    };

    class BSCompanionMessage {
    public:
        uint8_t* pMessage;
        uint64_t uiSize;
        MESSAGE_TYPE eType;
        bool bOwnsMessage;
    };

    virtual ~BSCompanionConnection();

    void QueueMessage(const uint8_t* apMessage, uint64_t aSize, MESSAGE_TYPE aType);

    uint8_t KeepAliveReceiveTimer[0x10];  // +0x08: BSPrecisionTimer
    BSSpinLock SendQueueLock;  // +0x18
    BSTList<BSCompanionMessage, BSTListHeapAllocator> SendQueue;  // +0x20
    BSSpinLock ReceptionQueueLock;  // +0x28
    void* ReceptionQueue;  // +0x30: BSTList<Json::Value, BSTListHeapAllocator>
    BSSemaphore SendSemaphore;  // +0x38
};

// src: PC_PDB_2019 0x141b0b120
void BSCompanionConnection::QueueMessage(const uint8_t* apMessage, uint64_t aSize, MESSAGE_TYPE aType)
{
    uint8_t* pBuffer = nullptr;
    if (aSize != 0 && apMessage != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        pBuffer = static_cast<uint8_t*>(MemoryManager_Instance_cbuffer.Allocate(aSize, 0, false));
        memcpy_s(pBuffer, aSize, apMessage, aSize);
    }
    {
        BSAutoLock<BSSpinLock> kAutoLock(SendQueueLock);
        BSCompanionMessage kMessage = { pBuffer, aSize, aType, true };
        SendQueue.AddBack(kMessage);
    }
    SendSemaphore.Signal();
}
}   // namespace ns_BSCompanionConnection_QueueMessage

// @f4 0x141b0b750  bscompanion/BSCompanionConnection.cpp:279
namespace ns_BSCompanionConnection_Send {
template <class T>
struct BSTListNode {
    BSTListNode* next;
    BSTListNode* prev;
    T data;
};

template <class T, class Alloc>
struct BSTList {
    BSTListNode<T>* head;
    void RemoveFirst();
};

struct MemoryManager {
    friend struct BSCompanionConnection;
    void Deallocate(void* p, bool b);
protected:
    static void UpdateInitState(char* p, unsigned int* fence);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

struct BSCompanionConnection {
    class BSCompanionMessage {
    public:
        const unsigned char* pData;
        uint64_t uiSize;
        unsigned char type;
        bool bFreeData;
    };

    virtual void Slot0() = 0;
    virtual void IsConnected() = 0;
    virtual void Disconnect() = 0;
    virtual void RegisterOnDisconnect() = 0;
    virtual void UnregisterOnDisconnect() = 0;
    virtual void SendData(unsigned char* data, uint64_t size) = 0;

    unsigned char KeepAliveReceiveTimer[0x10];
    BSSpinLock SendQueueLock;
    BSTList<BSCompanionMessage, BSTListHeapAllocator> SendQueue;
    unsigned char unused[0x18];
    unsigned char* pSendMessageHeader;
    unsigned char tail[0x58];

private:
    bool IsSendQueueEmpty();
    void Send();
};

// The five-byte send header: a four-byte length followed by the message type.
inline void WriteMessageHeader(unsigned char* header, uint32_t size, unsigned char type)
{
    header[4] = type;
    uint32_t length = size;
    memcpy_s(header, 5, &length, sizeof(length));
}

// src: PC_PDB_2019 0x141b0b750
void BSCompanionConnection::Send()
{
    if (IsSendQueueEmpty())
        return;

    BSCompanionMessage message;
    {
        BSAutoLock<BSSpinLock> lock(SendQueueLock);
        message = SendQueue.head->next->data;
        SendQueue.RemoveFirst();
    }

    unsigned char* header = pSendMessageHeader;
    uint32_t length = static_cast<uint32_t>(message.uiSize);
    WriteMessageHeader(header, length, message.type);
    SendData(pSendMessageHeader, 5);

    if (message.uiSize)
        SendData(const_cast<unsigned char*>(message.pData), message.uiSize);

    if (message.bFreeData) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(const_cast<unsigned char*>(message.pData), false);
    }
}
}   // namespace ns_BSCompanionConnection_Send

// @f4 0x141b0c080  bscore/bstlist.inl:311
namespace ns_BSTList_Json_Value_BSTListHeapAllocator_AddBack {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};
namespace Json {
    // src: PC_PDB_2019 (class name); layout from jsoncpp (public source): value, type, comments, offsets.
    class Value {
    public:
        Value(const Value& other);

    private:
        union ValueHolder {
            long long int_;
            double real_;
            char* string_;
            void* map_;
        } value_;
        unsigned int type_;
        void* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };
}
template<class T> struct BSTListNode {
    BSTListNode* next;
    BSTListNode* previous;
    T value;
};
template<class T> class BSTListHeapAllocator {
protected:
    static BSTListNode<T>* AllocateNode() {
        return static_cast<BSTListNode<T>*>(MemoryManager::GetSingleton()->Allocate(sizeof(BSTListNode<T>), 0, false));
    }
};
template<class T, template<class> class A> class BSTList : public A<T> {
public:
    bool AddBack(const T& aValue);
private:
    BSTListNode<T>* pList;
};
// src: PC_PDB_2019 0x141b0c080
template<> bool BSTList<Json::Value, BSTListHeapAllocator>::AddBack(const Json::Value& aValue) {
    bool added = false;
    if (!pList) {
        pList = AllocateNode();
        if (pList) {
            pList->next = pList;
            pList->previous = pList;
        }
    }

    if (pList) {
        auto* entry = AllocateNode();
        if (entry) {
            new (&entry->value) Json::Value(aValue);
            entry->next = pList;
            entry->previous = pList->previous;
            pList->previous->next = entry;
            pList->previous = entry;
            added = true;
        }
    }
    return added;
}
}   // namespace ns_BSTList_Json_Value_BSTListHeapAllocator_AddBack
