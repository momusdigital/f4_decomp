// Functions of shared/tesforms/world/TESObjectREFR_ExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <math.h>
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "shared/TESMagicTargetForm.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "NiPointer.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSTransform.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x14047d4e0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:885
namespace ns_TESObjectREFR_MakeReceiver {

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    explicit BSExtraData(unsigned char aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


class BGSSoundOutput;

namespace TESObjectACTIDefs
{
// src: PC_PDB_2019 (TESObjectACTIDefs::RadioReceiverData)
struct RadioReceiverData
{
    RadioReceiverData() : pSoundOutput(0), fFrequency(0.0f), fVolume(1.0f), bStartsActive(true), bNoSignalStatic(false) {}
    RadioReceiverData(BGSSoundOutput* apSoundOutput, float afFrequency, float afVolume, bool abStartsActive, bool abNoSignalStatic)
        : pSoundOutput(apSoundOutput), fFrequency(afFrequency)
    {
        float fClamped = afVolume > 1.0f ? 1.0f : (afVolume < 0.0f ? 0.0f : afVolume);
        fVolume = fClamped;
        bStartsActive = abStartsActive;
        bNoSignalStatic = abNoSignalStatic;
    }

    bool operator==(const RadioReceiverData& arOther) const
    {
        return pSoundOutput == arOther.pSoundOutput && fFrequency == arOther.fFrequency && fVolume == arOther.fVolume && bStartsActive == arOther.bStartsActive &&
               bNoSignalStatic == arOther.bNoSignalStatic;
    }

    BGSSoundOutput* pSoundOutput;
    float fFrequency;
    float fVolume;
    bool bStartsActive;
    bool bNoSignalStatic;
};
} // namespace TESObjectACTIDefs

// src: PC_PDB_2019 (ExtraRadioReceiver)
class ExtraRadioReceiver : public BSExtraData
{
public:
    explicit ExtraRadioReceiver(const TESObjectACTIDefs::RadioReceiverData& arData) : BSExtraData(0xc0), kData(arData) {}
    virtual ~ExtraRadioReceiver();

    TESObjectACTIDefs::RadioReceiverData kData;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);

    BSExtraData* pHead;
    void* pPresence;
    void* pTail;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    void AddExtraLocked(BSExtraData* apExtra)
    {
        BSAutoWriteLock kLock(ExtraRWLock);
        ExtraData.AddExtra(apExtra);
    }
    bool RemoveExtra(unsigned char aucType);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};


// src: PC_PDB_2019 (TESObjectACTI)
class TESObjectACTI : public TESForm
{
public:
    void QReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;
    bool IsRadio() const { return static_cast<bool>((usActiFlags >> 4) & 1); }

    char pad020[0x120];
    unsigned short usActiFlags;
};

class TESObjectREFR;

namespace RadioManager
{
void RegisterRadioReceiver(TESObjectREFR& arRef, const TESObjectACTIDefs::RadioReceiverData& arData);
} // namespace RadioManager

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot028();
    virtual void Slot030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(unsigned int auiChangeFlags);

    void MakeReceiver(float aFreq, float aVolume, BGSSoundOutput* apOutputOverride, bool aActive, bool aNoStatic);
    // TESObjectREFR::IsCellAttached.
    bool IsCellAttached() const;

    char pad008[0xd8];
    TESForm* pObjectReference;
    char pad0E8[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14047d4e0
void TESObjectREFR::MakeReceiver(float aFreq, float aVolume, BGSSoundOutput* apOutputOverride, bool aActive, bool aNoStatic)
{
    TESObjectACTIDefs::RadioReceiverData newReceiverData(apOutputOverride, aFreq, aVolume, aActive, aNoStatic);
    TESObjectACTIDefs::RadioReceiverData baseReceiverData;
    bool bHasBaseData = false;
    TESForm* pBase = pObjectReference;
    if (pBase && pBase->cFormType == 0x1b && static_cast<TESObjectACTI*>(pBase)->IsRadio())
    {
        static_cast<TESObjectACTI*>(pBase)->QReceiverData(baseReceiverData);
        bHasBaseData = true;
    }
    ExtraRadioReceiver* pReceiver = static_cast<ExtraRadioReceiver*>(spExtraList->GetByType(0xc0));
    if (pReceiver)
    {
        if (bHasBaseData && newReceiverData == baseReceiverData)
            spExtraList->RemoveExtra(0xc0);
        else
            pReceiver->kData = newReceiverData;
    }
    else if (!bHasBaseData || !(newReceiverData == baseReceiverData))
    {
        pReceiver = new ExtraRadioReceiver(newReceiverData);
        spExtraList->AddExtraLocked(pReceiver);
        AddChange(0x80000000);
    }
    if (IsCellAttached())
        RadioManager::RegisterRadioReceiver(*this, newReceiverData);
}
}   // namespace ns_TESObjectREFR_MakeReceiver

// @f4 0x14047d740  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:916
namespace ns_TESObjectREFR_SetReceiverActive {
class TESBoundObject;
class TESWaterForm;
namespace TESObjectACTIDefs {
struct RadioReceiverData {
    RadioReceiverData() : pOutputOverride(0), fFrequency(0.0f), fVolume(1.0f), bActive(true), NoStatic(false) {}
    bool operator==(const RadioReceiverData& arData) const {
        return pOutputOverride == arData.pOutputOverride && fFrequency == arData.fFrequency &&
               fVolume == arData.fVolume && bActive == arData.bActive && NoStatic == arData.NoStatic;
    }
    BGSSoundOutput* pOutputOverride;
    float fFrequency;
    float fVolume;
    bool bActive;
    bool NoStatic;
};
}
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

class TESObjectREFR;

namespace RadioManager
{
bool SetReceiverActive(BSPointerHandle<TESObjectREFR> aReceiver, bool abActive);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};








class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    uint64_t uiUnknown00;               // meaning unknown
    uint64_t uiUnknown08;               // meaning unknown
    uint64_t uiUnknown10;               // meaning unknown
    uint64_t uiUnknown18;               // meaning unknown
    TESBoundObject* pUnknown20;         // the base object (TESObjectACTI is tested)
    uint64_t uiUnknown28;               // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool SetReceiverActive(bool abActive);
    BSPointerHandle<TESObjectREFR> GetHandle();
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
};
class TESObject : public TESForm
{
};

class DestructibleObjectData;
class BGSTerminal;

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;  // +08 guess
        };
    }
}



class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        short sMinX;  // guess
        short sMinY;  // guess
        short sMinZ;  // guess
        short sMaxX;  // guess
        short sMaxY;  // guess
        short sMaxZ;  // guess
    };

    BOUND_DATA BoundData;                       // +20
    BGSMod::Template::Items ObjectTemplate;     // +30
    BGSPreviewTransform PreviewTransform;       // +50
    BGSSoundTagComponent SoundTagComponent;     // +60
};

class TESBoundAnimObject : public TESBoundObject
{
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;  // +08 guess
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString strModel;           // +08 guess
    unsigned int* pTextures;          // +10 guess
    unsigned int* pMaterials;         // +18 guess
    unsigned int* pAddons;            // +20 guess
    unsigned char ucNumTextures;      // +28 guess
    unsigned char ucNumMaterials;     // +29 guess
    unsigned char ucNumAddons;        // +2A guess
};








class TESObjectACTI : public TESBoundAnimObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESMagicTargetForm,
                      public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm,
                      public BGSKeywordForm,
                      public BGSPropertySheet,
                      public BGSForcedLocRefType,
                      public BGSNativeTerminalForm,
                      public BGSNavmeshableObject
{
public:
    void QReceiverData(TESObjectACTIDefs::RadioReceiverData& arOutData) const;
    BGSSoundDescriptorForm* pSoundLoop;       // +128
    BGSSoundDescriptorForm* pSoundActivate;   // +130
    TESWaterForm* pWaterForm;                 // +138
    unsigned short uiFlags;                   // +140
};

class BSExtraData {
public:
    explicit BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), cEtype(aeType) {}
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

class ExtraRadioReceiver : public BSExtraData {
public:
    explicit ExtraRadioReceiver(const TESObjectACTIDefs::RadioReceiverData& arData) : BSExtraData(0xc0), data(arData) {}
    virtual ~ExtraRadioReceiver();
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    TESObjectACTIDefs::RadioReceiverData data; // inferred
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};




typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> ReadGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> WriteGuard;


class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
    BaseExtraList list;
    mutable BSReadWriteLock lock;

    BSExtraData* GetExtraData(unsigned char type) const {
        ReadGuard guard(lock);
        return list.GetExtraData(type);
    }
};

// src: PC_PDB_2019 0x14047d740
bool TESObjectREFR::SetReceiverActive(bool abActive)
{
    TESObjectACTIDefs::RadioReceiverData baseReceiverData;
    bool hasBaseData = false;
    TESBoundObject* base = data.pUnknown20;
    if (base && base->cFormType == 0x1b) {
        const TESObjectACTI* activator = static_cast<const TESObjectACTI*>(base);
        bool isRadio = (activator->uiFlags >> 4) & 1;
        if (isRadio) {
            activator->QReceiverData(baseReceiverData);
            hasBaseData = true;
        }
    }

    WriteGuard guard(spExtraList.pPtr->lock);
    ExtraRadioReceiver* receiver = static_cast<ExtraRadioReceiver*>(spExtraList.pPtr->GetExtraData(0xc0));
    bool result;
    if (!hasBaseData && !receiver) {
        result = false;
    } else {
        result = true;
        bool currentActive = receiver ? receiver->data.bActive : baseReceiverData.bActive;
        if (currentActive != abActive) {
            RadioManager::SetReceiverActive(GetHandle(), abActive);
            if (receiver) {
                receiver->data.bActive = abActive;
                // The extra is dropped once it holds nothing beyond the base object data.
                if (hasBaseData && receiver->data == baseReceiverData)
                    spExtraList.pPtr->RemoveExtra(0xc0);
            } else {
                ExtraRadioReceiver* newReceiver = new ExtraRadioReceiver(baseReceiverData);
                spExtraList.pPtr->AddExtra(newReceiver);
                newReceiver->data.bActive = abActive;
                AddChange(0x80000000);
            }
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_SetReceiverActive

// @f4 0x14047d9f0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:966
namespace ns_TESObjectREFR_SetReceiverFrequency {

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    explicit BSExtraData(unsigned char aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};


namespace TESObjectACTIDefs
{
// src: PC_PDB_2019 (TESObjectACTIDefs::RadioReceiverData)
struct RadioReceiverData
{
    RadioReceiverData() : pSoundOutput(0), fFrequency(0.0f), fVolume(1.0f), bStartsActive(true), bNoSignalStatic(false) {}

    bool operator==(const RadioReceiverData& arOther) const
    {
        return pSoundOutput == arOther.pSoundOutput && fFrequency == arOther.fFrequency && fVolume == arOther.fVolume && bStartsActive == arOther.bStartsActive &&
               bNoSignalStatic == arOther.bNoSignalStatic;
    }

    BGSSoundOutput* pSoundOutput;
    float fFrequency;
    float fVolume;
    bool bStartsActive;
    bool bNoSignalStatic;
};
} // namespace TESObjectACTIDefs

// src: PC_PDB_2019 (ExtraRadioReceiver)
class ExtraRadioReceiver : public BSExtraData
{
public:
    explicit ExtraRadioReceiver(const TESObjectACTIDefs::RadioReceiverData& arData) : BSExtraData(0xc0), kData(arData) {}
    virtual ~ExtraRadioReceiver();

    TESObjectACTIDefs::RadioReceiverData kData;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    void* pPresence;
    void* pTail;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aucType);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};


// src: PC_PDB_2019 (TESObjectACTI)
class TESObjectACTI : public TESForm
{
public:
    void QReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;
    bool IsRadio() const { return static_cast<bool>((usActiFlags >> 4) & 1); }

    char pad020[0x120];
    unsigned short usActiFlags;
};

class TESObjectREFR;

namespace RadioManager
{
bool SetReceiverFrequency(BSPointerHandle<TESObjectREFR> ahReceiver, float afFrequency);
} // namespace RadioManager

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot028();
    virtual void Slot030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(unsigned int auiChangeFlags);

    bool SetReceiverFrequency(float afFrequency);
    BSPointerHandle<TESObjectREFR> GetHandle();

    char pad008[0xd8];
    TESForm* pObjectReference;
    char pad0E8[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14047d9f0
bool TESObjectREFR::SetReceiverFrequency(float afFreq)
{
    TESObjectACTIDefs::RadioReceiverData baseReceiverData;
    bool bHasBaseData = false;
    TESForm* pBase = pObjectReference;
    if (pBase && pBase->cFormType == 0x1b && static_cast<TESObjectACTI*>(pBase)->IsRadio())
    {
        static_cast<TESObjectACTI*>(pBase)->QReceiverData(baseReceiverData);
        bHasBaseData = true;
    }
    BSAutoWriteLock kLock(spExtraList->ExtraRWLock);
    ExtraRadioReceiver* pReceiver = static_cast<ExtraRadioReceiver*>(spExtraList->GetByType(0xc0));
    bool bResult;
    if (!bHasBaseData && !pReceiver)
    {
        bResult = false;
    }
    else
    {
        bResult = true;
        float fCurrent = pReceiver ? pReceiver->kData.fFrequency : baseReceiverData.fFrequency;
        if (fCurrent != afFreq)
        {
            RadioManager::SetReceiverFrequency(GetHandle(), afFreq);
            if (pReceiver)
            {
                pReceiver->kData.fFrequency = afFreq;
                if (bHasBaseData && pReceiver->kData == baseReceiverData)
                    spExtraList->RemoveExtra(0xc0);
            }
            else
            {
                pReceiver = new ExtraRadioReceiver(baseReceiverData);
                spExtraList->AddExtra(pReceiver);
                pReceiver->kData.fFrequency = afFreq;
                AddChange(0x80000000);
            }
        }
    }
    return bResult;
}
}   // namespace ns_TESObjectREFR_SetReceiverFrequency

// @f4 0x14047dcd0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1016
namespace ns_TESObjectREFR_SetReceiverVolume {

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    explicit BSExtraData(unsigned char aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};


namespace TESObjectACTIDefs
{
// src: PC_PDB_2019 (TESObjectACTIDefs::RadioReceiverData)
struct RadioReceiverData
{
    RadioReceiverData() : pSoundOutput(0), fFrequency(0.0f), fVolume(1.0f), bStartsActive(true), bNoSignalStatic(false) {}

    bool operator==(const RadioReceiverData& arOther) const
    {
        return pSoundOutput == arOther.pSoundOutput && fFrequency == arOther.fFrequency && fVolume == arOther.fVolume && bStartsActive == arOther.bStartsActive &&
               bNoSignalStatic == arOther.bNoSignalStatic;
    }

    BGSSoundOutput* pSoundOutput;
    float fFrequency;
    float fVolume;
    bool bStartsActive;
    bool bNoSignalStatic;
};
} // namespace TESObjectACTIDefs

// src: PC_PDB_2019 (ExtraRadioReceiver)
class ExtraRadioReceiver : public BSExtraData
{
public:
    explicit ExtraRadioReceiver(const TESObjectACTIDefs::RadioReceiverData& arData) : BSExtraData(0xc0), kData(arData) {}
    virtual ~ExtraRadioReceiver();

    TESObjectACTIDefs::RadioReceiverData kData;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    void* pPresence;
    void* pTail;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aucType);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};


// src: PC_PDB_2019 (TESObjectACTI)
class TESObjectACTI : public TESForm
{
public:
    void QReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;
    bool IsRadio() const { return static_cast<bool>((usActiFlags >> 4) & 1); }

    char pad020[0x120];
    unsigned short usActiFlags;
};

class TESObjectREFR;

namespace RadioManager
{
bool SetReceiverVolume(BSPointerHandle<TESObjectREFR> ahReceiver, float afVolume);
} // namespace RadioManager

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot028();
    virtual void Slot030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(unsigned int auiChangeFlags);

    bool SetReceiverVolume(float afVolume);
    BSPointerHandle<TESObjectREFR> GetHandle();

    char pad008[0xd8];
    TESForm* pObjectReference;
    char pad0E8[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14047dcd0
bool TESObjectREFR::SetReceiverVolume(float afVolume)
{
    TESObjectACTIDefs::RadioReceiverData baseReceiverData;
    bool bHasBaseData = false;
    TESForm* pBase = pObjectReference;
    if (pBase && pBase->cFormType == 0x1b && static_cast<TESObjectACTI*>(pBase)->IsRadio())
    {
        static_cast<TESObjectACTI*>(pBase)->QReceiverData(baseReceiverData);
        bHasBaseData = true;
    }
    BSAutoWriteLock kLock(spExtraList->ExtraRWLock);
    ExtraRadioReceiver* pReceiver = static_cast<ExtraRadioReceiver*>(spExtraList->GetByType(0xc0));
    bool bResult;
    if (!bHasBaseData && !pReceiver)
    {
        bResult = false;
    }
    else
    {
        bResult = true;
        float fCurrent = pReceiver ? pReceiver->kData.fVolume : baseReceiverData.fVolume;
        if (fCurrent != afVolume)
        {
            RadioManager::SetReceiverVolume(GetHandle(), afVolume);
            if (pReceiver)
            {
                pReceiver->kData.fVolume = afVolume;
                if (bHasBaseData && pReceiver->kData == baseReceiverData)
                    spExtraList->RemoveExtra(0xc0);
            }
            else
            {
                pReceiver = new ExtraRadioReceiver(baseReceiverData);
                spExtraList->AddExtra(pReceiver);
                pReceiver->kData.fVolume = afVolume;
                AddChange(0x80000000);
            }
        }
    }
    return bResult;
}
}   // namespace ns_TESObjectREFR_SetReceiverVolume

// @f4 0x1404824f0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:3046
namespace ns_TESObjectREFR_DetachFromParentRef3D {
// src: PC_PDB_2019 0x1404824f0



struct NiMatrixRow
{
    NiMatrixRow& operator=(const NiMatrixRow& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
    float x, y, z, w;
};
class NiMatrix3 { public: NiMatrixRow m_pEntry[3]; };
class NiTransform { public: NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };

class NiNode;
class NiAVObject : public NiRefObject
{
public:
    unsigned char pad10[0x18];
    NiNode* m_pkParent;          // 28
    NiTransform m_kLocal;        // 30
    unsigned char pad70[0x98];
    unsigned __int64 m_uFlags;   // 108
};

class NiNode : public NiAVObject
{
public:
    virtual void N002();
    virtual void N003();
    virtual void N004();
    virtual void N005();
    virtual void N006();
    virtual void N007();
    virtual void N008();
    virtual void N009();
    virtual void N010();
    virtual void N011();
    virtual void N012();
    virtual void N013();
    virtual void N014();
    virtual void N015();
    virtual void N016();
    virtual void N017();
    virtual void N018();
    virtual void N019();
    virtual void N020();
    virtual void N021();
    virtual void N022();
    virtual void N023();
    virtual void N024();
    virtual void N025();
    virtual void N026();
    virtual void N027();
    virtual void N028();
    virtual void N029();
    virtual void N030();
    virtual void N031();
    virtual void N032();
    virtual void N033();
    virtual void N034();
    virtual void N035();
    virtual void N036();
    virtual void N037();
    virtual void N038();
    virtual void N039();
    virtual void N040();
    virtual void N041();
    virtual void N042();
    virtual void N043();
    virtual void N044();
    virtual void N045();
    virtual void N046();
    virtual void N047();
    virtual void N048();
    virtual void N049();
    virtual void N050();
    virtual void N051();
    virtual void N052();
    virtual void N053();
    virtual void N054();
    virtual void N055();
    virtual void N056();
    virtual void N057();
    virtual void N058();
    virtual void N059();
    virtual void N060();
    virtual void DetachChild(NiAVObject* pkChild);  // 0x1e8
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* pkObject);
};

class TESObjectREFR;
class TESObjectCELL
{
public:
    void AttachReference3D(TESObjectREFR* pRef, bool a, bool b);
};
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* pCell, bool b);
};
extern TES* tes_2;
extern bool bUseAttachRefController_uValue_str;

class ExtraDataList
{
public:
    void GetAttachRef(NiPointer<TESObjectREFR>& rspRef) const;
};

struct LOADED_REF_DATA
{
    unsigned char pad00[0x20];
    unsigned short usFlags;  // 20
};

class TESForm
{
public:
    virtual void V000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V005();
    virtual void V006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void V050();
    virtual void V051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void V076();
    virtual void V077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void V112();
    virtual void V113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void V139();
    virtual NiAVObject* Get3D() const;  // 0x460
    unsigned char pad08[0x18];
};

class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void DetachFromParentRef3D();
    NiMatrix3& GetOrientation(NiMatrix3& kRot) const;
    float GetScale() const;
    void RegisterWithPrecomputedVisibility() const;

    unsigned char pad30[0x88];
    TESObjectCELL* pParentCell;      // b8
    NiPoint3 kAngle;                 // c0
    float padcc;
    NiPoint3 kLocation;              // d0
    unsigned char paddc[0x14];
    LOADED_REF_DATA* pLoadedData;    // f0
    BGSInventoryList* pInventoryList;            // f8
    ExtraDataList* pExtraList;       // 100
};

void RemoveAttachedRefController(TESObjectREFR& rRef);  // (anonymous)::RemoveAttachedRefController

void TESObjectREFR::DetachFromParentRef3D()
{
    if (bUseAttachRefController_uValue_str) {
        RemoveAttachedRefController(*this);
    } else {
        NiPointer<TESObjectREFR> spattach;
        pExtraList->GetAttachRef(spattach);
        NiPointer<NiAVObject> sp3D = Get3D();
        if (spattach && spattach->Get3D() && sp3D) {
            NiPointer<BSFadeNode> spFadeNode = BSFadeNode::FindParentFadeNode(spattach->Get3D());
            while (spFadeNode) {
                spFadeNode->m_uFlags &= ~0x40000000ull;
                spFadeNode = BSFadeNode::FindParentFadeNode(spFadeNode->m_pkParent);
            }
            NiPointer<NiNode> spParent = sp3D->m_pkParent;
            if (spParent) {
                spParent->DetachChild(sp3D);
            }
            NiMatrix3 rot;
            GetOrientation(rot);
            sp3D->m_kLocal.m_Rotate = rot;
            sp3D->m_kLocal.m_Translate = kLocation;
            sp3D->m_kLocal.m_fScale = fabsf(GetScale());
            if (pParentCell && tes_2->IsCellLoaded(pParentCell, false)) {
                pParentCell->AttachReference3D(this, false, false);
            }
            if (pLoadedData) {
                pLoadedData->usFlags &= ~0x2000;
            }
            RegisterWithPrecomputedVisibility();
        }
    }
}
}   // namespace ns_TESObjectREFR_DetachFromParentRef3D
