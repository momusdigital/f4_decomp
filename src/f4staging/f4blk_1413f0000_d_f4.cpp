// src/f4staging/f4blk_1413f0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1413fdf10
namespace f4m_1413fdf10 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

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
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;           // +0x14
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char cUnk30[0xd0];                         // the event sink and holder bases and the reference's data
    BSTSmartPointer<ExtraDataList> spExtraList;  // +0x100
};

struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The game keeps an out-of-line copy of it per type (TESObjectREFR: 0x14000ac90).
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019 REF_ACTIVATE_DATA
struct REF_ACTIVATE_DATA
{
    ObjectRefHandle hParentRef;
    float fDelay;
};

// src: PC_PDB_2019 BSSimpleList<T> (one node: the item and the next node)
template <class T>
class BSSimpleList
{
public:
    T kItem;
    BSSimpleList* pNext;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    volatile int iLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// The extra data (type 0xb3) that lists the form IDs of further parents: a small array of 8-byte entries.
struct ParentFormIDEntry
{
    unsigned int uiFormID;
    unsigned int uiPad04;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;   // bit 31 set while the elements use the local buffer
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    T* QData() { return static_cast<T*>((this->uiCapacity >> 31) ? static_cast<void*>(this->kData.cLocalBuffer) : this->kData.pHeapBuffer); }
};

class ExtraParentFormIDs : public BSExtraData
{
public:
    BSTSmallArray<ParentFormIDEntry, 1> FormIDArray;  // +0x18
};

class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const;
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PC_PDB_2019 ExtraDataList
class ExtraDataList
{
public:
    BSSimpleList<REF_ACTIVATE_DATA*>* GetActivateParentList() const;

    bool HasType(unsigned char aucType) const
    {
        BSAutoReadLock locker(&ExtraRWLock);
        return ExtraData.HasExtra(aucType);
    }
    BSExtraData* GetByType(unsigned char aucType) const
    {
        BSAutoReadLock locker(&ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }

    unsigned int uiRefCount;               // +0x00
    BaseExtraList ExtraData;               // +0x08
    mutable BSReadWriteLock ExtraRWLock;   // +0x20
};

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x1413fdf10
        bool RecursiveParentSearch(unsigned int auiFormIDTarget, TESObjectREFR* apCurChild)
        {
            bool bFound = false;
            BSSimpleList<REF_ACTIVATE_DATA*>* pNode = apCurChild->spExtraList->GetActivateParentList();
            while (pNode && !bFound) {
                if (pNode->kItem) {
                    NiPointer<TESObjectREFR> spref;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pNode->kItem->hParentRef, spref);
                    if (spref) {
                        if (spref->iFormID == auiFormIDTarget)
                            bFound = true;
                        else
                            bFound = RecursiveParentSearch(auiFormIDTarget, spref);
                    }
                    if (!bFound)
                        pNode = pNode->pNext;
                }
            }
            if (!bFound && apCurChild->spExtraList->HasType(0xb3)) {
                ExtraParentFormIDs* pExtra = static_cast<ExtraParentFormIDs*>(apCurChild->spExtraList->GetByType(0xb3));
                const unsigned int uiCount = pExtra->FormIDArray.size;
                bool bMatched = false;
                for (unsigned int i = 0; i < uiCount; ++i) {
                    if (pExtra->FormIDArray.QData()[i].uiFormID == auiFormIDTarget) {
                        i = uiCount;
                        bMatched = true;
                    }
                }
                if (bMatched)
                    bFound = true;
            }
            return bFound;
        }
    }
}
}   // namespace f4m_1413fdf10
