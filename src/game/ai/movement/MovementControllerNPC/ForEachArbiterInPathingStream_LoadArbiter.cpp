#include "f4_common.h"
#include <intrin.h>
#include "BSTSingletonImplicit.h"

// src: PC_PDB_2019 (BSFixedString: the pooled string pointer)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;   // 0x00
};

// src: PC_PDB_2019 (BSCRC32 is a namespace)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSPathingStreamRead: a virtual reader; slot 4 reads a 32-bit value, slot 8 a byte)
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void ReadUInt32(unsigned int* apValue);   // slot 4 (+0x20), src: reasoned name
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void ReadUInt8(unsigned char* apValue);   // slot 8 (+0x40), src: reasoned name
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>: pPtr)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        if (apObject != pPtr)
        {
            T* pOld = pPtr;
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pPtr = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;   // 0x00
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the reference count)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // 0x00
};

// src: PC_PDB_2019 (MovementArbiter: virtual, BSIntrusiveRefCounted at 8)
class MovementArbiter : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementArbiter();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void LoadGame(BSPathingStreamRead& arStream);   // slot 14 (+0x70)

    static bool GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString& arType);
};

// src: PC_PDB_2019 (MovementControllerAI::GetMovementArbiter)
class MovementControllerAI
{
public:
    bool GetMovementArbiter(const BSFixedString& arType, BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>& arspArbiter) const;
};

// src: PC_PDB_2019 (IBSTCreator<T>: the factory interface)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* CreateImpl() const;   // slot 1 (+0x8)
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;                       // 0x00
    Value value;                   // 0x08
    BSTScatterTableEntry* pNext;   // 0x10
};


// src: PC_PDB_2019 BSTFactoryManager<BSFixedString,IBSTCreator<MovementArbiter>,32,BSTSingletonImplicit>
// (a static hash map from the name to its creator)
template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef BSTScatterTableEntry<Key, const Creator*> Entry;

    virtual ~BSTFactoryManager();   // src: reasoned (8 bytes before the hash map, which starts at +0x08)

    // The entry holding the key, or null (one exit, as the table's kernel lookup).
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == aKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    const Entry* Find(const Key& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return FindEntry(pEntries, uiHash, aKey);
    }

    unsigned int uiPad08;        // 0x08
    unsigned int uiCapacity;     // 0x0c
    unsigned int uiFree;         // 0x10
    unsigned int uiGood;         // 0x14
    const Entry* pSentinel;      // 0x18
    Entry StaticEntries[N];      // 0x20
    Entry* pEntries;             // 0x320
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<MovementArbiter>, 32, BSTSingletonImplicit> MovementArbiterFactory;

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::LoadArbiter: loads one saved arbiter)
struct LoadArbiter
{
    BSContainer::ForEachResult operator()(BSPathingStreamRead& arStream)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        BSFixedString arbiterType;
        unsigned char ucarbiterType;
        arStream.ReadUInt8(&ucarbiterType);
        MovementArbiter::GetTypeFromSaveType(ucarbiterType, arbiterType);

        BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> sparbiter;
        if (!rController.GetMovementArbiter(arbiterType, sparbiter))
        {
            MovementArbiter* pArbiter = 0;
            const MovementArbiterFactory& rFactory = BSTSingletonImplicit<MovementArbiterFactory>::QInstance();
            const MovementArbiterFactory::Entry* pEntry = rFactory.Find(arbiterType);
            if (pEntry)
            {
                const IBSTCreator<MovementArbiter>* pCreator = pEntry->value;
                if (pCreator)
                    pArbiter = pCreator->CreateImpl();
            }
            sparbiter = pArbiter;
        }

        if (sparbiter)
            sparbiter->LoadGame(arStream);
        else
            eResult = BSContainer::kStop;
        return eResult;
    }

    const MovementControllerAI& rController;   // 0x00 (src: reasoned: the controller the arbiters are loaded into)
};

template <class F>
void ForEachArbiterInPathingStream(F& arFunctor, BSPathingStreamRead& arStream);

// src: PC_PDB_2019 0x140f2c250
template <class F>
void ForEachArbiterInPathingStream(F& arFunctor, BSPathingStreamRead& arStream)
{
    unsigned int isavedArbiterCount = 0;
    arStream.ReadUInt32(&isavedArbiterCount);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < isavedArbiterCount; ++i)
    {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = arFunctor(arStream);
    }
}

template void ForEachArbiterInPathingStream<LoadArbiter>(LoadArbiter& arFunctor, BSPathingStreamRead& arStream);
}
