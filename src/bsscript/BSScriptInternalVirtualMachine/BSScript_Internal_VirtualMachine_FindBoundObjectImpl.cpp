#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

namespace BSStringPool
{
    class Entry;
}

// BSFixedString.h declares no members yet; this copy adds the constructor and destructor used here.
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

// The game's global delete frees through the memory manager.
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiStart);
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (apPtr)
            RefManager::Acquire(apPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    const BSTSmartPointer& operator=(T* apPtr);   // 0x141334e10 for BSScript::Object

    T* pPtr;   // 0x0
};

namespace BSScript
{
    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();
    };

    // src: reasoned (intrusive reference count at 0x8, released through the virtual destructor)
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long uiRefCount;        // 0x8
        BSFixedString kName;    // 0x10

        void IncRef() { _InterlockedIncrement(&uiRefCount); }
        unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    };

    namespace Internal
    {
        // An object bound to a handle; bit 0 of the pointer marks it as const.  src: reasoned
        class AttachedScript : public BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>
        {
        public:
            AttachedScript(const AttachedScript& arOther)
                : BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>(arOther.GetObject())
            {
                pPtr = arOther.pPtr;
            }
            ~AttachedScript() { pPtr = GetObject(); }
            AttachedScript& operator=(const AttachedScript& arOther)
            {
                Object* pother = arOther.pPtr;
                pPtr = GetObject();
                BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>::operator=(
                    reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pother) & ~1ui64));
                pPtr = pother;
                return *this;
            }
            Object* GetObject() const { return reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pPtr) & ~1ui64); }
        };
    }
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// A small array that keeps one element in place and shares a heap block for more.  src: reasoned
template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(&pData)->~T();
    }
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther)
    {
        if (arOther.uiSize == 1)
        {
            if (uiSize == 1)
                *reinterpret_cast<T*>(&pData) = *reinterpret_cast<const T*>(&arOther.pData);
            else
                new (&pData) T(*reinterpret_cast<const T*>(&arOther.pData));
        }
        else
        {
            if (uiSize == 1)
                reinterpret_cast<T*>(&pData)->~T();
            pData = arOther.pData;
        }
        uiSize = arOther.uiSize;
        return *this;
    }
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        const T* pElements = uiSize > 1 ? pData : reinterpret_cast<const T*>(&pData);
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
            eResult = static_cast<BSContainer::ForEachResult>(arFunctor(pElements[i]));
        return eResult;
    }

    unsigned int uiSize;   // 0x0
    T* pData;              // 0x8 (holds the single element in place when uiSize is 1)
};

// A node of a scatter table: key, value and the next node of the chain.  src: reasoned
template <class K, class V>
struct BSTScatterTableEntry
{
    K kKey;                          // 0x0
    V kValue;                        // 0x8
    BSTScatterTableEntry* pNext;     // 0x18
};

// src: reasoned (layout of BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript>>; the kernel, base and
// map layers of the game's scatter table are folded into one class here)
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    unsigned int Hash(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const K& aKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    bool GetAtImpl(const K& aKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(pTable, Hash(aKey), aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    bool GetAt(const K& aKey, V& arValue) const { return GetAtImpl(aKey, arValue); }

    unsigned __int64 uiUnk00;      // 0x0
    unsigned int uiUnk08;          // 0x8
    unsigned int uiSize;           // 0xc
    unsigned int uiFree;           // 0x10
    unsigned int uiLastFree;       // 0x14
    entry_type* pTerminator;       // 0x18
    unsigned __int64 uiUnk20;      // 0x20
    entry_type* pTable;            // 0x28
};

// The closure of the lambda in this function (lambda_930cba5d84e5ab0d55e2fed36d85771f); its body is the game's
// function at 0x14274d110.
struct lambda_930cba5d84e5ab0d55e2fed36d85771f_BSScriptInternalVirtualMachine_lambda_930cba5d_operator_call
{
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>* parAttachedObj;
    BSFixedString* pstypeName;
    bool* pabMatchExactType;
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>* ppconstObj;
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>* ppconstObjType;
    unsigned int operator()(const BSScript::Internal::AttachedScript& arScript) const;   // 0x14274d110
};

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine
        {
        public:
            bool FindBoundObjectImpl(unsigned __int64 auiCObjHandle, const char* asObjectTypeName, bool abAllowConst,
                                     bool abMatchExactType,
                                     BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arAttachedObj) const;

            char unk0000[0xbe00];
            BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript> > kAttachedScripts;   // 0xbe00
        };

        // src: PC_PDB_2019 0x142743340
        bool VirtualMachine::FindBoundObjectImpl(unsigned __int64 auiCObjHandle, const char* asObjectTypeName,
                                                 bool abAllowConst, bool abMatchExactType,
                                                 BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arAttachedObj) const
        {
            bool result = false;
            if (arAttachedObj.pPtr)
            {
                Object* pold = arAttachedObj.pPtr;
                arAttachedObj.pPtr = 0;
                BSTSmartPointerIntrusiveRefCount::Release(pold);
            }

            BSTSmallSharedArray<AttachedScript> attachedList;

            if (kAttachedScripts.GetAt(auiCObjHandle, attachedList))
            {
                BSFixedString stypeName(asObjectTypeName);
                BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> pconstObj;
                BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pconstObjType;
                lambda_930cba5d84e5ab0d55e2fed36d85771f_BSScriptInternalVirtualMachine_lambda_930cba5d_operator_call kFunctor = { &arAttachedObj, &stypeName,
                                                                                   &abMatchExactType, &pconstObj,
                                                                                   &pconstObjType };
                attachedList.ForEach(kFunctor);

                if (!arAttachedObj.pPtr &&
                    (abAllowConst || (pconstObjType.pPtr && pconstObjType.pPtr->kName.pData == stypeName.pData)) &&
                    pconstObj.pPtr)
                {
                    Object* pobj = pconstObj.pPtr;
                    pobj->IncRef();
                    arAttachedObj.pPtr = pobj;
                }
                result = arAttachedObj.pPtr != 0;
            }
            else
            {
                Object* pprevious = arAttachedObj.pPtr;
                if (pprevious)
                {
                    arAttachedObj.pPtr = 0;
                    if (pprevious->DecRef() == 0)
                        delete pprevious;
                }
            }
            return result;
        }
    }
}
