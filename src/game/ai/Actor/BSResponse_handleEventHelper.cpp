#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "Actor.h"

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aData, unsigned int auiSeed);
}

// Intrusive reference count shared by the handler functors and the responses.
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// One handler of an event for a receiver type; the count sits behind the virtual table pointer.
template <class TReceiver, class TParameter>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor() {}
    virtual bool ExecuteHandler(TReceiver& arHandlingObject, const TParameter& arParameter) = 0;

    unsigned int IncRef() { return RefCount.IncRef(); }
    unsigned int DecRef() { return RefCount.DecRef(); }

    BSIntrusiveRefCounted RefCount;   // 0x08
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->IncRef(); }
    static void Release(T* apObject) { if (apObject->DecRef() == 0) delete apObject; }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { if (pPtr) RefManager<T>::Release(pPtr); }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pPtr != arOther.pPtr)
        {
            T* pOld = pPtr;
            pPtr = arOther.pPtr;
            if (pPtr)
                RefManager<T>::Acquire(pPtr);
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;   // 0x00
};

// One slot of a scatter table; a free slot has no next entry.
template <class TKey, class TValue>
struct BSTScatterTableEntry
{
    TKey Key;                      // 0x00
    TValue Value;                  // 0x08
    BSTScatterTableEntry* pNext;   // 0x10
};

// Hash of a key: the CRC of the string pool entry's address.
template <class TKey>
struct BSTScatterKeyHash
{
    unsigned int operator()(const TKey& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }
};

template <class TKey, class TValue>
struct BSTDefaultScatterTable
{
};

template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<TKey, TValue> entry_type;

    // The entry of a key, or null; chains end at the table's sentinel.
    __forceinline entry_type* find(const TKey& arKey) const
    {
        unsigned int uiHash = BSTScatterKeyHash<TKey>()(arKey);
        entry_type* pTable = pEntries;
        entry_type* pFound = 0;
        if (pTable)
        {
            entry_type* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEnd);
            }
        }
        return pFound;
    }

    // Copies the value of a key into arValue; false when the key is absent.
    __forceinline bool GetAt(const TKey& arKey, TValue& arValue) const
    {
        entry_type* pEntry = find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned __int64 pad00;        // 0x00
    unsigned int uiPad08;          // 0x08
    unsigned int uiSize;           // 0x0c
    unsigned int uiFree;           // 0x10
    unsigned int uiGood;           // 0x14
    entry_type* pEnd;              // 0x18
    unsigned __int64 pad20;        // 0x20
    entry_type* pEntries;          // 0x28
};

// An event nobody answers stays unhandled.
template <class TKey>
class DoNothingUnhandledPolicy
{
public:
    virtual ~DoNothingUnhandledPolicy() {}
};

// src: PC_PDB_2019 (BSResponse: policy at 0x00, count at 0x08, mHandlerMap at 0x10, spBackupResponse at 0x40)
template <class TKey, class TReceiver, class TParameter, template <class> class TUnhandledPolicy>
class BSResponse : public BSIntrusiveRefCounted, public TUnhandledPolicy<TKey>
{
public:
    typedef IHandlerFunctor<TReceiver, TParameter> handler_type;
    typedef BSTSmartPointer<handler_type, BSTSmartPointerIntrusiveRefCount> handler_pointer;
    typedef BSTHashMap<TKey, handler_pointer, BSTDefaultScatterTable> map_type;

private:
    bool handleEventHelper(const TKey& arEventType, TReceiver& arHandlingObject, const TParameter& arParameter, bool& arbHandled);

    unsigned int uiPad0c;                                                             // 0x0c
    map_type mHandlerMap;                                                             // 0x10
    BSTSmartPointer<BSResponse, BSTSmartPointerIntrusiveRefCount> spBackupResponse;   // 0x40
};

// Runs the handler registered for the event type; an event without one goes to the backup response.
// src: PC_PDB_2019 0x140df5d00
template <>
bool BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>::handleEventHelper(const BSFixedString& arEventType, Actor& arHandlingObject, const BSFixedString& arParameter, bool& arbHandled)
{
    arbHandled = true;
    bool bResult = false;
    handler_pointer spHandler;
    if (mHandlerMap.GetAt(arEventType, spHandler))
        bResult = spHandler->ExecuteHandler(arHandlingObject, arParameter);
    else if (spBackupResponse)
        bResult = spBackupResponse->handleEventHelper(arEventType, arHandlingObject, arParameter, arbHandled);
    else
        arbHandled = false;
    return bResult;
}
