#include "f4_common.h"
#include <type_traits>
#include "types/MovementMessage.h"

// src: PC_PDB_2019, container traversal result
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 0x141b107a0
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

class __multiple_inheritance Actor;


// src: PC_PDB_2019, fixed-capacity scatter table and its entry links
template <class Key, class Value, uint32_t N>
class BSTStaticHashMap
{
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    const Entry* FindEntry(const Key& arKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pTable = pEntries;
        const Entry* pResult = nullptr;
        if (pTable)
        {
            const Entry* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    uint64_t reserved;
    uint32_t reservedFlags;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    Entry staticEntries[N];
    Entry* pEntries;

public:
    bool GetAt(const Key& arKey, Value& arValue) const
    {
        const Entry* pEntry = FindEntry(arKey);
        const bool bFound = pEntry != nullptr;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }
};

// src: PC_PDB_2019, free list and inline element storage
template <class T>
struct BSTFreeListElem
{
    T value;
    BSTFreeListElem* pNext;
};

template <class T>
class BSTFreeList
{
protected:
    virtual ~BSTFreeList();

private:
    BSTFreeListElem<T>* pFree;
    uint32_t uiCapacity;
    uint32_t uiFree;
};

template <class T, uint32_t N>
class BSTStaticFreeList : public BSTFreeList<T>
{
    BSTFreeListElem<T> entries[N];
};

// src: PC_PDB_2019, message map layout and wrapper types
template <uint32_t N>
class ActorMovementMessageMap
{
    struct IMessageHandlerWrapper
    {
        virtual ~IMessageHandlerWrapper();
        virtual BSContainer::ForEachResult ProcessMessage(Actor& arActor, const MovementMessage& arMessage) const;
    };

    // src: PC_PDB_2019, wrapper for a typed actor message callback
    template <class Message>
    struct MessageHandlerWrapper : IMessageHandlerWrapper
    {
        BSContainer::ForEachResult (Actor::*pHandler)(const Message&);
    };

    // src: raw storage for a wrapper with an actor member function
    struct RawMessageHandlerWrapperType
    {
        typename std::aligned_storage<sizeof(MessageHandlerWrapper<MovementMessage>),
                                      __alignof(MessageHandlerWrapper<MovementMessage>)>::type storage;
    };

    BSTStaticFreeList<RawMessageHandlerWrapperType, N> MessageTypeWrappers;
    BSTStaticHashMap<uint32_t, BSTFreeListElem<RawMessageHandlerWrapperType>*, N> MessageTypeToMessageHandlerWrapperMap;

public:
    BSContainer::ForEachResult ProcessMessage(Actor& arActor, const MovementMessage& arMessage) const;
};

// src: PC_PDB_2019 0x140def220
template <>
BSContainer::ForEachResult ActorMovementMessageMap<16>::ProcessMessage(Actor& arActor, const MovementMessage& arMessage) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    BSTFreeListElem<RawMessageHandlerWrapperType>* pWrapper;
    const uint32_t uiMessageType = arMessage.GetMessageType();
    if (MessageTypeToMessageHandlerWrapperMap.GetAt(uiMessageType, pWrapper))
    {
        if (pWrapper)
        {
            const auto* pHandler = reinterpret_cast<const IMessageHandlerWrapper*>(&pWrapper->value.storage);
            eResult = pHandler->ProcessMessage(arActor, arMessage);
        }
    }
    return eResult;
}
