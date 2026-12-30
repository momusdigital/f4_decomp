// src: PC_PDB_2019 0x142744590
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScript_ICachedErrorMessage.h"

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
    char* pBuffer;     // +0x00
    char* pEnd;        // +0x08
    char* pPos;        // +0x10
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const char* apData);

    template <class T>
    __forceinline BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = aValue;
                pBuffer->pPos += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // +0x08
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // +0x10
    bool UseStreamBuffer;                          // +0x18
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSScript {
class Object;
class IObjectHandlePolicy;
struct IHandleReaderWriter;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void V008(); virtual void V010(); virtual void V018(); virtual void V020(); virtual void V028();
    virtual void V030(); virtual void V038(); virtual void V040(); virtual void V048(); virtual void V050();
    virtual void V058(); virtual void V060(); virtual void V068(); virtual void V070(); virtual void V078();
    virtual void V080(); virtual void V088(); virtual void V090(); virtual void V098(); virtual void V0A0();
    virtual void V0A8(); virtual void V0B0(); virtual void V0B8(); virtual void V0C0(); virtual void V0C8();
    virtual void V0D0(); virtual void V0D8(); virtual void V0E0(); virtual void V0E8(); virtual void V0F0();
    virtual void V0F8(); virtual void V100(); virtual void V108(); virtual void V110(); virtual void V118();
    virtual void V120(); virtual void V128(); virtual void V130(); virtual void V138(); virtual void V140();
    virtual void V148(); virtual void V150(); virtual void V158(); virtual void V160(); virtual void V168();
    virtual void V170(); virtual void V178(); virtual void V180(); virtual void V188(); virtual void V190();
    virtual void V198(); virtual void V1A0(); virtual void V1A8(); virtual void V1B0(); virtual void V1B8();
    virtual void V1C0(); virtual void V1C8(); virtual void V1D0(); virtual void V1D8(); virtual void V1E0();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& akMsg, int aeSeverity) const;   // +0x1e8
    unsigned int uiRefCount;
};

class IVMObjectBindInterface { public: virtual ~IVMObjectBindInterface(); };
class IVMSaveLoadInterface { public: virtual ~IVMSaveLoadInterface(); };

template <class T>
class BSTSmartPointer {
public:
    T* pObject;
};

namespace Internal {

class AttachedScript {
public:
    void* pData;
};

struct AttachedScriptArray {   // BSTSmallSharedArray<AttachedScript>
    unsigned int uiSize;
    union {
        AttachedScript* pHeap;
        AttachedScript kLocal;
    };
    const AttachedScript* data() const { return uiSize > 1 ? pHeap : &kLocal; }
    template <class F>
    BSContainer::ForEachResult ForEach(F& arF) const
    {
        const AttachedScript* pData = data();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
            eResult = arF.BSScript_Internal_WriteObjectTableEntryFunctor_operator_call(pData[i]);
        return eResult;
    }
};

struct AttachedEntry {
    unsigned __int64 key;
    AttachedScriptArray value;
    AttachedEntry* pNext;
};

class VirtualMachine;

struct AttachedMap {
    struct iterator {
        iterator() {}
        iterator(AttachedEntry* apCur, AttachedEntry* apEnd) : pCur(apCur), pEnd(apEnd)
        {
            while (IsEmptySlot())
                ++pCur;
        }
        void SkipEmpty()
        {
            for (bool b = true; b; ) {
                if (pCur < pEnd && !pCur->pNext)
                    ++pCur;
                else
                    b = false;
            }
        }
        bool IsEmptySlot() const { return pCur < pEnd && !pCur->pNext; }
        iterator& operator++()
        {
            do
                ++pCur;
            while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& o) const { return pCur != o.pCur; }
        AttachedEntry& operator*() const { return *pCur; }
        AttachedEntry* pCur;
        AttachedEntry* pEnd;
    };
    iterator begin() const
    {
        iterator it;
        it.pCur = 0;
        it.pEnd = 0;
        if (pEntries) {
            it.pCur = pEntries;
            it.pEnd = pEntries + uiCapacity;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        if (pEntries) {
            it.pCur = pEntries + uiCapacity;
            it.pEnd = pEntries + uiCapacity;
        } else {
            it.pCur = 0;
            it.pEnd = 0;
        }
        return it;
    }
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(F& arF) const
    {
        iterator it = begin();
        iterator e = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != e && eResult == BSContainer::kContinue; ++it)
            eResult = arF(*it);
        return eResult;
    }
    unsigned int uiPad00;
    unsigned int uiSize;            // +0x04
    unsigned int uiFree;            // +0x08
    unsigned int uiCapacity;        // +0x0c
    AttachedEntry* pSentinel;       // +0x10
    void* pAllocPad18;              // +0x18
    void* pAllocPad20;              // +0x20
    AttachedEntry* pEntries;        // +0x28
};

struct DetachedArray {   // BSTArray<BSTSmartPointer<Object>>
    typedef BSTSmartPointer<Object> T;
    T* begin() const
    {
        T* p = 0;
        if (uiSize)
            p = pData;
        return p;
    }
    T* end() const
    {
        T* p = 0;
        if (uiSize)
            p = pData + uiSize;
        return p;
    }
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(F& arF) const
    {
        for (T* p = begin(), *e = end(); p != e; ++p) {
            if (arF.BSScript_Internal_WriteDetachedObjectTableFunctor_operator_call(*p) != BSContainer::kContinue)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
    T* pData;                // +0x00
    unsigned int uiCapacity; // +0x08
    unsigned int uiPad0c;    // +0x0c
    unsigned int uiSize;     // +0x10
};

struct WriteObjectTableEntryFunctor {
    WriteObjectTableEntryFunctor(BSStorage& arStorage, const IHandleReaderWriter& arRW, IObjectHandlePolicy& arPolicy,
                                 const IVMSaveLoadInterface& arSL, const VirtualMachine& arVM, unsigned __int64 aHandle)
        : rStorage(arStorage), rRW(arRW), rPolicy(arPolicy), rSL(arSL), rVM(arVM), uiHandle(aHandle), bSuccess(true) {}
    BSContainer::ForEachResult BSScript_Internal_WriteObjectTableEntryFunctor_operator_call(const AttachedScript& arScript);
    BSStorage& rStorage;
    const IHandleReaderWriter& rRW;
    IObjectHandlePolicy& rPolicy;
    const IVMSaveLoadInterface& rSL;
    const VirtualMachine& rVM;
    unsigned __int64 uiHandle;
    bool bSuccess;
};

struct WriteDetachedObjectTableFunctor {
    WriteDetachedObjectTableFunctor(BSStorage& arStorage, const IVMSaveLoadInterface& arSL, const VirtualMachine& arVM)
        : rStorage(arStorage), rSL(arSL), rVM(arVM), bSuccess(true) {}
    BSContainer::ForEachResult BSScript_Internal_WriteDetachedObjectTableFunctor_operator_call(const BSTSmartPointer<Object>& arObject);
    BSStorage& rStorage;
    const IVMSaveLoadInterface& rSL;
    const VirtualMachine& rVM;
    bool bSuccess;
};

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface {
public:
    bool SaveObjectTable(BSStorage& akStorage, const IHandleReaderWriter& akHandleReaderWriter) const;

    char pad020[0x90 - 0x20];
    IObjectHandlePolicy& rkHandlePolicy;            // 0x90
    char pad098[0xbe00 - 0x98];
    AttachedMap kAttachedScripts;                   // 0xbe00
    char padbe30[0xbe40 - 0xbe30];
    DetachedArray kDetachedScripts;                 // 0xbe40
    char padbe58[0xbfec - 0xbe58];
    unsigned int uiSaveObjectCount;                 // 0xbfec
};

struct SaveEntryFunctor {
    bool& rbOk;
    BSStorage& rStorage;
    const IHandleReaderWriter& rRW;
    IObjectHandlePolicy& rPolicy;
    const IVMSaveLoadInterface& rSL;
    const VirtualMachine& rVM;
    __forceinline BSContainer::ForEachResult operator()(const AttachedEntry& arEntry) const
    {
        WriteObjectTableEntryFunctor kwriteFunctor(rStorage, rRW, rPolicy, rSL, rVM, arEntry.key);
        arEntry.value.ForEach(kwriteFunctor);
        if (rbOk && kwriteFunctor.bSuccess)
            rbOk = true;
        else
            rbOk = false;
        return rbOk ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// src: PC_PDB_2019 0x142744590
bool VirtualMachine::SaveObjectTable(BSStorage& akStorage, const IHandleReaderWriter& akHandleReaderWriter) const
{
    bool bSuccess = akStorage.Write(uiSaveObjectCount) == BSStorageDefs::kSuccess;
    bool bOk;
    if (bSuccess) {
        SaveEntryFunctor kEntry = { bOk, akStorage, akHandleReaderWriter, rkHandlePolicy, *this, *this };
        bOk = true;
        kAttachedScripts.ForEach(kEntry);
    }
    if (bSuccess && bOk && akStorage.Write(kDetachedScripts.uiSize) == BSStorageDefs::kSuccess) {
        WriteDetachedObjectTableFunctor kwriteFunctor(akStorage, *this, *this);
        kDetachedScripts.ForEach(kwriteFunctor);
        bSuccess = kwriteFunctor.bSuccess;
    } else {
        bSuccess = false;
    }
    if (!bSuccess) {
        CachedErrorMessageImpl<const char*> kMsg("Unable to write object table to save game");
        PostCachedErrorToLogger(kMsg, 2);
    }
    return bSuccess;
}
}
}
