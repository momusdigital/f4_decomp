#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "TESForm.h"


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

private:
    BSReadWriteLock* pLock;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

private:
    BSReadWriteLock* pLock;
};

enum ExtraDataType : unsigned char
{
    kRadioData = 0x64,
    kRadioRepeater = 0x82
};

class __declspec(novtable) BSExtraData
{
public:
    explicit BSExtraData(ExtraDataType aeType) : pNext(0), usFlags(0), eType(aeType) {}
    virtual ~BSExtraData();

private:
    BSExtraData* pNext;
    unsigned short usFlags;
    ExtraDataType eType;
};

class BaseExtraList
{
public:
    bool HasExtra(unsigned char aeType) const;
    BSExtraData* GetExtraData(unsigned char aeType) const;
    bool RemoveExtra(unsigned char aeType);

private:
    unsigned char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);

    bool HasExtra(ExtraDataType aeType) const
    {
        BSAutoReadLock lock(ExtraRWLock);
        return BaseList.HasExtra(aeType);
    }

    BSExtraData* GetExtraData(ExtraDataType aeType) const
    {
        BSAutoReadLock lock(ExtraRWLock);
        return BaseList.GetExtraData(aeType);
    }

    bool RemoveExtra(ExtraDataType aeType)
    {
        BSAutoWriteLock lock(ExtraRWLock);
        return BaseList.RemoveExtra(aeType);
    }

private:
    unsigned char pad00[8];
    BaseExtraList BaseList;
    mutable BSReadWriteLock ExtraRWLock;
};

extern "C" unsigned int BSUntypedPointerHandle_21_5_hNull;

template <int FreeListBits, int AgeShift>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

protected:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    BSPointerHandle& operator=(const BSPointerHandle& arOther)
    {
        this->uiHandle = arOther.uiHandle;
        return *this;
    }
};

class ExtraRadioRepeater : public BSExtraData
{
public:
    ExtraRadioRepeater()
        : BSExtraData(kRadioRepeater), fInnerRadius(0.0f), fOuterRadius(0.0f), bUnlimitedRange(false)
    {
    }

    static void* operator new(size_t aSize) throw()
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    void SetTransmitter(const BSPointerHandle<TESObjectREFR>& arHandle, bool abUnlimitedRange,
                        float afInnerRadius, float afOuterRadius)
    {
        hTransmitter = arHandle;
        bUnlimitedRange = abUnlimitedRange;
        fInnerRadius = afInnerRadius;
        fOuterRadius = afOuterRadius;
    }

    BSPointerHandle<TESObjectREFR> hTransmitter;
    float fInnerRadius;
    float fOuterRadius;
    bool bUnlimitedRange;
};

class TESObjectREFR : public TESForm
{
public:
    void MakeTransmitterRepeater(TESObjectREFR* apTransmitterToRepeat, float aInnerRadius,
                                 float aOuterRadius, bool aUnlimitedRange);
    BSPointerHandle<TESObjectREFR> GetHandle();

private:
    unsigned char pad20[0xE0];
    ExtraDataList* spExtraList;
};

namespace RadioManager
{
    void RegisterRadioTransmitter(TESObjectREFR& arReference, unsigned int auiIndex, TESObjectREFR* apTransmitter);
    void UnregisterRadioTransmitter(TESObjectREFR& arReference, unsigned int auiIndex);
}

class BGSDynamicPersistenceManager
{
public:
    bool PromoteReference(TESObjectREFR* apReference, TESForm* apReason);
    bool DemoteReference(TESObjectREFR* apReference, TESForm* apReason, bool abForce);
};

extern "C" BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

// src: PC_PDB_2019 0x14047d160
void TESObjectREFR::MakeTransmitterRepeater(TESObjectREFR* apTransmitterToRepeat, float aInnerRadius,
                                            float aOuterRadius, bool aUnlimitedRange)
{
    const unsigned int uiPersistenceReason = 0x28C;
    const int iExtraDataChanged = INT32_MIN;

    if (!apTransmitterToRepeat)
    {
        if (spExtraList->HasExtra(kRadioRepeater))
        {
            RadioManager::UnregisterRadioTransmitter(*this, 0);
            spExtraList->RemoveExtra(kRadioRepeater);
            BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->DemoteReference(this, TESForm_GetFormByNumericID(uiPersistenceReason), false);
        }
    }
    else if (apTransmitterToRepeat->spExtraList->HasExtra(kRadioData))
    {
        ExtraRadioRepeater* pRepeater = static_cast<ExtraRadioRepeater*>(spExtraList->GetExtraData(kRadioRepeater));
        if (!pRepeater)
        {
            pRepeater = new ExtraRadioRepeater;
            spExtraList->AddExtra(pRepeater);
            AddChange(iExtraDataChanged);
        }

        if (!aUnlimitedRange && !(aOuterRadius - aInnerRadius >= 1.0f))
            aOuterRadius = aInnerRadius + 1.0f;

        pRepeater->SetTransmitter(apTransmitterToRepeat->GetHandle(), aUnlimitedRange, aInnerRadius, aOuterRadius);

        BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->PromoteReference(this, TESForm_GetFormByNumericID(uiPersistenceReason));
        RadioManager::RegisterRadioTransmitter(*this, 0, apTransmitterToRepeat);
    }
}


