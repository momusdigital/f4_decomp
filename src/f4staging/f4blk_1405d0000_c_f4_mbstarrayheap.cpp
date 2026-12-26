// src/f4staging/f4blk_1405d0000_c_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1405dca50
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1405dca50 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405dca50 (function name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases and layouts of the stand-in types)

class HandleManager;
class TESObjectREFR;
class BGSLocation;
class TESQuest;

namespace BSStringPool
{
    class Entry;
}

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class, PrintLine and its parameters)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);

    static ConsoleLog* GetSingleton();
};

extern ConsoleLog* DAT_1458e0ae0;   // ConsoleLog::pinstanceS

inline ConsoleLog* ConsoleLog::GetSingleton() { return DAT_1458e0ae0; }

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aCRC, unsigned int aValue, unsigned int aSeed);
}

// src: PDB 1.10.155 (the class template, member, the default constructor, the destructor, the conversion and the
// dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (the class template, its member)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
__declspec(noalias) bool FUN_14000ac90(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);

extern const ObjectRefHandle DAT_1438cce04;   // the invalid handle

// src: PDB 1.10.155 (class template, member, the constructors, the destructor and the comparison)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& aIt) const { return pCurrent != aIt.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    T* pCurrent;
};

// src: PDB 1.10.155 (class over the kit's allocator and base: begin, end, operator[])
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }
    unsigned int QSize() const { return size; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class, members, QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QBuffer)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.uiUsingInternalBuffer ? ExtendedBuffer.Core.Buffer.InternalA : ExtendedBuffer.Core.Buffer.pExternal; }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (class, LockForRead, UnlockRead and the members)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

// src: PDB 1.10.155 (Lock and Unlock): the read-lock policy of the shared BSAutoLock
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (class, virtual slots, AliasName, QName, QType)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* apFile) = 0;
    virtual void InitItem(TESForm* apForm) = 0;
    virtual const BSFixedString& QType() const = 0;

    const BSFixedString& QName() const { return AliasName; }

    BSFixedString AliasName;       // 08
    TESQuest* pOwningQuest;        // 10
    unsigned int uiAliasID;        // 18
    unsigned int uiFlags;          // 1c
    unsigned short eFillType;      // 20
    uint8_t unknown022[0x6];
};

class BGSRefAlias : public BGSBaseAlias
{
};

extern BSFixedString DAT_1459da838;   // BGSRefAlias::Type
extern BSFixedString DAT_1458e29a8;   // BGSRefAlias::CollType
extern BSFixedString DAT_1459da588;   // BGSLocAlias::Type

// the checked cast to a reference alias: the alias when its type is a reference or a reference collection
inline BGSRefAlias* AsRefAlias(BGSBaseAlias* apAlias)
{
    BGSRefAlias* pResult = 0;
    if (apAlias && (apAlias->QType().pData == DAT_1459da838.pData || apAlias->QType().pData == DAT_1458e29a8.pData))
        pResult = static_cast<BGSRefAlias*>(apAlias);
    return pResult;
}

// src: PDB 1.10.155 (class, bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (the scatter table: members, GetAt)
template <class Key, class Value>
class BSTDefaultScatterTableMap
{
public:
    struct Entry
    {
        Key key;          // 00
        Value value;      // 08
        Entry* pNext;     // 10
    };

    Entry* Find(Key aKey, unsigned int auiCRC)
    {
        if (!pTable)
            return 0;
        Entry* pEntry = &pTable[auiCRC & (uiSize - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        Entry* pResult = 0;
        do
        {
            if (pEntry->key == aKey)
            {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pResult;
    }

    bool GetAt(Key aKey, Value& arValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        Entry* pResult = Find(aKey, uiCRC);
        if (pResult)
        {
            arValue = pResult->value;
            return true;
        }
        return false;
    }

    uint8_t unknown00[0xc];
    unsigned int uiSize;      // 0c
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    Entry* pSentinel;         // 18
    uint8_t unknown20[0x8];
    Entry* pTable;            // 28
};

// the lambda in OutputAliases: the alias and the running index, captured by reference
struct OutputAliasesCollFunctor
{
    BGSRefAlias*& prefalias;
    unsigned int& uiindex;
};

BSContainer::ForEachResult FUN_1405e3cd0(const OutputAliasesCollFunctor* apThis, ObjectRefHandle aHandle);

// prints one alias line with no form
inline void PrintAliasNone(const char* apFormat, const char* apAliasName)
{
    ConsoleLog::GetSingleton()->PrintLine(apFormat, apAliasName);
}

// prints one alias line with the form it is filled with
inline void PrintAliasForm(const char* apFormat, const char* apAliasName, const TESForm* apForm, unsigned int auiFormID)
{
    ConsoleLog::GetSingleton()->PrintLine(apFormat, apAliasName, apForm->GetFormEditorID(), auiFormID);
}

// src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x2f0)
class TESQuest : public TESForm
{
public:
    void OutputAliases();

    uint8_t unknown020[0x50];
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;   // 70
    BSTDefaultScatterTableMap<unsigned int, BGSLocation*> pAliasedLocMap;      // 88
    BSTArray<BSTSmallArray<ObjectRefHandle, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;   // b8
    BSReadWriteLock AliasAccessLock;   // d0
};

// src: PC_PDB_2019 0x1405dca50
void TESQuest::OutputAliases()
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> aliasLock(AliasAccessLock);

    unsigned int uiindex;
    const unsigned int uiCount = pAliasesA.QSize();
    ConsoleLog::GetSingleton()->PrintLine("- %u Aliases for quest '%s' (%08X)-", uiCount, GetFormEditorID(), GetFormID());

    for (unsigned int i = 0; i < uiCount; ++i)
    {
        BGSRefAlias* prefalias = AsRefAlias(pAliasesA[i]);

        if (prefalias)
        {
            if (prefalias->QType().pData == DAT_1458e29a8.pData)
            {
                if (hAliasedHandlesA[i].QSize())
                {
                    uiindex = 0;
                    OutputAliasesCollFunctor kFunctor = { prefalias, uiindex };
                    BSTSmallArray<ObjectRefHandle, 1>& rHandles = hAliasedHandlesA[i];
                    const unsigned int uiSize = rHandles.QSize();
                    BSTArrayIterator<ObjectRefHandle> it(uiSize == 0 ? 0 : static_cast<ObjectRefHandle*>(rHandles.QBuffer()));
                    BSTArrayIterator<ObjectRefHandle>* pit = &it;
                    for (BSTArrayIterator<ObjectRefHandle> end(uiSize == 0 ? 0 : static_cast<ObjectRefHandle*>(rHandles.QBuffer()) + uiSize); *pit != end; ++*pit)
                    {
                        if (FUN_1405e3cd0(&kFunctor, **pit) != BSContainer::Continue)
                            break;
                    }
                }
                else
                {
                    PrintAliasNone("REF COLL '%s' -> NONE", prefalias->QName().QString());
                }
            }
            else
            {
                ObjectRefHandle hRef(hAliasedHandlesA[i].QSize() > 0 ? hAliasedHandlesA[i][0] : DAT_1438cce04);
                NiPointer<TESObjectREFR> spref;
                FUN_14000ac90(hRef, spref);
                if (spref)
                    PrintAliasForm("REF '%s'-> '%s' (%08X)", prefalias->QName().QString(), spref, spref->GetFormID());
                else
                    PrintAliasNone("REF '%s'-> NONE", prefalias->QName().QString());
            }
        }
        else
        {
            BGSBaseAlias* pLocAlias = pAliasesA[i];
            if (pLocAlias && pLocAlias->QType().pData == DAT_1459da588.pData)
            {
                BGSLocation* pLocation = 0;
                if (pAliasedLocMap.GetAt(pLocAlias->uiAliasID, pLocation) && pLocation)
                    PrintAliasForm("LOC '%s'-> '%s' (%08X)", pLocAlias->QName().QString(), (TESForm*)pLocation, ((TESForm*)pLocation)->GetFormID());
                else
                    PrintAliasNone("LOC '%s'-> NONE", pLocAlias->QName().QString());
            }
        }
    }
}
}   // namespace f4m_1405dca50
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
