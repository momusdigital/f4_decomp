#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_TypeInfo.h"
#include "BSScript_IVirtualMachine.h"
#include <intrin.h>

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

namespace BSScript
{
    // Q14: BSScript_TypeInfo.h models TypeInfo as a single uData word; a local
    // union reproduces the game's TypeInfo(RawType) zero-extend + 32-bit raw type store.
    inline TypeInfo MakeRawType(unsigned int aeRawType)
    {
        union
        {
            TypeInfo kType;
            unsigned int eRawType;
        } u;
        u.kType.uData = 0;
        u.eRawType = aeRawType;
        return u.kType;
    }

    class Variable
    {
    public:
        enum
        {
            kRawType_Bool = 5
        };

        Variable()
        {
            VarType.uData = 0;
            uiValue = 0;
        }

        explicit Variable(bool abValue)
            : VarType(MakeRawType(kRawType_Bool)),
              uiValue(abValue ? 1 : 0)
        {
        }

        ~Variable()
        {
            Cleanup();
        }

    private:
        void Cleanup();

    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class TRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (apPtr)
            TRefCount<T>::Acquire(apPtr);
    }

    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr)
    {
        if (arspOther.pPtr)
            TRefCount<T>::Acquire(arspOther.pPtr);
    }

    ~BSTSmartPointer()
    {
        TRefCount<T>::Release(pPtr);
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace GameScript
{
    template <class T, class TAllocator>
    class QuestWaitArray : protected TAllocator, public BSTArrayBase
    {
    public:
        T& operator[](unsigned int auiIndex)
        {
            return static_cast<T*>(this->QBuffer())[auiIndex];
        }

        void Clear(bool abFreeMemory)
        {
            T* pElement = static_cast<T*>(this->QBuffer());
            if (pElement)
            {
                const unsigned int uiCount = size;
                for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
                {
                    pElement->~T();
                    ++pElement;
                }
                if (abFreeMemory)
                    this->Deallocate();
                size = 0;
            }
        }
    };

    struct QuestWaitItemEntry
    {
        unsigned int Key;
        bool Value;
        QuestWaitItemEntry* pNext;
    };

    class QuestWaitItemsTable
    {
    public:
        struct NoOpPreviousValueFunctor
        {
        };

        static unsigned int GetHash(const unsigned int& arKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, arKey, 0);
            return uiHash;
        }

        const QuestWaitItemEntry* GetAt(const QuestWaitItemEntry* apTable, unsigned int auiHash, unsigned int aKey) const
        {
            const QuestWaitItemEntry* pFound = 0;
            const QuestWaitItemEntry* pEntry = apTable ? &apTable[auiHash & (uiSize - 1)] : 0;
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
            return pFound;
        }

        bool GetAt(unsigned int aKey, bool& arValue) const
        {
            unsigned int uiHash = GetHash(aKey);
            const QuestWaitItemEntry* pEntry = GetAt(pTable, uiHash, aKey);
            bool bFound = (pEntry != 0);
            if (bFound)
                arValue = pEntry->Value;
            return bFound;
        }

        // Q14: passes a value copy for hashing alongside the const ref for the out-of-line
        // scatter-table insert so the compiler keeps the key in esi across GenerateCRC as LTCG does.
        bool SetAt(unsigned int aHashKey, const unsigned int& arKey, const bool& arValue)
        {
            NoOpPreviousValueFunctor kFunctor;
            unsigned int uiHash = GetHash(aHashKey);
            bool bInserted = BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(pTable, uiHash, arKey, arValue, kFunctor);
            while (!bInserted)
            {
                BSTScatterTableBase_Rehash_uint_bool();
                bInserted = BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(pTable, uiHash, arKey, arValue, kFunctor);
            }
            return bInserted;
        }

    private:
        bool BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(QuestWaitItemEntry* apTable, unsigned int auiHashValue, const unsigned int& arKey, const bool& arValue, NoOpPreviousValueFunctor& arFunctor);
        void BSTScatterTableBase_Rehash_uint_bool();

    public:
        unsigned int unk00;               // empty traits/hash-policy bases of BSTScatterTableKernel
        unsigned int uiSize;
        unsigned int uiFree;
        unsigned int uiLastFree;
        QuestWaitItemEntry* pTerminator;
        unsigned __int64 unk18;           // empty allocator base of BSTScatterTableBase
        QuestWaitItemEntry* pTable;
    };

    struct SuspendedScript
    {
        unsigned int uiStackID;
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    };

    namespace
    {
        class WaitingOnQuestStageItemScripts : public BSIntrusiveRefCounted
        {
        public:
            void HandleItemDone(unsigned int auiItemID);

            QuestWaitArray<SuspendedScript, BSTArrayHeapAllocator> kScripts;
            unsigned __int64 unk20;       // empty BSTHashMapTraits base of kItemsDone
            QuestWaitItemsTable kItemsDone;
            unsigned int uiItemsLeft;
        };
    }

    namespace
    {
        // src: PC_PDB_2019 0x14134ba60
        void WaitingOnQuestStageItemScripts::HandleItemDone(unsigned int auiItemID)
        {
            unsigned int uiKey = auiItemID; // Q14: value copy keeps key in esi across GenerateCRC
            bool bItemDone = false;
            if (kItemsDone.GetAt(uiKey, bItemDone) && !bItemDone)
            {
                kItemsDone.SetAt(uiKey, auiItemID, true);
                if (uiItemsLeft)
                    --uiItemsLeft;
            }

            if (uiItemsLeft == 0)
            {
                for (unsigned int i = 0; i < kScripts.size; ++i)
                {
                    SuspendedScript& rScript = kScripts[i];
                    rScript.pVM->ReturnFromLatent(rScript.uiStackID, BSScript::Variable(true));
                }
                kScripts.Clear(true);
            }
        }
    }
}
