// Functions of shared/fileio/ModelLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include <stdint.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "SEX.h"
#include "NiAVObject.h"
#include "NiPoint3A.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "shared/BSStaticStringT.h"
#include "shared/IOTask.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/QueuedFile.h"
#include "TESFileContainer.h"
#include "types/BGSKeyword.h"
#include "Actor.h"
#include "types/NiNode.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSPrimitive.h"
#include "types/AttachDistant3DTask.h"
#include "types/ScrapHeap.h"
#include "types/BSThread.h"
#include "types/TESObjectCELL.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSTreeNode.h"
#include "types/BSLeafAnimNode.h"
#include "types/BSTreeManager.h"
#include "types/ExtraDataList.h"
#include "types/QueuedHead.h"
#include "types/BSFaceGenNiNode.h"
#include "types/TBO_InstanceData.h"

// @f4 0x1400e1500  shared/fileio/ModelLoader.cpp:600
namespace ns_QueuedReference_GetRequestedHandle3D {


struct ModelEntry
{
    unsigned char prefix[12];
    volatile unsigned int flags;
    unsigned char resourceData[16];
    NiPointer<NiNode> model;
};

struct ModelRequest
{
    ModelEntry* entry;
    unsigned char remaining[16];
    bool IsReady() const
    {
        if (!entry) return false;
        unsigned int state = entry->flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};

class QueuedModel
{
protected:
    unsigned char prefix[0x88];
    unsigned int capacity;
    union { ModelRequest* allocated; ModelRequest local[1]; } requests;
};

class QueuedReference : public QueuedModel
{
public:
    NiAVObject* GetRequestedHandle3D(unsigned int auiIndex) const;
};

// src: PC_PDB_2019 0x1400e1500
NiAVObject* QueuedReference::GetRequestedHandle3D(unsigned int auiIndex) const
{
    const ModelRequest& request = (capacity & 0x80000000 ? requests.local : requests.allocated)[auiIndex];
    return request.IsReady() ? request.entry->model : NiPointer<NiNode>();
}
}   // namespace ns_QueuedReference_GetRequestedHandle3D

// @f4 0x1400e15e0  shared/fileio/ModelLoader.cpp:867
namespace ns_QueuedReference_GetDescription {
int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);


class TESForm
{
public:
    virtual void vfunc00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vfunc05();
    virtual void vfunc06();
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
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;

    uint64_t m_unk08;
    uint32_t m_unk10;
    uint32_t m_iFormID;
    uint16_t m_unk18;
    uint8_t m_cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    uint64_t m_unk98;
    uint64_t m_unkA0;
    uint64_t m_unkA8;
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    uint64_t m_unkC0;
    uint64_t m_unkC8;
    uint64_t m_unkD0;
    uint64_t m_unkD8;
    TESForm* m_pObjectReference;
};

struct SmartPtr
{
    TESObjectREFR* m_pObject;

    SmartPtr(TESObjectREFR* apObject = 0)
        : m_pObject(apObject)
    {
    }

    ~SmartPtr()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    SmartPtr& operator=(TESObjectREFR* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            TESObjectREFR* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
};

struct HandleEntry
{
    uint32_t m_uiNextFreeEntry;
    uint32_t m_uiPad;
    BSHandleRefObject* m_pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

inline bool ResolveHandle(const unsigned int* apHandle, SmartPtr& arSmartPointer)
{
    uint32_t uiHandle = *apHandle;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1fffff;
        uint32_t uiAge = uiHandle & 0x3e00000;
        HandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointer = static_cast<TESObjectREFR*>(pEntry->m_pObject);
        uint32_t uiEntryMeta = pEntry->m_uiNextFreeEntry;
        if (((uiEntryMeta >> 26) & 1) == 0 ||
            (uiEntryMeta & 0x3e00000) != uiAge ||
            (static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) != uiIndex)
        {
            arSmartPointer = 0;
        }
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer.m_pObject != 0;
}

struct FormTypeInfo
{
    const char* pName;
    uint64_t unk08;
    uint64_t unk10;
};

extern FormTypeInfo formEnumString_0_pFormString[];

struct Block64
{
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
};

class QueuedReference
{
public:
    virtual bool GetDescription(char* apDescription, unsigned int auiBufferSize) const;

    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint32_t iRefCount;
    uint32_t eState;
    uint64_t unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    uint64_t unk300;
    unsigned int hRef;
};

// src: PC_PDB_2019 0x1400e15e0
bool QueuedReference::GetDescription(char* apDescription, unsigned int auiBufferSize) const
{
    if (eState != 6)
    {
        {
            unsigned int uiHandle = hRef;
            SmartPtr spref;
            ResolveHandle(&uiHandle, spref);
            if (spref.m_pObject)
            {
                const char* pTypeName = formEnumString_0_pFormString[spref.m_pObject->m_pObjectReference->m_cFormType].pName;
                uint32_t uiFormID = spref.m_pObject->m_iFormID;
                const char* pEditorID = spref.m_pObject->GetFormEditorID();
                FormatTextBuffer(apDescription, auiBufferSize, "Queued ref '%s' (%08X) of type %s", pEditorID, uiFormID, pTypeName);
            }
            else
            {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_QueuedReference_GetDescription

// @f4 0x1400e16d0  shared/fileio/ModelLoader.cpp:696
namespace ns_QueuedReference_BackgroundClone {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    long uiRefCount;
};

// The low 10 bits of the count are references, the rest are handle data.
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




struct OBJ_REFR
{
    NiPoint3A Angle;      // guess: name
    NiPoint3A Location;   // guess: name
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();
    // Unused placeholder slots: they only keep the later slots at their real offsets.
    virtual void UnknownVirtual008(); virtual void UnknownVirtual010(); virtual void UnknownVirtual018(); virtual void UnknownVirtual020();
    virtual void UnknownVirtual028(); virtual void UnknownVirtual030(); virtual void UnknownVirtual038(); virtual void UnknownVirtual040();
    virtual void UnknownVirtual048(); virtual void UnknownVirtual050(); virtual void UnknownVirtual058(); virtual void UnknownVirtual060();
    virtual void UnknownVirtual068(); virtual void UnknownVirtual070(); virtual void UnknownVirtual078(); virtual void UnknownVirtual080();
    virtual void UnknownVirtual088(); virtual void UnknownVirtual090(); virtual void UnknownVirtual098(); virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8(); virtual void UnknownVirtual0B0(); virtual void UnknownVirtual0B8(); virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(); virtual void UnknownVirtual0D0(); virtual void UnknownVirtual0D8(); virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8(); virtual void UnknownVirtual0F0(); virtual void UnknownVirtual0F8(); virtual void UnknownVirtual100();
    virtual void UnknownVirtual108(); virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
    virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138(); virtual void UnknownVirtual140();
    virtual void UnknownVirtual148(); virtual void UnknownVirtual150(); virtual void UnknownVirtual158(); virtual void UnknownVirtual160();
    virtual void UnknownVirtual168(); virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
    virtual void UnknownVirtual188(); virtual void UnknownVirtual190(); virtual void UnknownVirtual198(); virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8(); virtual void UnknownVirtual1B0(); virtual void UnknownVirtual1B8(); virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8(); virtual void UnknownVirtual1D0(); virtual void UnknownVirtual1D8(); virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(); virtual void UnknownVirtual1F0(); virtual void UnknownVirtual1F8(); virtual void UnknownVirtual200();
    virtual void UnknownVirtual208(); virtual void UnknownVirtual210(); virtual void UnknownVirtual218(); virtual void UnknownVirtual220();
    virtual void UnknownVirtual228(); virtual void UnknownVirtual230(); virtual void UnknownVirtual238(); virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }




class TESObjectCELL;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
public:
    // Unused placeholder slots: they only keep the later slots at their real offsets.
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260(); virtual void UnknownVirtual268();
    virtual void UnknownVirtual270(); virtual void UnknownVirtual278(); virtual void UnknownVirtual280(); virtual void UnknownVirtual288();
    virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0(); virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0(); virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8(); virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0(); virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320(); virtual void UnknownVirtual328();
    virtual void UnknownVirtual330(); virtual void UnknownVirtual338(); virtual void UnknownVirtual340(); virtual void UnknownVirtual348();
    virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380(); virtual void UnknownVirtual388();
    virtual void UnknownVirtual390(); virtual void UnknownVirtual398(); virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0(); virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0(); virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0(); virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8(); virtual void UnknownVirtual400(); virtual void UnknownVirtual408();
    virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420();
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);   // guess: parameter name
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);   // guess: parameter names
    virtual bool ShouldBackgroundClone() const;
    virtual void UnknownVirtual450();   // unused placeholder
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // guess: parameter name

    bool GetEditorDead() const;

    // +0x60: the actor value event source base (not used here)
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class TESObjectCELL
{
public:
    static bool CheckRefWants3D(const TESObjectCELL* apCell, const TESObjectREFR* apRef);   // guess: parameter names
};

class TES
{
public:
    bool CanAttach3D(TESObjectREFR* apRef);   // guess: parameter name
};

extern TES* tes_2;   // the TES singleton

class NiTexture
{
public:
    static void SetLoadLevel(unsigned int auiLevel);   // guess: parameter name
};

class bhkNPCollisionObject
{
public:
    static void ResetSim(NiAVObject* apObject, bool abUnknown);   // guess: parameter names
};

unsigned int GetDesiredDegradeLevel(const NiPoint3& arPosition, float afUnknown);   // guess: parameter names

extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;   // the thread's texture load level

class ModelLoader
{
public:
    // Sets the thread's texture load level and returns the previous one.
    unsigned int SetTextureLoadLevel(unsigned int auiLevel)
    {
        unsigned int uiOldLevel = ModelLoader_uiTextureLoadLevel;
        ModelLoader_uiTextureLoadLevel = auiLevel;
        return uiOldLevel;
    }
};

extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;   // ModelLoader::pinstanceS

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};




enum IO_TASK_PRIORITY
{
};

enum BS_TASK_STATE
{
};


class QueuedChildren;

class QueuedFile : public IOTask
{
public:
    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile unsigned int uiState;
};

// Shared base of the queued resource collections (the template level between is left out); its fields are not used here.
class BSQueuedResourceCollectionBase : public QueuedFile
{
public:
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
};

namespace BShkbHkxDB
{
    // 224 bytes (pdb).
    class QueuedHandles : public BSQueuedResourceCollectionBase
    {
    public:
        void* pArg;
        void* pCallback;
    };
}

class IAnimationGraphManagerLoadingTask : public BShkbHkxDB::QueuedHandles
{
public:
    virtual ~IAnimationGraphManagerLoadingTask();

    BSStaticStringT<260> ProjectA[2];   // guess: name; the constructor copies up to two project paths here
    uint32_t uiProjectCount;            // guess: name
};

namespace AnimationSystemUtils
{
    class QueuedReferenceAnimationTask : public IAnimationGraphManagerLoadingTask
    {
    public:
        QueuedReferenceAnimationTask(const NiPointer<TESObjectREFR>& aspReference, const BSStaticStringT<260>* apProjects,
                                     unsigned int auiProjectCount, IO_TASK_PRIORITY aePriority);

        NiPointer<TESObjectREFR> spReference;   // guess: name
    };
}

class QueuedModel : public BSQueuedResourceCollectionBase
{
public:
    virtual ~QueuedModel();
    // Unused placeholder slots: they only keep BackgroundClone at its real offset.
    virtual void UnknownVirtual008(); virtual void UnknownVirtual010(); virtual void UnknownVirtual018(); virtual void UnknownVirtual020();
    virtual void UnknownVirtual028(); virtual void UnknownVirtual030(); virtual void UnknownVirtual038(); virtual void UnknownVirtual040();
    virtual void UnknownVirtual048(); virtual void UnknownVirtual050(); virtual void UnknownVirtual058(); virtual void UnknownVirtual060();
    virtual void UnknownVirtual068(); virtual void UnknownVirtual070(); virtual void UnknownVirtual078(); virtual void UnknownVirtual080();
    virtual void UnknownVirtual088(); virtual void UnknownVirtual090(); virtual void UnknownVirtual098(); virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8(); virtual void UnknownVirtual0B0(); virtual void UnknownVirtual0B8(); virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(); virtual void UnknownVirtual0D0();

protected:
    virtual bool BackgroundClone() = 0;

public:
    uint64_t uiUnknownD0;   // meaning unknown
};

class QueuedReference : public QueuedModel
{
public:
    virtual ~QueuedReference();

protected:
    virtual bool BackgroundClone();

private:
    bool CreateAnimationGraph(const NiPointer<TESObjectREFR>& aspHolder);

    BSStaticStringT<260> ProjectToLoadA[2];
    BSPointerHandle<TESObjectREFR> hRef;
    NiPointer<NiAVObject> spCloned3D;
};

// src: PC_PDB_2019 0x1400e16d0
bool QueuedReference::BackgroundClone()
{
    AutoMemContext kMemContext(eContext, false, 0, 0);
    bool bCloned = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(hRef), spref);
    if (spref && spref->ShouldBackgroundClone()) {
        TESObjectCELL* pCell = spref->pParentCell;
        if (TESObjectCELL::CheckRefWants3D(pCell, spref)) {
            // The game calls TESObjectREFR's own Get3D here, not through the vtable.
            if (tes_2->CanAttach3D(spref) && !spref->TESObjectREFR::Get3D()) {
                bool bQueueAnimations = CreateAnimationGraph(spref);
                unsigned int uiLevel = GetDesiredDegradeLevel(spref->data.Location, 0.0f);
                unsigned int uiOldLevel = BSTSingletonSDMBase_pinstanceS_ModelLoader->SetTextureLoadLevel(uiLevel);
                NiTexture::SetLoadLevel(uiLevel);
                spCloned3D = spref->Load3D(true);
                NiTexture::SetLoadLevel(uiOldLevel);
                BSTSingletonSDMBase_pinstanceS_ModelLoader->SetTextureLoadLevel(uiOldLevel);
                if (spCloned3D) {
                    if (spref->GetEditorDead())
                        bhkNPCollisionObject::ResetSim(spCloned3D, true);
                    // guess: Load3D hands back its own reference; drop it, the member keeps one.
                    spCloned3D->DecRefCount();
                } else if (bQueueAnimations) {
                    AnimationSystemUtils::QueuedReferenceAnimationTask animloaderTask(spref, ProjectToLoadA, 2,
                                                                                      static_cast<IO_TASK_PRIORITY>(3));
                }
            }
            bCloned = true;
        }
    }
    return bCloned;
}
}   // namespace ns_QueuedReference_BackgroundClone

// @f4 0x1400e1950  shared/fileio/ModelLoader.cpp:496
namespace ns_QueuedReference_DoRequestHandles {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    long uiRefCount;
};

// The low 10 bits of the count are references, the rest are handle data.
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

class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

struct OBJ_REFR
{
    NiPoint3A ptUnknown00;   // meaning unknown
    NiPoint3A ptPosition;    // guess: name; passed as the position to GetDesiredDegradeLevel
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();
    // Unused placeholder slots: they only keep the later slots at their real offsets.
    virtual void UnknownVirtual008(); virtual void UnknownVirtual010(); virtual void UnknownVirtual018(); virtual void UnknownVirtual020();
    virtual void UnknownVirtual028(); virtual void UnknownVirtual030(); virtual void UnknownVirtual038(); virtual void UnknownVirtual040();
    virtual void UnknownVirtual048(); virtual void UnknownVirtual050(); virtual void UnknownVirtual058(); virtual void UnknownVirtual060();
    virtual void UnknownVirtual068(); virtual void UnknownVirtual070(); virtual void UnknownVirtual078(); virtual void UnknownVirtual080();
    virtual void UnknownVirtual088(); virtual void UnknownVirtual090(); virtual void UnknownVirtual098(); virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8(); virtual void UnknownVirtual0B0(); virtual void UnknownVirtual0B8(); virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(); virtual void UnknownVirtual0D0(); virtual void UnknownVirtual0D8(); virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8(); virtual void UnknownVirtual0F0(); virtual void UnknownVirtual0F8(); virtual void UnknownVirtual100();
    virtual void UnknownVirtual108(); virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
    virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138(); virtual void UnknownVirtual140();
    virtual void UnknownVirtual148(); virtual void UnknownVirtual150(); virtual void UnknownVirtual158(); virtual void UnknownVirtual160();
    virtual void UnknownVirtual168(); virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
    virtual void UnknownVirtual188(); virtual void UnknownVirtual190(); virtual void UnknownVirtual198(); virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8(); virtual void UnknownVirtual1B0(); virtual void UnknownVirtual1B8(); virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8(); virtual void UnknownVirtual1D0(); virtual void UnknownVirtual1D8(); virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(); virtual void UnknownVirtual1F0(); virtual void UnknownVirtual1F8(); virtual void UnknownVirtual200();
    virtual void UnknownVirtual208(); virtual void UnknownVirtual210(); virtual void UnknownVirtual218(); virtual void UnknownVirtual220();
    virtual void UnknownVirtual228(); virtual void UnknownVirtual230(); virtual void UnknownVirtual238(); virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }




class TESObjectCELL;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
public:
    // Unused placeholder slots: they only keep the later slots at their real offsets.
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260(); virtual void UnknownVirtual268();
    virtual void UnknownVirtual270(); virtual void UnknownVirtual278(); virtual void UnknownVirtual280(); virtual void UnknownVirtual288();
    virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0(); virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0(); virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8(); virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0(); virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320(); virtual void UnknownVirtual328();
    virtual void UnknownVirtual330(); virtual void UnknownVirtual338(); virtual void UnknownVirtual340(); virtual void UnknownVirtual348();
    virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380(); virtual void UnknownVirtual388();
    virtual void UnknownVirtual390(); virtual void UnknownVirtual398(); virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0(); virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0(); virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0(); virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8(); virtual void UnknownVirtual400(); virtual void UnknownVirtual408();
    virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420();
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);   // guess: parameter name
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);   // guess: parameter names
    virtual bool ShouldBackgroundClone() const;
    virtual void UnknownVirtual450();   // unused placeholder
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // guess: parameter name

    bool GetVisibleDistant() const;

    // +0x60: the actor value event source base (not used here)
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};


unsigned int GetDesiredDegradeLevel(const NiPoint3& arPosition, float afUnknown);   // guess: parameter names

extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;   // the thread's texture load level

class ModelLoader
{
public:
    // Sets the thread's texture load level and returns the previous one.
    unsigned int SetTextureLoadLevel(unsigned int auiLevel)
    {
        unsigned int uiOldLevel = ModelLoader_uiTextureLoadLevel;
        ModelLoader_uiTextureLoadLevel = auiLevel;
        return uiOldLevel;
    }
};

extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;   // ModelLoader::pinstanceS

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};




class BSStringPool
{
public:
    struct Entry;
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* GetData() const
    {
        return (uiCapacity & 0x80000000u) ? &kData : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->GetData())[auiIndex]; }
};

namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;   // guess: name
        uint32_t uiExt;    // guess: name
        uint32_t uiDir;    // guess: name
    };

    class Stream;

    template <class T>
    class BSTAtomicValue
    {
    public:
        T value;
    };

    struct EntryBase
    {
        ID NameID;
        // Bits 28-30 hold the load state of the entry.
        BSTAtomicValue<unsigned int volatile> Ctrl;
        Stream* pStream;   // a BSTSmartPointer<Stream> in the pdb; not used here
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    public:
        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<typename Traits::StorageType, typename EntryDBTraits<Traits, EntryDB>::CArgs> EntryType;
    };

    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        EntryT* pEntry;
    };
}

namespace BSModelDB
{
    struct DBTraits
    {
        typedef NiPointer<NiNode> StorageType;
    };
}

enum BS_TASK_STATE
{
};

class IOTask
{
public:
    virtual ~IOTask();
    // Unused placeholder slots: they only keep the later slots at their real offsets.
    virtual void UnknownVirtual008(); virtual void UnknownVirtual010(); virtual void UnknownVirtual018(); virtual void UnknownVirtual020();
    virtual void UnknownVirtual028(); virtual void UnknownVirtual030(); virtual void UnknownVirtual038(); virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    bool bPausable;   // const in the pdb
};

class QueuedChildren;

class QueuedFile : public IOTask
{
public:
    // Unused placeholder slots.
    virtual void UnknownVirtual050(); virtual void UnknownVirtual058(); virtual void UnknownVirtual060();

    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile unsigned int uiState;
};

// Shared base of the queued resource collections; its fields are not used here.
class BSQueuedResourceCollectionBase : public QueuedFile
{
protected:
    // Unused placeholder slots, except DoRequestHandles.
    virtual void UnknownVirtual068(); virtual void UnknownVirtual070();
    virtual void DoRequestHandles();
    virtual void UnknownVirtual080(); virtual void UnknownVirtual088(); virtual void UnknownVirtual090(); virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();

public:
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
};

template <class DB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    // Unused placeholder slot.
    virtual void UnknownVirtual0A8();

    struct HandleEntry
    {
        BSResource::RHandleType<typename DB::EntryType, DB> Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };

    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<sizeof(HandleEntry) * N> > HandleA;   // guess: name
    uint64_t uiUnknownC8;   // meaning unknown
};

class QueuedModel : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>
{
protected:
    virtual void QueueModels() = 0;
    virtual void DoAttach() = 0;

public:
    unsigned int uiModelHandleIndex;   // guess: name; the HandleA index of the main model, -1 when none
};

class QueuedReference : public QueuedModel
{
public:
    virtual void UseDistant3D();

protected:
    virtual void DoRequestHandles();

private:
    bool PopulateProjectToLoadArray(const TESObjectREFR& arRef, const NiAVObject* apObject);   // guess: parameter names

    BSStaticStringT<260> ProjectToLoadA[2];
    BSPointerHandle<TESObjectREFR> hRef;
    NiPointer<NiAVObject> spCloned3D;
};

// src: PC_PDB_2019 0x1400e1950
void QueuedReference::DoRequestHandles()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(hRef), spref);
    if (spref) {
        unsigned int uiOldLevel = ModelLoader_uiTextureLoadLevel;
        BSTSingletonSDMBase_pinstanceS_ModelLoader->SetTextureLoadLevel(GetDesiredDegradeLevel(spref->data.ptPosition, 0.0f));
        AutoMemContext kMemContext(eContext, false, 0, 0);
        if (spref->GetVisibleDistant() && !spref->Get3D())
            UseDistant3D();
        QueueModels();
        if (uiModelHandleIndex != -1) {
            const HandleEntry& rEntry = HandleA[uiModelHandleIndex];
            if (rEntry.Handle.pEntry) {
                unsigned int uiState = rEntry.Handle.pEntry->Ctrl.value & 0x70000000;
                if (uiState == 0x30000000 || uiState == 0x40000000)
                    PopulateProjectToLoadArray(*spref, rEntry.Handle.pEntry->Data);
            }
        }
        BSTSingletonSDMBase_pinstanceS_ModelLoader->SetTextureLoadLevel(uiOldLevel);
    }
}
}   // namespace ns_QueuedReference_DoRequestHandles

// @f4 0x1400e20c0  shared/fileio/ModelLoader.cpp:764
namespace ns_QueuedReference_DoAttach3D {
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (((uint32_t)_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t GetHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }
};

class TESObjectCELL;
class TESObjectREFR;
class TESBoundObject;
class TESWorldSpace;
class QueuedReference;

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x8];
    uint32_t uiFormFlags;      // 10
    char pad14[0x4];
    uint8_t cInGameFormFlags;  // 18
    char pad19[0x7];
    bool IsDeleted() const { return (uiFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (uiFormFlags >> 11) & 1; }
    bool HasChildRefs() const { uint8_t f = cInGameFormFlags >> 2; return (f & 1) && (f & 1); }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;     // b8
    char padc0[0x10];
    float kLocation[3];             // d0
    char paddc[4];
    TESBoundObject* pObjectReference; // e0
    char pade8[0x10a - 0xe8];
    uint8_t cLoadState;             // 10a

    bool GetVisibleDistant() const;
    bool Is3DCritical() const;
    void PostAttach(bool abQueuedAnimations);
    void AttachToParentRef3D();
    void AttachAllChildRef3D();
};

struct SmartPtr {
    SmartPtr() : pObject(0) {}
    ~SmartPtr()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    SmartPtr& operator=(TESObjectREFR* apObject)
    {
        if (pObject != apObject) {
            TESObjectREFR* pold = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    TESObjectREFR* operator->() const { return pObject; }
    operator TESObjectREFR*() const { return pObject; }
    TESObjectREFR* pObject;
};

struct BSHandleEntry {
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

inline bool ResolveHandle(const unsigned int* apHandle, SmartPtr& arSmartPointer)
{
    const uint32_t uiHandle = *apHandle;
    if (uiHandle) {
        const uint32_t uiIndex = uiHandle & 0x1fffff;
        const uint32_t uiAge = uiHandle & 0x3e00000;
        BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointer = static_cast<TESObjectREFR*>(rEntry.pPointer);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
            || arSmartPointer->GetHandleIndex() != uiIndex) {
            arSmartPointer = 0;
        }
    }
    else {
        arSmartPointer = 0;
    }
    return arSmartPointer.pObject != 0;
}

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) { this->uiHandle = arOther.uiHandle; }
};

class TESObjectCELL {
public:
    void LoadedVisibleDistantRef(TESObjectREFR* apRef);
    void DecQueuedRefCount();
    void DecCriticalQueuedRefCount();
    void DecQueuedDistantRefCount(TESObjectREFR* apRef);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
    TESWorldSpace* GetWorldSpace() const;
    void AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, QueuedReference* apQueued, bool abA, NiAVObject* apB);
};
extern TES* tes_2;

class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR* apRef);
    static bool ShouldAttachLargeRef(TESObjectREFR* apRef);
};

class IOManager {
public:
    void AddPostProcessTask(IOTask* apTask);
};
extern IOManager* pIOManager_2;

class ModelLoader {
public:
    class BoundObjectInfo {
    public:
        BoundObjectInfo(TESBoundObject* apObject, TESObjectREFR* apRef, bool abFlag);
        char data[0x18];
    };
    void RemoveReferenceFromMap(BSPointerHandle<TESObjectREFR> ahRef);
    void LoadAddonNodes(TESObjectREFR* apRef, NiNode* apNode);
};
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;

uint32_t GetDesiredDegradeLevel(const NiPoint3& arPos, float afDist);

struct ModelEntry {
    char pad00[0xc];
    volatile uint32_t uiState;     // 0c
    bool IsReady() const { uint32_t t = uiState & 0x70000000; return t == 0x30000000 || t == 0x40000000; }
    char pad10[0x10];
    NiNode* pNode;        // 20
};

struct ModelHandle {
    ModelEntry* pEntry;
    char pad08[0x10];
};

class QueuedReference {
protected:
    void DoAttach3D();

public:

    char pad00[0xf];
    uint8_t cPriority;            // 0f
    char pad10[0x30];
    uint32_t uiMemContext;        // 40
    char pad44[0x44];
    int32_t iModelsCapacity;      // 88
    char pad8c[4];
    union {
        ModelHandle* pModelsHeap; // 90
        char cModelsLocal[0x30];
    };
    uint32_t uiModelsSize;        // c0
    char padc4[0xc];
    uint32_t uiModelIndex;        // d0
    char padd4[0x308 - 0xd4];
    BSPointerHandle<TESObjectREFR> hRef; // 308
    char pad30c[0x324 - 0x30c];
    bool bQueuedAnimations;       // 324
};

// src: PC_PDB_2019 0x1400e20c0
void QueuedReference::DoAttach3D()
{
    MemoryContextScope scope(uiMemContext);
    SmartPtr spref;
    uint32_t handle = hRef.uiHandle;
    ResolveHandle(&handle, spref);
    if (spref) {
        uint32_t prio = cPriority;
        if (!(*(bool (**)(TESObjectREFR*, uint32_t*))(*(int64_t*)spref.pObject + 0x450))(spref, &prio)) {
            pIOManager_2->AddPostProcessTask((IOTask*)this);
        }
        else {
            uint8_t& state = spref->cLoadState;
            if (state == 1 && !spref->IsDisabled() && !spref->IsDeleted()) {
                TESObjectCELL*& pcell = spref->pParentCell;
                if (tes_2->IsCellLoaded(pcell, false)) {
                    uint32_t idx = uiModelIndex;
                    if (idx != 0xffffffff && uiModelsSize != 0) {
                        ModelHandle* models = (iModelsCapacity & 0x80000000) ? (ModelHandle*)cModelsLocal : pModelsHeap;
                        if (models[idx].pEntry != 0 && models[idx].pEntry->IsReady() && models[idx].pEntry->pNode != 0) {
                            uint32_t saved = ModelLoader_uiTextureLoadLevel;
                            ModelLoader_uiTextureLoadLevel = GetDesiredDegradeLevel(*(const NiPoint3*)spref->kLocation, 0.0f);
                            ModelLoader::BoundObjectInfo info(spref->pObjectReference, spref, false);
                            BSTSingletonSDMBase_pinstanceS_ModelLoader->LoadAddonNodes(spref, models[idx].pEntry->pNode);
                            ModelLoader_uiTextureLoadLevel = saved;
                        }
                    }
                    if ((*(int64_t (**)(TESObjectREFR*))(*(int64_t*)spref.pObject + 0x460))(spref) != 0 && BGSLargeRefData::IsLargeRef(spref) && BGSLargeRefData::ShouldAttachLargeRef(spref)) {
                        int64_t* p3d = (int64_t*)(*(uint64_t (**)(TESObjectREFR*))(*(int64_t*)spref.pObject + 0x460))(spref);
                        (*(void (**)(int64_t*, uint64_t))(*p3d + 0x168))(p3d, 0);
                    }
                    tes_2->AttachModel(spref, pcell, this, false, 0);
                    spref->PostAttach(bQueuedAnimations);
                }
                if (pcell != 0) {
                    pcell->DecQueuedRefCount();
                    if (spref->Is3DCritical())
                        pcell->DecCriticalQueuedRefCount();
                    if (spref->GetVisibleDistant())
                        pcell->DecQueuedDistantRefCount(spref);
                }
                if ((*(int64_t (**)(TESObjectREFR*))(*(int64_t*)spref.pObject + 0x460))(spref) != 0 && spref->GetVisibleDistant() && tes_2->GetWorldSpace() != 0 && pcell != 0) {
                    pcell->LoadedVisibleDistantRef(spref);
                }
                if (spref->HasChildRefs()) {
                    spref->AttachToParentRef3D();
                    spref->AttachAllChildRef3D();
                }
                state = 2;
                BSTSingletonSDMBase_pinstanceS_ModelLoader->RemoveReferenceFromMap(hRef);
            }
            else {
                (*(void (**)(QueuedReference*))(*(int64_t*)this + 0x68))(this);
            }
        }
    }
}
}   // namespace ns_QueuedReference_DoAttach3D

// @f4 0x1400e2410  shared/fileio/ModelLoader.cpp:884
namespace ns_QueuedReference_DoTaskFinishedWork {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual NiAVObject *Get3D() const;
  bool IsMarker() const;
  TESObjectCELL *GetParentCell() const { return parentCell; }
  ExtraDataList *GetExtraList() const { return pExtraList; }
  char pad30[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char padc0[0xe0 - 0xc0];
  TESForm *pObjectReference;
  char pade8[0x100 - 0xe8];
  ExtraDataList *pExtraList;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}


class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
  bool CanAttach3D(TESObjectREFR *apRef);
};
extern TES *tes_2;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;

class IOTask {
public:
  virtual ~IOTask();
};

class IOManager {
public:
  struct ProcessQueue {
    void Push(IOTask *apTask);
  };
  void AddPostProcessTask(IOTask *apTask);
};
extern IOManager *pIOManager_2;

class BSTaskThread;
extern void BSTaskThread_SignalTask(BSTaskThread *self);

class BSTaskThread {
public:
  virtual ~BSTaskThread();
  char taskData[0x100 - 8];
  void SignalTask() { BSTaskThread_SignalTask(this); }
};

class BackgroundProcessThread : public BSTaskThread {
public:
  IOManager::ProcessQueue ProcessTaskQueue;
};

class ModelLoader {
public:
  char pad0[0x1300];
  BackgroundProcessThread *pBackgroundProcessThread;
};
extern ModelLoader *BSTSingletonSDMBase_pinstanceS_ModelLoader;

class QueuedFile : public IOTask {
public:
  char fileData[0x88 - 8];
};

class QueuedModel : public QueuedFile {
public:
  struct ModelEntry {
    void *pModel;
    char data[16];
  };
  unsigned int uiModelCapacity;
  union {
    ModelEntry *pModels;
    ModelEntry ModelsLocal[2];
  };
  unsigned int uiModelCount;
  char pad0c4[0xd0 - 0xc4];
  unsigned int uiBaseModelIndex;
  const ModelEntry *GetModels() const { return uiModelCapacity & 0x80000000 ? ModelsLocal : pModels; }
};


class QueuedReference : public QueuedModel {
public:
  char ProjectToLoadA[560];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
  NiPointer<NiAVObject> spCloned3D;
  AttachDistant3DTask* spAttachDistant3DTask;
  unsigned int WaitCount;
  bool bQueuedAnimations;
  bool bQueuedSwapTextures;

private:
  bool CreateAnimationGraph(const NiPointer<TESObjectREFR> &aspHolder);
  static void DoTaskFinishedWork(void *apThis);
};

// src: PC_PDB_2019 0x1400e2410
void QueuedReference::DoTaskFinishedWork(void *apThis) {
  QueuedReference *pThis = static_cast<QueuedReference *>(apThis);
  if (pThis && !_InterlockedDecrement(reinterpret_cast<long *>(&pThis->WaitCount))) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pThis->hRef, spref);
    if (spref && tes_2->IsCellLoaded(spref->GetParentCell(), false)) {
      if (((pThis->uiBaseModelIndex != 0xffffffff && pThis->GetModels()[pThis->uiBaseModelIndex].pModel) ||
           spref->IsMarker() || spref->GetExtraList()->GetPrimitive() || spref->pObjectReference->cFormType == 0x25 ||
           spref->pObjectReference->cFormType == 0x35) &&
          spref != TESObjectREFR_pPlayerRefr && tes_2->CanAttach3D(spref) && !spref->TESObjectREFR::Get3D()) {
        BackgroundProcessThread *pThread = BSTSingletonSDMBase_pinstanceS_ModelLoader->pBackgroundProcessThread;
        pThread->ProcessTaskQueue.Push(pThis);
        pThread->SignalTask();
      } else {
        pThis->CreateAnimationGraph(spref);
        pIOManager_2->AddPostProcessTask(pThis);
      }
    }
  }
}
}   // namespace ns_QueuedReference_DoTaskFinishedWork

// @f4 0x1400e2830  shared/fileio/ModelLoader.cpp:930
namespace ns_QueuedReference_PopulateProjectToLoadArray {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable.
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned) throw();

template <class CharT, unsigned N, class Pol>
class BSStringT {
public:
    CharT Buffer[N];
    CharT *pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    ~BSStringT() {
        if (pString)
            pString = 0;
    }
    bool Set(const CharT *apString, size_t auiMaxLen) throw();
    const CharT *c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const { return sLen == 0xffff ? (uint32_t)strlen(pString) : sLen; }
};
template <unsigned N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
};

class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void *data;
    unsigned capacity;
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate() throw();
};
struct ScrapFunctor {
    const void *const *vtable;
    BSScrapArrayAllocator *allocator;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() throw() { BSTArrayBase_ctor(this); }
    ~BSScrapArray() throw() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void DestructItems(uint32_t auiStart, uint32_t auiCount) throw() {
        T *first = static_cast<T *>(data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
            first[i].~T();
    }
    void reserve(uint32_t auiCount) throw() {
        ScrapFunctor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
        BSTArrayBase_InitialReserve(this, &functor, auiCount, sizeof(T));
    }
    T &operator[](uint32_t i) { return static_cast<T *>(data)[i]; }
};

class TESObjectREFRBase {
public:
    virtual void Slot1();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot6();
    virtual void Slot7();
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
    virtual void Slot51();
    virtual void Slot52();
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
    virtual void Slot77();
    virtual void Slot78();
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
    virtual void Slot113();
    virtual void Slot114();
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
    virtual void Slot140();
    virtual void Slot141();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual bool GetProjectsToLoad(const NiAVObject *ap3D, BSScrapArray<BSStaticStringT<260> > &arProjects) const;
    char pad08[0x48 - 8];
};
class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder {
};

class QueuedReference {
public:
    char pad000[0xd8];
    BSStaticStringT<260> ProjectToLoadA[2];

private:
    bool PopulateProjectToLoadArray(const TESObjectREFR &arRefr, const NiAVObject *ap3D);
};

// src: PC_PDB_2019 0x1400e2830
bool QueuedReference::PopulateProjectToLoadArray(const TESObjectREFR &arRefr, const NiAVObject *ap3D) {
    bool bResult = ProjectToLoadA[0].GetLength() != 0;
    if (!bResult && !arRefr.HasAnimationGraphManager()) {
        BSScrapArray<BSStaticStringT<260> > projectA;
        projectA.reserve(2);
        bResult = arRefr.GetProjectsToLoad(ap3D, projectA);
        uint32_t uiCount = projectA.size < 2 ? projectA.size : 2;
        for (uint32_t i = 0; i < uiCount; ++i)
            ProjectToLoadA[i].Set(projectA[i].c_str(), 0);
    }
    return bResult;
}
}   // namespace ns_QueuedReference_PopulateProjectToLoadArray

// @f4 0x1400e30a0  shared/fileio/ModelLoader.cpp:998
namespace ns_QueuedReference_CreateAnimationGraph {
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

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};


template <class T, int N, class Policy>
class BSStringT
{
public:
    size_t QLength() const { return (sLen == 0xFFFF) ? static_cast<uint32_t>(strlen(pString)) : sLen; }

private:
    // Names inferred from the fixed-capacity storage and its length fields.
    T cBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};



class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // guess: name
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();
    void LoadBipedAnimationGraphs();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            this->~BipedAnim();
            MemoryManager::GetSingleton().Deallocate(this, false);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRefCount();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESFileArray;
class TESFileContainer
{
public:
    TESFileArray* pFiles;   // meaning unknown
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }


class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    // Unused placeholder slots: they only place GetBiped at its real vtable offset.
    virtual void UnknownVirtual008(); virtual void UnknownVirtual010(); virtual void UnknownVirtual018(); virtual void UnknownVirtual020();
    virtual void UnknownVirtual028(); virtual void UnknownVirtual030(); virtual void UnknownVirtual038(); virtual void UnknownVirtual040();
    virtual void UnknownVirtual048(); virtual void UnknownVirtual050(); virtual void UnknownVirtual058(); virtual void UnknownVirtual060();
    virtual void UnknownVirtual068(); virtual void UnknownVirtual070(); virtual void UnknownVirtual078(); virtual void UnknownVirtual080();
    virtual void UnknownVirtual088(); virtual void UnknownVirtual090(); virtual void UnknownVirtual098(); virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8(); virtual void UnknownVirtual0B0(); virtual void UnknownVirtual0B8(); virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(); virtual void UnknownVirtual0D0(); virtual void UnknownVirtual0D8(); virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8(); virtual void UnknownVirtual0F0(); virtual void UnknownVirtual0F8(); virtual void UnknownVirtual100();
    virtual void UnknownVirtual108(); virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
    virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138(); virtual void UnknownVirtual140();
    virtual void UnknownVirtual148(); virtual void UnknownVirtual150(); virtual void UnknownVirtual158(); virtual void UnknownVirtual160();
    virtual void UnknownVirtual168(); virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
    virtual void UnknownVirtual188(); virtual void UnknownVirtual190(); virtual void UnknownVirtual198(); virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8(); virtual void UnknownVirtual1B0(); virtual void UnknownVirtual1B8(); virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8(); virtual void UnknownVirtual1D0(); virtual void UnknownVirtual1D8(); virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(); virtual void UnknownVirtual1F0(); virtual void UnknownVirtual1F8(); virtual void UnknownVirtual200();
    virtual void UnknownVirtual208(); virtual void UnknownVirtual210(); virtual void UnknownVirtual218(); virtual void UnknownVirtual220();
    virtual void UnknownVirtual228(); virtual void UnknownVirtual230(); virtual void UnknownVirtual238(); virtual void UnknownVirtual240();
    virtual void UnknownVirtual248(); virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260();
    virtual void UnknownVirtual268(); virtual void UnknownVirtual270(); virtual void UnknownVirtual278(); virtual void UnknownVirtual280();
    virtual void UnknownVirtual288(); virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8(); virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8(); virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8(); virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8(); virtual void UnknownVirtual2F0(); virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300();
    virtual void UnknownVirtual308(); virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320();
    virtual void UnknownVirtual328(); virtual void UnknownVirtual330(); virtual void UnknownVirtual338(); virtual void UnknownVirtual340();
    virtual void UnknownVirtual348(); virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360();
    virtual void UnknownVirtual368(); virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380();
    virtual void UnknownVirtual388(); virtual void UnknownVirtual390(); virtual void UnknownVirtual398(); virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8(); virtual void UnknownVirtual3B0(); virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8(); virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8(); virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8(); virtual void UnknownVirtual400();
    virtual void UnknownVirtual408(); virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420();
    virtual void UnknownVirtual428(); virtual void UnknownVirtual430(); virtual void UnknownVirtual438(); virtual void UnknownVirtual440();
    virtual void UnknownVirtual448(); virtual void UnknownVirtual450(); virtual void UnknownVirtual458(); virtual void UnknownVirtual460();
    virtual void UnknownVirtual468(); virtual void UnknownVirtual470(); virtual void UnknownVirtual478(); virtual void UnknownVirtual480();
    virtual void UnknownVirtual488(); virtual void UnknownVirtual490(); virtual void UnknownVirtual498(); virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8(); virtual void UnknownVirtual4B0(); virtual void UnknownVirtual4B8(); virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8(); virtual void UnknownVirtual4D0(); virtual void UnknownVirtual4D8(); virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8(); virtual void UnknownVirtual4F0(); virtual void UnknownVirtual4F8(); virtual void UnknownVirtual500();
    // Reasoned names: GetCurrentBiped (next slot) calls slot 0x510; the game's TESObjectREFR returns an empty
    // pointer there and Actor its own; PlayerCharacter has GetBiped() and GetBiped(bool).
    virtual const BSTSmartPointer<BipedAnim>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;   // guess: parameter name

    bool GetEditorDead() const;
};

enum IO_TASK_PRIORITY
{
};

namespace BShkbHkxDB
{
    // 224 bytes (pdb); the fields of its bases are not used here.
    class QueuedHandles
    {
    public:
        virtual ~QueuedHandles();

        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        uint64_t uiUnknown40;   // meaning unknown
        uint64_t uiUnknown48;   // meaning unknown
        uint64_t uiUnknown50;   // meaning unknown
        uint64_t uiUnknown58;   // meaning unknown
        uint64_t uiUnknown60;   // meaning unknown
        uint64_t uiUnknown68;   // meaning unknown
        uint64_t uiUnknown70;   // meaning unknown
        uint64_t uiUnknown78;   // meaning unknown
        uint64_t uiUnknown80;   // meaning unknown
        uint64_t uiUnknown88;   // meaning unknown
        uint64_t uiUnknown90;   // meaning unknown
        uint64_t uiUnknown98;   // meaning unknown
        uint64_t uiUnknownA0;   // meaning unknown
        uint64_t uiUnknownA8;   // meaning unknown
        uint64_t uiUnknownB0;   // meaning unknown
        uint64_t uiUnknownB8;   // meaning unknown
        uint64_t uiUnknownC0;   // meaning unknown
        uint64_t uiUnknownC8;   // meaning unknown
        void* pArg;
        void* pCallback;
    };
}

class IAnimationGraphManagerLoadingTask : public BShkbHkxDB::QueuedHandles
{
public:
    virtual ~IAnimationGraphManagerLoadingTask();
    bool AttemptForceProcess();

    BSStaticStringT<260> ProjectA[2];   // guess: name; the constructor copies up to two project paths here
    uint32_t uiProjectCount;            // guess: name
};

namespace AnimationSystemUtils
{
    class QueuedReferenceAnimationTask : public IAnimationGraphManagerLoadingTask
    {
    public:
        QueuedReferenceAnimationTask(const NiPointer<TESObjectREFR>& aspReference, const BSStaticStringT<260>* apProjects,
                                     unsigned int auiProjectCount, IO_TASK_PRIORITY aePriority);

        NiPointer<TESObjectREFR> spReference;   // guess: name
    };
}

// The fields of the base are not used here.
class QueuedModel
{
public:
    virtual ~QueuedModel();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
};

class QueuedReference : public QueuedModel
{
    bool CreateAnimationGraph(const NiPointer<TESObjectREFR>& aspHolder);

    BSStaticStringT<260> ProjectToLoadA[2];
};

// src: PC_PDB_2019 0x1400e30a0
bool QueuedReference::CreateAnimationGraph(const NiPointer<TESObjectREFR>& aspHolder)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x73), false, 0, 0);
    bool bResult = false;
    if (aspHolder && !aspHolder->HasAnimationGraphManager()) {
        if (ProjectToLoadA[0].QLength() != 0 && !aspHolder->GetEditorDead()) {
            AnimationSystemUtils::QueuedReferenceAnimationTask animloaderTask(aspHolder, ProjectToLoadA, 2,
                                                                              static_cast<IO_TASK_PRIORITY>(3));
            bResult = animloaderTask.AttemptForceProcess();
            BSTSmartPointer<BipedAnim> spbipedAnim;
            if (spbipedAnim = aspHolder->GetBiped())
                spbipedAnim->LoadBipedAnimationGraphs();
        }
    }
    return bResult;
}
}   // namespace ns_QueuedReference_CreateAnimationGraph

// @f4 0x1400e3510  shared/fileio/ModelLoader.cpp:1549
namespace ns_BackgroundProcessThread_ThreadProc {
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *, int, int, const char *);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void *, unsigned long, int);
extern "C" long _InterlockedIncrement(long volatile *);
extern "C" long _InterlockedDecrement(long volatile *);
extern "C" long _InterlockedCompareExchange(long volatile *, long, long);

class BSEventFlag {
public:
  void *event;
  BSEventFlag() { event = CreateEventA(0, 0, 0, 0); }
  ~BSEventFlag() { CloseHandle(event); }
  void Wait() { WaitForSingleObjectEx(event, 0xFFFFFFFF, 0); }
  void Set() { SetEvent(event); }
};

namespace BSSystemFileStreamer {
BSEventFlag *SetThreadEventFlag(BSEventFlag *apEventFlag);
void WaitInactive(unsigned int aWaitTimeMS);
}

namespace BSGraphics {
class Context;
class Renderer {
public:
  char pad[0x43];
  bool bContextReady;
  void SetContext(Context *apContext);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

class bhkWorld {
public:
  static void GarbageCollectHavokThreadMemory();
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

class IOTask {
public:
  virtual ~IOTask();
  virtual void GetDescription();
  virtual void v2();
  virtual void Finish();
  virtual void Cancel();
  virtual bool Run();
  char pad[0x28];
  volatile long iRefCount;
  volatile long eState;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    T *p = m_pObject;
    if (p) {
      unsigned newRefCount = _InterlockedDecrement(&p->iRefCount);
      if (newRefCount == 0)
        delete p;
    }
  }
  operator T *() const { return m_pObject; }
};

class IOManager {
public:
  struct ProcessQueue {
    char state[0x1280];
    void Pop(NiPointer<IOTask> &aspTask);
  };
  void AddPostProcessTask(IOTask *apTask);
};
extern IOManager *pIOManager_2;


class BSTaskThread : public BSThread {
public:
  char taskData[0x40];
  char cState;
  char pad[0x6f];

protected:
  void WaitTask(unsigned int aTimeoutMS);
};

class BackgroundProcessThread : public BSTaskThread {
public:
  IOManager::ProcessQueue ProcessTaskQueue;
  BSEventFlag PauseEvent;
  volatile long iRunningCount;
  unsigned ThreadProc();
};

// src: PC_PDB_2019 0x1400e3510
unsigned BackgroundProcessThread::ThreadProc() {
  BSEventFlag streamerEventFlag;
  BSSystemFileStreamer::SetThreadEventFlag(&streamerEventFlag);
  if (BSGraphics_gRenderer.bContextReady)
    BSGraphics_gRenderer.SetContext(0);
  while (cState != 1) {
    MemoryContext context(0x56);
    WaitTask(0xFFFFFFFF);
    _InterlockedIncrement(&iRunningCount);
    NiPointer<IOTask> sptask;
    ProcessTaskQueue.Pop(sptask);
    if (sptask) {
      while (sptask && cState == 0) {
        PauseEvent.Wait();
        IOTask *task = sptask;
        long state = task->eState;
        if (state != 6 &&
            _InterlockedCompareExchange(&task->eState, 3, state) == state) {
          if (task->Run())
            pIOManager_2->AddPostProcessTask(task);
          _InterlockedCompareExchange(&task->eState, 5, 3);
        }
        ProcessTaskQueue.Pop(sptask);
        PauseEvent.Set();
      }
      bhkWorld::GarbageCollectHavokThreadMemory();
    } else {
      PauseEvent.Wait();
      PauseEvent.Set();
    }
    _InterlockedDecrement(&iRunningCount);
  }
  BSSystemFileStreamer::WaitInactive(0xFFFFFFFF);
  return 0;
}
}   // namespace ns_BackgroundProcessThread_ThreadProc

// @f4 0x1400e3840  shared/fileio/ModelLoader.cpp:1744
namespace ns_ModelLoader_ctor {
class BSThread;
class ModelLoader;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired);

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};

extern ModelLoader *BSTSingletonSDMBase_pinstanceS_ModelLoader;
template <class T> struct BSTSingletonSDM {
    char cPadding;
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_ModelLoader = static_cast<T *>(this); }
};

extern const char BSTScatterTableKernel_deadbeef_QueuedReference;
struct QueuedReferenceMap {
    char policy[12];
    unsigned capacity, freeCount, freeOffset;
    const void *sentinel;
    void *allocator;
    void *entries;
    QueuedReferenceMap() : capacity(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_QueuedReference), entries(0) {}
};

class BSReadWriteLock {
public:
    unsigned uiWriterThread;
    volatile unsigned uiLock;
    BSReadWriteLock();
};

class IOManager {
public:
    struct __declspec(align(128)) ProcessQueue {
        ProcessQueue();
        char state[0x1280];
    };
    char managerData[0x13e8];
    void (*pfnCallback13e8)();
    void (*pfnCallback13f0)();
    void (*pfnCallback13f8)();
    void (*pfnCallback1400)();
    void (*pfnCallback1408)();
    void (*pfnWaitForWorker)();
    void (*pfnSignalWorker)();
};
extern IOManager *pIOManager_2;

class BSThread {
public:
    enum StackSize { STACK_SIZE_256K = 0x40000 };
    bool Initialize(StackSize aeStackSize, const char *apName);
    void SetThreadPriority(int aiPriority);
};

class BackgroundProcessThread : public BSThread {
public:
    static void *operator new(size_t aSize) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), aSize, 0x40, true);
    }
    BackgroundProcessThread();
    char threadData[0x1400];
};

extern void UpdateQueueCallback();
extern void UpdateSecondaryQueueCallback();
extern void LoadQueuedPriorityCallback();
extern void LoadQueuedPriorityStartedCallback();
extern void GetExternalCountCallback();
void WaitForWorkerThread();
void SignalWorkerFromOtherThread();

class ModelLoader : public BSTSingletonSDM<ModelLoader> {
public:
    ModelLoader();

    QueuedReferenceMap QueuedReferences;
    QueuedReferenceMap DelayedQueue;
    BSReadWriteLock LockReferences;
    IOManager::ProcessQueue AttachDistant3DTaskQueue;
    BackgroundProcessThread *pBackgroundProcessThread;
    bool bHasDelayedFree;
};
static_assert(sizeof(ModelLoader) == 0x1380, "ModelLoader size");

// src: PC_PDB_2019 0x1400e3840
ModelLoader::ModelLoader() {
    MemoryContext context(0x56);
    pBackgroundProcessThread = new BackgroundProcessThread;
    pBackgroundProcessThread->Initialize(BSThread::STACK_SIZE_256K, "BackgroundProcessThread");
    pBackgroundProcessThread->SetThreadPriority(0);
    bHasDelayedFree = false;
    if (pIOManager_2) {
        pIOManager_2->pfnCallback13f0 = UpdateQueueCallback;
        pIOManager_2->pfnCallback13f8 = UpdateSecondaryQueueCallback;
        pIOManager_2->pfnCallback1400 = LoadQueuedPriorityCallback;
        pIOManager_2->pfnCallback1408 = LoadQueuedPriorityStartedCallback;
        pIOManager_2->pfnCallback13e8 = GetExternalCountCallback;
        pIOManager_2->pfnWaitForWorker = WaitForWorkerThread;
        pIOManager_2->pfnSignalWorker = SignalWorkerFromOtherThread;
    }
}
}   // namespace ns_ModelLoader_ctor

// @f4 0x1400e3b80  shared/fileio/ModelLoader.cpp:1952
namespace ns_ModelLoader_QueueHead {
extern __declspec(thread) uint32_t etMemContextS; // thread memory context

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw()
      : saved(etMemContextS) {
    etMemContextS = context;
  }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }

  uint32_t saved;
};

struct BSHandleRefObject {
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (apObject)
      apObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &aRhs) { return *this = aRhs.m_pObject; }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Actor *AsActor();
};

class Actor : public TESObjectREFR {
public:
  char pad_0030[0x410];
  unsigned int uiMoreFlags; // 0x440
  bool GetFlag5() const { return (uiMoreFlags >> 5) & 1; }
};
inline Actor *TESObjectREFR::AsActor() {
  return cFormType == 0x41 ? static_cast<Actor *>(this) : 0;
}
extern Actor *TESObjectREFR_pPlayerRefr;
extern bool BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3 };
class TESNPC;

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!remaining)
      delete this;
  }
};

class BSFaceGenPendingHeadData : public QueuedFile {
public:
  BSFaceGenPendingHeadData(TESNPC *, ObjectRefHandle, bool, bool, bool,
                           IO_TASK_PRIORITY, QueuedFile *);
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }

  TESNPC *pNPC;
  ObjectRefHandle hRef;
  char pad_006c[0x17];
  bool bCancelled;
  bool bFaceChanged;
  char pad_0085[0x3];
};

class QueuedHead : public BSFaceGenPendingHeadData {
public:
  QueuedHead(TESNPC *apNPC, ObjectRefHandle ahRef, bool abA, bool abB, bool abC,
             IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : BSFaceGenPendingHeadData(apNPC, ahRef, abA, abB, abC, aePriority,
                                 apParent),
        bGeneticsApplied(false), bCustomMorphsApplied(false) {}
  virtual bool TryCompleteTask();

  bool bGeneticsApplied;
  bool bCustomMorphsApplied;
};

class ModelLoader {
public:
  void QueueHead(ObjectRefHandle ahActor, NiPointer<QueuedHead> &aspQueuedHead,
                 IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
};

// src: PC_PDB_2019 0x1400e3b80
void ModelLoader::QueueHead(ObjectRefHandle ahActor,
                            NiPointer<QueuedHead> &aspQueuedHead,
                            IO_TASK_PRIORITY aePriority,
                            QueuedFile *apParent) {
  ScopedMemoryContext scope(0x4f);
  NiPointer<TESObjectREFR> spref;
  RefManager::GetSmartPointer(ahActor, spref);
  bool bIsActorFlagged = spref->AsActor() && static_cast<Actor *>(spref.m_pObject)->GetFlag5();
  bool bLoadNow = (spref->AsActor() && spref.m_pObject == TESObjectREFR_pPlayerRefr) ||
                  !BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;
  NiPointer<QueuedHead> spQueuedHead(new QueuedHead(
      0, ahActor, bIsActorFlagged, true, bLoadNow, aePriority, apParent));
  spQueuedHead->QueueMe();
  aspQueuedHead = spQueuedHead;
}
}   // namespace ns_ModelLoader_QueueHead

// @f4 0x1400e4240  shared/fileio/ModelLoader.cpp:2034
namespace ns_ModelLoader_CancelReferencesForCell {
extern __declspec(thread) bool ModelLoader_bRemoveReferencesFromMap;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};



uint32_t TESObjectCELL_GetQueuedRefCount(TESObjectCELL*);


class QueuedReference {
public:
    virtual ~QueuedReference();
    uint8_t pad08[0x28];
    volatile long refCount;
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long n = _InterlockedDecrement(&refCount);
        if (n == 0)
            delete this;
    }
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); m_pObject = o.m_pObject; }
    NiPointer& operator=(const NiPointer& o)
    {
        if (m_pObject != o.m_pObject) {
            T* pOld = m_pObject;
            m_pObject = o.m_pObject;
            if (m_pObject) m_pObject->IncRefCount();
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->iBits = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& o) { this->iBits = o.iBits; }
    BSPointerHandle& operator=(const BSPointerHandle& o) { this->iBits = o.iBits; return *this; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class HandleManager {
public:
    struct Entry {
        volatile uint32_t uiFlags;
        uint32_t uiPad;
        BSHandleRefObject* pObject;
    };
    static Entry* GetEntries();
};
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T>& arSmartPointer)
{
    uint32_t bits = arHandle.iBits;
    if (bits == BSUntypedPointerHandle_21_5_hNull) {
        arSmartPointer = NiPointer<T>();
        return false;
    }
    uint32_t idx = bits & 0x1FFFFFu;
    uint32_t age = (bits >> 21) & 0x1Fu;
    typename Manager::Entry* entries = Manager::GetEntries();
    if (!entries || idx >= (1u << 21)) {
        arSmartPointer = NiPointer<T>();
        return false;
    }
    typename Manager::Entry& entry = entries[idx];
    uint32_t flags = entry.uiFlags;
    if ((flags & 0x1Fu) != age || !(flags & 0x20u)) {
        arHandle.iBits = BSUntypedPointerHandle_21_5_hNull;
        arSmartPointer = NiPointer<T>();
        return false;
    }
    BSHandleRefObject* obj = entry.pObject;
    if (!obj) {
        arSmartPointer = NiPointer<T>();
        return false;
    }
    for (int i = 0; i < 4; ++i) {
        if ((entry.uiFlags & 0x1Fu) != age) {
            arSmartPointer = NiPointer<T>();
            return false;
        }
    }
    T* ptr = static_cast<T*>(obj);
    arSmartPointer = NiPointer<T>(ptr);
    return arSmartPointer.m_pObject != 0;
}

template <class K, class V, class KVS> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class KVS, class H, class A, int N> struct BSTScatterTableTraits {};
template <class T> class BSTScatterTableBase;

struct BSTScatterTableIteratorBase {
    ~BSTScatterTableIteratorBase() {}
};

template <class K, class V, class KVS, class H, class A, int N>
class BSTScatterTableBase<BSTScatterTableTraits<K, V, KVS, H, A, N> > {
public:
    typedef BSTScatterTableEntry<K, V, KVS> Entry;
    struct Iterator : public BSTScatterTableIteratorBase {
        Entry* cur;
        Entry* end;
        Iterator() {}
        Iterator(const Iterator& o) : cur(o.cur), end(o.end) {}
        Iterator& operator=(const Iterator& o) { cur = o.cur; end = o.end; return *this; }
    };
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    Entry* pEntries;
    __forceinline Entry* EndPtr() const { return pEntries ? pEntries + uiCapacity : 0; }
    __forceinline static bool IsEmpty(Entry* apCur, Entry* apEnd)
    {
        return apCur < apEnd && !apCur->next;
    }
    __forceinline Iterator Begin() const
    {
        Entry* p = 0;
        Entry* e = 0;
        if (pEntries) {
            p = pEntries;
            e = pEntries + uiCapacity;
            while (IsEmpty(p, e))
                ++p;
        }
        Iterator it;
        it.cur = p;
        it.end = e;
        return it;
    }
    __forceinline Iterator End() const
    {
        Entry* e = EndPtr();
        Iterator it;
        it.cur = e;
        return it;
    }
    __forceinline Iterator Erase(Iterator& it) { return RemoveAtImpl(it); }
protected:
    Iterator RemoveAtImpl(const Iterator& aIt);
};

template <class K, class V, class KVS, class H, class A, int N>
typename BSTScatterTableBase<BSTScatterTableTraits<K, V, KVS, H, A, N> >::Iterator
BSTScatterTableBase<BSTScatterTableTraits<K, V, KVS, H, A, N> >::RemoveAtImpl(const Iterator& aIt)
{
    Iterator next(aIt);
    Entry* pCur = aIt.cur;
    Entry* pEnd = aIt.end;
    if (pCur && pCur < pEnd && pCur->next) {
        Entry* pSentinel = reinterpret_cast<Entry*>(pad18);
        Entry* pEntriesEnd = pEntries + uiCapacity;
        Entry* pNext = pCur->next;
        if (pNext != pSentinel) {
            pCur->key = pNext->key;
            pCur->value.m_pObject = pNext->value.m_pObject;
            pCur->next = pNext->next;
            pNext->value.m_pObject = 0;
            pNext->next = 0;
            pad08++;
        } else {
            Entry* pPrev = 0;
            for (Entry* p = pEntries; p < pEntriesEnd; ++p) {
                if (p->next == pCur) {
                    pPrev = p;
                    break;
                }
            }
            if (pPrev)
                pPrev->next = pSentinel;
            pCur->value.m_pObject = 0;
            pCur->next = 0;
            pad08++;
            for (Entry* p = pEntries; p < pEntriesEnd; ++p) {
                if (p->next && p->next != pSentinel && p->next == pPrev) {
                    pad10++;
                }
            }
        }
        if (!pCur->next) {
            while (next.cur < next.end && !next.cur->next)
                ++next.cur;
        }
    }
    return next;
}

typedef BSTScatterTableBase<BSTScatterTableTraits<RefHandle, NiPointer<QueuedReference>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<RefHandle>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<RefHandle, NiPointer<QueuedReference>, BSTScatterTableDefaultKVStorage> >, 8> > RefTable;


template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char cBuffer[sizeof(T) * N];
        Page* pNext;
    };
    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();
    struct Iterator {
        char* cur;
        Page* page;
        Iterator() {}
        Iterator(char* c, Page* p) : cur(c), page(p) {}
        void Next()
        {
            cur += sizeof(T);
            char* limit = reinterpret_cast<char*>(page) + sizeof(T) * N;
            if (cur >= limit) {
                char* nxt = *reinterpret_cast<char**>(limit);
                page = reinterpret_cast<Page*>(nxt);
                if (nxt)
                    cur = nxt;
            }
        }
    };
    char* EndPos() const
    {
        char* end = pCurrAddPos;
        if (pCurr) {
            char* limit = reinterpret_cast<char*>(pCurr) + sizeof(T) * N;
            if (end >= limit) {
                char* nxt = *reinterpret_cast<char**>(limit);
                if (nxt)
                    end = nxt;
            }
        }
        return end;
    }
    inline Iterator End() const
    {
        return Iterator(EndPos(), 0);
    }
    inline Iterator Begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? End() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
    void Add(const T& v)
    {
        T* p = Reserve();
        if (p)
            new (p) T(v);
    }
    T* Reserve()
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr) + sizeof(T) * N) {
            Page* p = pAvail;
            if (p)
                pAvail = p->pNext;
            else
                p = static_cast<Page*>(this->Allocate(sizeof(Page)));
            if (p) {
                p->pNext = 0;
                *ppTail = p;
                ppTail = &p->pNext;
                pCurr = p;
            } else {
                p = 0;
                pCurr = 0;
            }
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(p);
            pCurrAddPos = reinterpret_cast<char*>(p);
        }
        ++Size;
        T* r = reinterpret_cast<T*>(pCurrAddPos);
        pCurrAddPos += sizeof(T);
        return r;
    }
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class ModelLoader {
public:
    void CancelReferencesForCell(TESObjectCELL* apCell);
private:
    void CancelReferenceHelper(TESObjectREFR* apRef, RefHandle ahRef, QueuedReference* apQueued);
public:
    uint64_t pad00;
    uint64_t pad08;
    RefTable QueuedReferences;
    uint8_t pad_a[0x68 - 0x10 - sizeof(RefTable)];
    BSReadWriteLock LockReferences;
};

namespace {
struct CancelRefData {
    RefHandle href;
    NiPointer<TESObjectREFR> spref;
    NiPointer<QueuedReference> spQueued;
    CancelRefData(const RefHandle& h, const NiPointer<TESObjectREFR>& r, const NiPointer<QueuedReference>& q)
        : href(h), spref(r), spQueued(q) {}
    CancelRefData(const CancelRefData& o)
        : href(o.href), spref(o.spref), spQueued(o.spQueued) {}
    ~CancelRefData() {}
};
}

// src: PC_PDB_2019 0x1400e4240
void ModelLoader::CancelReferencesForCell(TESObjectCELL* apCell)
{
    if (!apCell)
        return;
    if (!TESObjectCELL_GetQueuedRefCount(apCell))
        return;
    BSTObjectArena<CancelRefData, BSTObjectArenaScrapAlloc, 128> canceledRefs;
    {
        BSAutoWriteLock kLock(&LockReferences);
        RefTable::Iterator iterator = QueuedReferences.Begin();
        RefTable::Iterator end = QueuedReferences.End();
        while (iterator.cur != end.cur) {
            RefHandle href;
            NiPointer<QueuedReference> spref;
            if (iterator.cur) {
                href = iterator.cur->key;
                spref = iterator.cur->value;
            }
            NiPointer<TESObjectREFR> ref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, ref);
            if (ref.m_pObject && ref.m_pObject->pParentCell == apCell) {
                canceledRefs.Add(CancelRefData(href, ref, spref));
                iterator = QueuedReferences.Erase(iterator);
                end.cur = QueuedReferences.End().cur;
            } else {
                do {
                    ++iterator.cur;
                } while (iterator.cur < iterator.end && !iterator.cur->next);
            }
        }
    }
    ModelLoader_bRemoveReferencesFromMap = false;
    BSTObjectArena<CancelRefData, BSTObjectArenaScrapAlloc, 128>::Iterator it = canceledRefs.Begin();
    BSTObjectArena<CancelRefData, BSTObjectArenaScrapAlloc, 128>::Iterator last = canceledRefs.End();
    for (; it.cur != last.cur; it.Next()) {
        CancelRefData* pData = reinterpret_cast<CancelRefData*>(it.cur);
        CancelReferenceHelper(pData->spref.m_pObject, pData->href, pData->spQueued.m_pObject);
    }
    ModelLoader_bRemoveReferencesFromMap = true;
}
}   // namespace ns_ModelLoader_CancelReferencesForCell

// @f4 0x1400e4810  shared/fileio/ModelLoader.cpp:2522
namespace ns_ModelLoader_UpdateReferencesToQueue {
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
class BSWriteLockGuard {
  BSReadWriteLock *lock;

public:
  BSWriteLockGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForWrite(lock); }
  ~BSWriteLockGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

class QueuedReference {
public:
  virtual ~QueuedReference();
  char queueState[0x28];
  volatile long references;
  void AddRef() { _InterlockedIncrement(&references); }
  void Release() {
    unsigned count = _InterlockedDecrement(&references);
    if (!count)
      delete this;
  }
};
extern void BSCRC32_GenerateCRC_2(unsigned *, unsigned, unsigned);
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  T *get() const { return ptr; }
  void set(T *next) {
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        next->AddRef();
      if (old)
        old->Release();
    }
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *next = other.ptr;
    if (old != next) {
      if (next)
        next->AddRef();
      ptr = next;
      if (old)
        old->Release();
    }
    return *this;
  }
};
struct BSTDefaultScatterTable;
template <class K, class V, class Policy> class BSTHashMap;
typedef BSTHashMap<unsigned, NiPointer<QueuedReference>, BSTDefaultScatterTable>
    QueueTable;

template <>
class BSTHashMap<unsigned, NiPointer<QueuedReference>, BSTDefaultScatterTable> {
public:
  struct Entry {
    unsigned key;
    NiPointer<QueuedReference> value;
    Entry *next;
    // A null link marks the bucket free before its reference is released.
    void clear() {
      QueuedReference *old = value.get();
      next = 0;
      if (old)
        value.~NiPointer<QueuedReference>();
    }
  };
  unsigned __int64 allocator;
  unsigned bucketState, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;

  static bool isEmpty(Entry *e, Entry *end) { return e < end && e->next == 0; }
  struct Iterator {
    Entry *current, *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    bool operator==(const Iterator &other) const {
      return current == other.current;
    }
    void skip() {
      while (isEmpty(current, limit))
        ++current;
    }
  };
  Iterator end() const {
    Entry *last = entries ? entries + capacity : 0;
    Iterator it = {last, last};
    return it;
  }
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.skip();
    }
    return it;
  }
};

struct LoaderState {
  char backgroundState[0x1424];
  unsigned mode;
};
extern LoaderState *pIOManager_2;
extern float BSPrecisionTimer_fFrequencyMS;

extern __int64 BSPrecisionTimer_GetTimer();
extern void QueuedFile_QueueMe(QueuedReference *);
class ModelLoader {
  char singletonState[8];
  QueueTable QueuedReferences, DelayedQueue;
  BSReadWriteLock LockReferences;

public:
  bool UpdateReferencesToQueue();
};
// src: PC_PDB_2019 0x1400e4810
bool ModelLoader::UpdateReferencesToQueue() {
  __int64 start, budget;
  if (pIOManager_2->mode != 6) {
    start = BSPrecisionTimer_GetTimer();
    budget = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * 100000.0f);
  } else {
    start = BSPrecisionTimer_GetTimer();
    budget = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * 5.0f);
  }
  BSWriteLockGuard guard(LockReferences);
  NiPointer<QueuedReference> ref;
  QueueTable::Iterator first = DelayedQueue.begin();
  QueueTable::Iterator iter = {first.current, first.limit};
  while (iter != DelayedQueue.end() && BSPrecisionTimer_GetTimer() - start <= budget) {
    if (iter.current)
      ref.set(iter.current->value.get());
    typedef QueueTable::Entry Entry;
    Entry *const &slot = iter.current;
    Entry *next = slot;
    if (slot) {
      Entry *vacated = slot->next;
      if (vacated) {
        if (vacated == DelayedQueue.sentinel) {
          unsigned hash;
          BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
          Entry *previous =
              DelayedQueue.entries + (hash & (DelayedQueue.capacity - 1));
          if (previous != slot) {
            while (previous->next != slot)
              previous = previous->next;
            previous->next = DelayedQueue.sentinel;
          }
          vacated = slot;
          ++next;
        } else {
          slot->key = vacated->key;
          slot->value = vacated->value;
          slot->next = vacated->next;
          if (vacated < slot)
            ++next;
        }
        vacated->clear();
        ++DelayedQueue.freeCount;
      }
      while (QueueTable::isEmpty(next, iter.limit))
        ++next;
    }
    iter.current = next;
    QueuedFile_QueueMe(ref.get());
  }
  return iter == DelayedQueue.end();
}
}   // namespace ns_ModelLoader_UpdateReferencesToQueue

// @f4 0x1400e5000  shared/fileio/ModelLoader.cpp:2346
namespace ns_ModelLoader_CopyFilenameList {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};

typedef BSSimpleList<const char *> FilenameList;

struct FilenameNode : FilenameList {
    explicit FilenameNode(const char *const &name = 0) {
        m_item = name;
        m_pkNext = 0;
    }

    static void *operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

class ModelLoader {
public:
    FilenameList *CopyFilenameList(FilenameList *apList, FilenameList *apDestList);
};

// src: PC_PDB_2019 0x1400e5000
FilenameList *ModelLoader::CopyFilenameList(FilenameList *apList, FilenameList *apDestList) {
    MemoryContext context(0x56);
    FilenameList *dest = apDestList ? apDestList : new FilenameNode;
    for (; apList; apList = apList->m_pkNext) {
        const char *pName = apList->m_item;
        size_t uiLen = strlen(pName) + 1;
        char *pCopy = static_cast<char *>(MemoryManager::Instance().Allocate(uiLen, 0, false));
        strcpy_s(pCopy, uiLen, pName);
        if (pCopy) {
            if (dest->m_item) {
                FilenameList *pNode = new FilenameNode(dest->m_item);
                pNode->m_pkNext = dest->m_pkNext;
                dest->m_pkNext = pNode;
                dest->m_item = pCopy;
            } else {
                dest->m_item = pCopy;
            }
        }
    }
    return dest;
}
}   // namespace ns_ModelLoader_CopyFilenameList

// @f4 0x1400e51e0  shared/fileio/ModelLoader.cpp:2381
namespace ns_ModelLoader_CancelAllFiles {
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { handle = o.handle; }
    bool operator==(const BSPointerHandle& o) const { return handle == o.handle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > Handle;
class IOManager;
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
class BSWriteLockGuard {
  BSReadWriteLock *lock;

public:
  BSWriteLockGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForWrite(lock); }
  ~BSWriteLockGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

class QueuedReference {
public:
  virtual ~QueuedReference();
  char queueState[0x28];
  volatile long references;
  void Release() {
    unsigned count = _InterlockedDecrement(&references);
    if (!count)
      delete this;
  }
};
extern void BSCRC32_GenerateCRC_2(unsigned *, unsigned, unsigned);
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  T *get() const { return ptr; }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) { if (value) value->IncRefCount(); ptr = value; if (old) old->Release(); }
  }
  void set(T *next) { ptr = next; }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *next = other.ptr;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->references);
      ptr = next;
      if (old)
        old->Release();
    }
    return *this;
  }
};
struct BSTDefaultScatterTable;
template <class K, class V, class Policy> class BSTHashMap;
typedef BSTHashMap<Handle, NiPointer<QueuedReference>, BSTDefaultScatterTable>
    QueueTable;

extern void BSTScatterTableKernel_NoOpFunctor_QueuedReference(const Handle &, const NiPointer<QueuedReference> &);

template <>
class BSTHashMap<Handle, NiPointer<QueuedReference>, BSTDefaultScatterTable> {
public:
  struct Entry {
    Handle key;
    NiPointer<QueuedReference> value;
    Entry *next;
    void clear() {
      QueuedReference *old = value.get();
      next = 0;
      if (old)
        value.~NiPointer<QueuedReference>();
    }
  };
  unsigned __int64 allocator;
  unsigned bucketState, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;

  static bool isEmpty(Entry *e, Entry *end) { return e < end && e->next == 0; }
  struct Iterator {
    Entry *current, *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    bool operator==(const Iterator &other) const {
      return current == other.current;
    }
    void skip() {
      while (isEmpty(current, limit))
        ++current;
    }
  };
  Iterator end() const {
    Entry *last = entries ? entries + capacity : 0;
    Iterator it = {last, last};
    return it;
  }
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.skip();
    }
    return it;
  }
  __forceinline void Clear() {
    if (entries) {
      Entry *e = entries;
      unsigned n = capacity;
      while (n) {
        --n;
        if (e->next) {
          Handle k = e->key;
          BSTScatterTableKernel_NoOpFunctor_QueuedReference(k, e->value);
          e->clear();
        }
        ++e;
      }
    } else {
      capacity = 0;
    }
    freeCount = capacity;
    lastFree = capacity;
  }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    void Delete() throw() { DeleteThis(); }
    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            Delete();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {public:
  void Release() { DecRefCount(); }
};
struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.handle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.get()->refCount) >> 11) != index) {
                aHandle.handle = 0;
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.get() != 0;
    }
};

extern IOManager *pIOManager_2;
extern const Handle BSUntypedPointerHandle_21_5_hNull;
extern __declspec(thread) bool ModelLoader_bRemoveReferencesFromMap;
extern void IOManager_Pause(IOManager *);
extern void IOManager_CancelAllTasks(IOManager *);
extern void IOManager_Resume(IOManager *);

class ModelLoader {
  char singletonState[8];
  QueueTable QueuedReferences, DelayedQueue;
  BSReadWriteLock LockReferences;

public:
  void CancelAllFiles();
};
extern void ModelLoader_CancelReferenceHelper(ModelLoader *, TESObjectREFR *, Handle,
                          QueuedReference *);

// src: PC_PDB_2019 0x1400e51e0
void ModelLoader::CancelAllFiles() {
  IOManager_Pause(pIOManager_2);
  {
    Handle href = BSUntypedPointerHandle_21_5_hNull;
    BSWriteLockGuard guard(LockReferences);
    ModelLoader_bRemoveReferencesFromMap = false;
    QueueTable::Iterator first = QueuedReferences.begin();
    QueueTable::Iterator iterator = {first.current, first.limit};
    while (iterator != QueuedReferences.end()) {
      if (iterator.current)
        href = iterator.current->key;
      NiPointer<TESObjectREFR> spref;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
      typedef QueueTable::Entry Entry;
      Entry *const &slot = iterator.current;
      Entry *next = slot;
      if (slot) {
        Entry *vacated = slot->next;
        if (vacated) {
          if (vacated == QueuedReferences.sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_2(&hash, slot->key.handle, 0);
            Entry *previous = QueuedReferences.entries +
                              (hash & (QueuedReferences.capacity - 1));
            if (previous != slot) {
              while (previous->next != slot)
                previous = previous->next;
              previous->next = QueuedReferences.sentinel;
            }
            vacated = slot;
            ++next;
          } else {
            slot->key = vacated->key;
            slot->value = vacated->value;
            slot->next = vacated->next;
            if (vacated < slot)
              ++next;
          }
          vacated->clear();
          ++QueuedReferences.freeCount;
        }
        while (QueueTable::isEmpty(next, iterator.limit))
          ++next;
      }
      iterator.current = next;
      ModelLoader_CancelReferenceHelper(this, spref.get(), href, 0);
    }
    ModelLoader_bRemoveReferencesFromMap = true;
    QueuedReferences.Clear();
    DelayedQueue.Clear();
  }
  IOManager_CancelAllTasks(pIOManager_2);
  IOManager_Resume(pIOManager_2);
}
}   // namespace ns_ModelLoader_CancelAllFiles

// @f4 0x1400e5580  shared/fileio/ModelLoader.cpp:2419
namespace ns_ModelLoader_ClearUnusedModels {
// src: PC_PDB_2019 0x1400e5580
// Shared/FileIO/ModelLoader.cpp

// The database flags read at 0x360; bit 1 marks the state that keeps the
// delayed-free flag set.
struct ModelDBFlags
{
    uint8_t unk0000[0x360];
    unsigned int unkFlag0 : 1;
    unsigned int bUnused : 1;
};

extern ModelDBFlags* pSaveLoadGame;
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BGSCombinedCellGeometryDB
{
    void PurgeCache(bool abMemoryPass);
}

namespace BSStaticTriShapeDB
{
    void FlushReleases(bool abMemoryPass);
}

void ProcessEmbeddedRegion(unsigned char* apData, bool abMemoryPass);

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

class ModelLoader
{
public:
    uint8_t unk0000[0x1308];
    bool bHasDelayedFree;   // 0x1308

    void ClearUnusedModels(bool abMemoryPass);
};

void ModelLoader::ClearUnusedModels(bool abMemoryPass)
{
    BSMemoryContext context(0x10);

    BGSCombinedCellGeometryDB::PurgeCache(abMemoryPass);

    if (!abMemoryPass && pSaveLoadGame != 0)
    {
        bool bUnused = pSaveLoadGame->bUnused;
        if (bUnused)
        {
            bHasDelayedFree = true;
            return;
        }
    }

    ProcessEmbeddedRegion(BSTSingletonSDMBase_pinstanceS_BSModelDB, abMemoryPass);
    BSStaticTriShapeDB::FlushReleases(abMemoryPass);
    bHasDelayedFree = false;
}
}   // namespace ns_ModelLoader_ClearUnusedModels

// @f4 0x1400e5690  shared/fileio/ModelLoader.cpp:2465
namespace ns_ModelLoader_LoadAddons {
struct NiRTTI {
  const char *pcName;
  const NiRTTI *pkBaseRTTI;
};

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual void *IsFadeNode();
  virtual NiNode *IsNode();
  bool IsKindOf(const NiRTTI *pkRTTI) const {
    for (const NiRTTI *pkType = GetRTTI(); pkType; pkType = pkType->pkBaseRTTI)
      if (pkType == pkRTTI)
        return true;
    return false;
  }
  char pad08[0x120 - 8];
};

template <class T> class NiPointer {
public:
  T *m_pObject;
};

template <class T> struct NiTObjectArray {
  void *vtbl;
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  unsigned short GetSize() const { return m_usSize; }
  T &GetAt(unsigned int i) { return m_pBase[i]; }
};

class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiPointer<NiAVObject> > m_children;
  char pad138[8];
};

class BSValueNode : public NiNode {
public:
  char pad140[4];
  int iValue;
};

class TESModel {
public:
  virtual void v0();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void v5();
  virtual void v6();
  virtual const char *GetModel();
};

class BGSAddonNode {
public:
  char pad00[0x68];
  TESModel model;
  char pad70[0xc2 - 0x70];
  unsigned char flags;
  bool IsDisabled() const { return (flags & 1) != 0; }
};

class TESDataHandler {
public:
  BGSAddonNode *GetAddonNode(unsigned int aiIndex) throw();
};

struct ModelEntry {
  char entryState[0x20];
  NiNode *model;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void BSResource_EntryQueue_Push_NiNode(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push_NiNode(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);

struct ModelHandle {
  ModelEntry *entry;
  ModelHandle() : entry(0) {}
  ~ModelHandle() {
    ModelEntry *current = entry;
    if (current) {
      ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        db->queue.Push(current, 511);
    }
  }
};
struct ModelArgs {
  unsigned lod, priority;
  unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
      background : 1, postProcess : 1;
  ModelArgs() : lod(0), priority(0) {
    useLOD = 1;
    forceLoad = 0;
    loadTextures = 1;
    loadCollision = 1;
    background = 0;
    postProcess = 1;
  }
};
extern int BSModelDB_Demand_BSResource(const char *, void *, void *);

extern NiRTTI BSValueNode_ms_RTTI;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class ModelLoader {
public:
  void LoadAddons(NiNode *apNode);
};

// src: PC_PDB_2019 0x1400e5690
void ModelLoader::LoadAddons(NiNode *apNode) {
  if (!apNode)
    return;
  if (apNode->IsKindOf(&BSValueNode_ms_RTTI)) {
    BGSAddonNode *pAddon = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetAddonNode(static_cast<BSValueNode *>(apNode)->iValue);
    if (pAddon && !pAddon->IsDisabled()) {
      ModelHandle handle;
      ModelArgs args;
      BSModelDB_Demand_BSResource(pAddon->model.GetModel(), &handle, &args);
    }
  }
  for (unsigned int i = 0; i < apNode->m_children.GetSize(); ++i) {
    NiAVObject *pChild = apNode->m_children.GetAt(i).m_pObject;
    if (pChild) {
      NiNode *pNode = pChild->IsNode();
      if (pNode)
        LoadAddons(pNode);
    }
  }
}
}   // namespace ns_ModelLoader_LoadAddons

// @f4 0x1400e5880  shared/fileio/ModelLoader.cpp:1987
namespace ns_ModelLoader_CancelReferenceHelper {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class QueuedReference
{
public:
    virtual void Destroy(uint32_t a_flags);

    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    long iRefCount;
};

struct ObjectPtr
{
    ObjectPtr(QueuedReference* a_ptr) : ptr(a_ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->iRefCount);
    }
    ~ObjectPtr()
    {
        QueuedReference* old = ptr;
        if (old && _InterlockedDecrement(&old->iRefCount) == 0)
            old->Destroy(1);
    }

    QueuedReference* ptr;
};

struct StoreFunctor
{
    ObjectPtr* result;
};

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_key, uint32_t a_seed);

struct ObjectMap;
void BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader(ObjectMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, StoreFunctor* a_functor);
void BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2(ObjectMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_wasRemoved);

struct ObjectMap
{
    void Find(const uint32_t& a_key, ObjectPtr& a_result)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, a_key, 0);
        StoreFunctor functor = { &a_result };
        BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader(this, entries, hash, &a_key, &functor);
    }

    void Remove(const uint32_t& a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, a_key, 0);
        bool wasRemoved;
        BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2(this, entries, hash, &a_key, &wasRemoved);
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

struct ModelLoader
{
    uint64_t unk00;
    uint64_t unk08;
    ObjectMap pending;
    uint64_t unk38;
    ObjectMap active;
    BSReadWriteLock lock;
};


extern void* pIOManager_2;

void IOManager_CancelTask(void* a_manager, QueuedReference* a_object, uint32_t a_flags);

void ModelLoader_CancelReferenceHelper(ModelLoader* a_this, TESObjectREFR* apRef, const uint32_t* ahRef, QueuedReference* apTask)
{
    ObjectPtr spqueuedReference(apTask);
    bool moved = false;
    {
        BSAutoWriteLock locker(&a_this->lock);
        if (!spqueuedReference.ptr)
            a_this->pending.Find(*ahRef, spqueuedReference);
        if (spqueuedReference.ptr) {
            a_this->active.Remove(*ahRef);
            moved = true;
        }
    }
    if (moved) {
        IOManager_CancelTask(pIOManager_2, spqueuedReference.ptr, 0);
        if (apRef)
            apRef->eModelState = 3;
    }
}
}   // namespace ns_ModelLoader_CancelReferenceHelper

// @f4 0x1400e5a70  shared/fileio/ModelLoader.cpp:1038
namespace ns_QueuedTree_QueueModels {
// src: PC_PDB_2019 0x1400e5a70

extern __declspec(thread) int32_t etMemContextS;
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;

struct ContextScope {
    int32_t iPrevious;

    ContextScope(int32_t aiContext) : iPrevious(etMemContextS) {
        etMemContextS = aiContext;
    }
    ~ContextScope() {
        etMemContextS = iPrevious;
    }
};



class TESForm {
public:
    virtual ~TESForm();
    uint64_t SourceFiles_pArray;
    uint32_t uiFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1B;
    uint32_t unk1C;

    bool HasDistantFlag() const {
        return (uiFormFlags >> 6) & 1;
    }
};

class QueuedFile;

class TESModel {
public:
    virtual ~TESModel();
    void QueueChildData(QueuedFile* apFile, unsigned int auiArg) const;
    uint64_t cModel_pData;
};

class TESBoundObject : public TESForm {
public:
    uint8_t unk20[0x48];
};

class TESObjectTREE : public TESBoundObject, public TESModel {
public:
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t unk30[0xB0];
    TESObjectTREE* pObject;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct HandleEntry {
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct SmartPtr : NiPointer<TESObjectREFR> {
    using NiPointer<TESObjectREFR>::operator=;
};

inline bool ResolveHandle(const unsigned int* apHandle, SmartPtr& arOut)
{
    unsigned int uiHandle = *apHandle;
    if (uiHandle == 0) {
        arOut = nullptr;
        return false;
    }
    unsigned int uiIndex = uiHandle & 0x1FFFFF;
    unsigned int uiAge = uiHandle & 0x3E00000;
    HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    TESObjectREFR* pObj = rEntry.pObject ? static_cast<TESObjectREFR*>(rEntry.pObject) : nullptr;
    arOut = pObj;
    if ((rEntry.uiFlags & 0x3E00000) != uiAge || (rEntry.uiFlags & 0x4000000) == 0) {
        arOut = nullptr;
        return false;
    }
    return arOut.m_pObject != nullptr;
}

struct ArgsType {
    int32_t eLODFadeMult;
    uint32_t uiUnk04;
    uint8_t bFlag0 : 1;
    uint8_t bFlag1 : 1;
    uint8_t bFlag2 : 1;
    uint8_t bFlag3 : 1;
    uint8_t bFlag4 : 1;
    uint8_t bFlag5 : 1;

    ArgsType(int32_t aeLOD)
        : eLODFadeMult(aeLOD), uiUnk04(0),
          bFlag0(1), bFlag1(0), bFlag2(1), bFlag3(1), bFlag4(0), bFlag5(1) {}
};

class QueuedFile {
public:
    virtual ~QueuedFile();
    uint8_t unk08[0x38];
    int32_t iContext;
    uint8_t unk44[0x7C];
    uint32_t uiCount;
    uint32_t unkC4;
    uint32_t unkC8;
    uint32_t unkCC;
    uint32_t uiFirstHandle;
    uint8_t unkD4[0x234];
    uint32_t uiRefHandle;
};

class QueuedReference : public QueuedFile {
public:
};

class QueuedTree : public QueuedReference {
public:
    virtual void QueueModels();
    void QueueModel(TESModel* apModel, const ArgsType& arArgs);
};

int32_t TES_GetLODMult(TESBoundObject* apObject);
bool TESObjectREFR_GetVisibleDistant(const TESObjectREFR* apRef);
void TESModelDB_TESQueuedHandles_AddRequest(QueuedReference* apHandles, TESModel* apModel, const ArgsType& arArgs);

inline void QueuedTree::QueueModel(TESModel* apModel, const ArgsType& arArgs)
{
    uint32_t uiPrevCount = uiCount;
    TESModelDB_TESQueuedHandles_AddRequest(this, apModel, arArgs);
    if (uiPrevCount < uiCount) {
        uiFirstHandle = uiPrevCount;
    }
}

// src: PC_PDB_2019 0x1400e5a70
void QueuedTree::QueueModels()
{
    ContextScope kScope(iContext);

    uint32_t hRef = uiRefHandle;
    SmartPtr spref;
    ResolveHandle(&hRef, spref);

    if (spref) {
        TESObjectTREE* pTree = spref->pObject;
        pTree->QueueChildData(this, ModelLoader_uiTextureLoadLevel);

        int32_t eLOD = TES_GetLODMult(pTree);
        bool bDistant = TESObjectREFR_GetVisibleDistant(spref);
        if (!bDistant) {
            TESObjectTREE* pBase = spref->pObject;
            if (pBase && pBase->cFormType == 0x1B && pBase->HasDistantFlag()) {
                bDistant = true;
            }
        }
        if (bDistant) {
            eLOD = 6;
        }

        QueueModel(pTree, ArgsType(eLOD));
    }
}
}   // namespace ns_QueuedTree_QueueModels

// @f4 0x1400e5be0  shared/fileio/ModelLoader.cpp:1093
namespace ns_QueuedTree_DoAttach {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: RTTI (NiRTTI: the run-time type record of a scene graph class)
class NiRTTI
{
public:
    const char* m_pcName;       // 00
    const NiRTTI* m_pkBaseRTTI; // 08
};

// The type records of the two tree node classes.
extern const NiRTTI BSTreeNode_ms_RTTI;     // src: reasoned name (BSTreeNode::ms_RTTI)
extern const NiRTTI BSLeafAnimNode_ms_RTTI;     // src: reasoned name (BSLeafAnimNode::ms_RTTI)

// src: RTTI (NiObject; its NiRefObject base is folded in)
// src: modding-community layout (GetRTTI in virtual slot 2)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI (NiAVObject; only its NiObject base is needed here)
class NiAVObject : public NiObject
{
};


// The tree manager singleton.
extern BSTreeManager* BSTSingletonSDMBase_pinstanceS_BSTreeManager;   // src: PC_PDB_2019 (BSTreeManager::pinstanceS)

// src: RTTI (QueuedReference; its base classes are folded in, the members before 308 are not used here)
class QueuedReference
{
public:
    virtual ~QueuedReference();

protected:
    void DoAttach3D();                              // src: PC_PDB_2019 0x1400e20c0

    // src: reasoned name (the handle of the reference, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetRefHandle() const { return hRef; }

public:
    uint64_t iKey;                    // 008
    uint64_t pLeft;                    // 010
    uint64_t pRight;                    // 018
    uint64_t ppRoot;                    // 020
    uint64_t uiParentAndBlack;                    // 028
    uint64_t unk030;                    // 030
    uint64_t unk038;                    // 038
    uint64_t unk040;                    // 040
    uint64_t spParent_m_pObject;                    // 048
    uint64_t pChildren;                    // 050
    uint64_t unk058;                    // 058
    uint64_t unk060;                    // 060
    uint64_t unk068;                    // 068
    uint64_t pNext;                    // 070
    uint64_t unk078;                    // 078
    uint64_t unk080;                    // 080
    uint64_t unk088;                    // 088
    uint64_t unk090;                    // 090
    uint64_t unk098;                    // 098
    uint64_t unk0a0;                    // 0a0
    uint64_t unk0a8;                    // 0a8
    uint64_t unk0b0;                    // 0b0
    uint64_t unk0b8;                    // 0b8
    uint64_t unk0c0;                    // 0c0
    uint64_t unk0c8;                    // 0c8
    uint64_t unk0d0;                    // 0d0
    uint64_t unk0d8;                    // 0d8
    uint64_t unk0e0;                    // 0e0
    uint64_t unk0e8;                    // 0e8
    uint64_t unk0f0;                    // 0f0
    uint64_t unk0f8;                    // 0f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    uint64_t unk178;                    // 178
    uint64_t unk180;                    // 180
    uint64_t unk188;                    // 188
    uint64_t unk190;                    // 190
    uint64_t unk198;                    // 198
    uint64_t unk1a0;                    // 1a0
    uint64_t unk1a8;                    // 1a8
    uint64_t unk1b0;                    // 1b0
    uint64_t unk1b8;                    // 1b8
    uint64_t unk1c0;                    // 1c0
    uint64_t unk1c8;                    // 1c8
    uint64_t unk1d0;                    // 1d0
    uint64_t unk1d8;                    // 1d8
    uint64_t unk1e0;                    // 1e0
    uint64_t unk1e8;                    // 1e8
    uint64_t unk1f0;                    // 1f0
    uint64_t unk1f8;                    // 1f8
    uint64_t unk200;                    // 200
    uint64_t unk208;                    // 208
    uint64_t unk210;                    // 210
    uint64_t unk218;                    // 218
    uint64_t unk220;                    // 220
    uint64_t unk228;                    // 228
    uint64_t unk230;                    // 230
    uint64_t unk238;                    // 238
    uint64_t unk240;                    // 240
    uint64_t unk248;                    // 248
    uint64_t unk250;                    // 250
    uint64_t unk258;                    // 258
    uint64_t unk260;                    // 260
    uint64_t unk268;                    // 268
    uint64_t unk270;                    // 270
    uint64_t unk278;                    // 278
    uint64_t unk280;                    // 280
    uint64_t unk288;                    // 288
    uint64_t unk290;                    // 290
    uint64_t unk298;                    // 298
    uint64_t unk2a0;                    // 2a0
    uint64_t unk2a8;                    // 2a8
    uint64_t unk2b0;                    // 2b0
    uint64_t unk2b8;                    // 2b8
    uint64_t unk2c0;                    // 2c0
    uint64_t unk2c8;                    // 2c8
    uint64_t unk2d0;                    // 2d0
    uint64_t unk2d8;                    // 2d8
    uint64_t unk2e0;                    // 2e0
    uint64_t unk2e8;                    // 2e8
    uint64_t unk2f0;                    // 2f0
    uint64_t unk2f8;                    // 2f8
    uint64_t unk300;                    // 300
    BSPointerHandle<TESObjectREFR> hRef;            // 308
    NiAVObject* p3D;                                // 310
};

// src: PC_PDB_2019 (QueuedTree; 0x328 bytes)
class QueuedTree : public QueuedReference
{
public:
    virtual void DoAttach();
};

// src: PC_PDB_2019 0x1400e5be0
void QueuedTree::DoAttach()
{
    // Q14: the handle is copied first by the by-value getter; the member handed straight to the lookup is
    // passed by its address and compiles to different code (no copy of the handle on the stack).
    // The reference this tree is queued for, if it still exists.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(GetRefHandle()));
    if (spref) {
        // Hand the loaded tree to the tree manager by its exact node class.
        NiAVObject* pTree = p3D;
        if (pTree) {
            if (pTree->GetRTTI() == &BSTreeNode_ms_RTTI)
                BSTSingletonSDMBase_pinstanceS_BSTreeManager->AddSkinnedTree((BSTreeNode*)pTree);
            else if (pTree->GetRTTI() == &BSLeafAnimNode_ms_RTTI)
                BSTSingletonSDMBase_pinstanceS_BSTreeManager->AddTree((BSLeafAnimNode*)pTree);
        }
        // Attach the loaded model to the reference.
        DoAttach3D();
    }
}
}   // namespace ns_QueuedTree_DoAttach

// @f4 0x1400e5eb0  shared/fileio/ModelLoader.cpp:1191
namespace ns_QueuedActor_QueueModels {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};





class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown08;   // meaning unknown
    uint32_t uiUnknown10;   // meaning unknown
    uint32_t uiUnknown14;   // meaning unknown
    uint16_t usUnknown18;   // meaning unknown
    uint8_t ucFormType;     // +0x1A, 0x41 is an actor
    uint8_t ucUnknown1B;    // meaning unknown
    uint32_t uiUnknown1C;   // meaning unknown
};

class Actor;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

enum IO_TASK_PRIORITY : uint8_t
{
    IO_TASK_PRIORITY_UNKNOWN
};

class AIProcess;

class Actor : public TESObjectREFR
{
public:
    void PreloadPermanentMagic();

    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    AIProcess* pProcess;   // +0x300 (name is a guess)
};

class AIProcess
{
public:
    void QueueBodyPartData(const Actor& arActor, IO_TASK_PRIORITY aePriority);
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// Base of QueuedActor; only the fields this function reads are named.
class QueuedReference
{
protected:
    virtual void QueueModels();

public:
    uint32_t uiUnknown08;   // meaning unknown
    uint16_t usUnknown0C;   // meaning unknown
    uint8_t ucUnknown0E;    // meaning unknown
    IO_TASK_PRIORITY ePriority;   // +0x0F (name is a guess)
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    int32_t iMemoryContext;   // +0x40 (name is a guess)
    uint32_t uiUnknown44;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    uint64_t uiUnknown300;   // meaning unknown
    BSPointerHandle<TESObjectREFR> hRef;   // +0x308 (name is a guess)
    uint32_t uiUnknown30C;   // meaning unknown
};

class QueuedActor : public QueuedReference
{
protected:
    virtual void QueueModels();
};

// src: PC_PDB_2019 0x1400e5eb0
void QueuedActor::QueueModels()
{
    MemoryContextScope kContext(iMemoryContext);

    NiPointer<TESObjectREFR> spref;
    BSPointerHandle<TESObjectREFR> hRefCopy(hRef);
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRefCopy, spref);
    Actor* pActor = 0;
    if (spref)
        pActor = spref->ucFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
    if (pActor)
    {
        pActor->PreloadPermanentMagic();
        AIProcess* pProcess = pActor->pProcess;
        if (pProcess)
            pProcess->QueueBodyPartData(*pActor, ePriority);
    }
    QueuedReference::QueueModels();
}
}   // namespace ns_QueuedActor_QueueModels

// @f4 0x1400e5fe0  shared/fileio/ModelLoader.cpp:1318
namespace ns_QueuedCharacter_BackgroundClone {
// src: PC_PDB_2019 0x1400e5fe0
// QueuedCharacter::BackgroundClone (Shared/FileIO/ModelLoader.cpp): clones the queued reference on the loader thread,
// then attaches the head parts with the reference and its 3D published to this thread.

extern __declspec(thread) uint32_t etMemContextS;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};



// src: PC_PDB_2019 (NiPointer<T> over a BSHandleRefObject count)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    // Takes over a reference the caller already holds.
    struct Adopt {};
    NiPointer(T* p, Adopt) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The shared map's name for NiPointer<TESObjectREFR> as filled by the handle lookup.
// (a reference the caller then owns)
struct SmartPtr
{
    SmartPtr() : pObject(0) {}
    TESObjectREFR* pObject;
};

// src: shared symbol map (BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer)
bool ResolveHandle(const unsigned int* phHandle, SmartPtr& arspObject);

// The reference a handle points to, or none.
inline NiPointer<TESObjectREFR> GetSmartPointer(uint32_t hHandle)
{
    SmartPtr spObject;
    ResolveHandle(&hHandle, spObject);
    return NiPointer<TESObjectREFR>(spObject.pObject, NiPointer<TESObjectREFR>::Adopt());
}

extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;   // the reference whose 3D this thread is building
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;      // that 3D

// src: PC_PDB_2019 (QueuedReference, reduced)
class QueuedReference
{
public:
    virtual ~QueuedReference();

protected:
    virtual bool BackgroundClone();

public:
    char m_pad08[0x40 - 0x08];
    uint32_t uiMemoryContext;              // 40
    char m_pad44[0x308 - 0x44];
    uint32_t hRef;                         // 308
    NiAVObject* p3D;                       // 310
};

class QueuedActor : public QueuedReference
{
};

// src: PC_PDB_2019 (QueuedCharacter)
class QueuedCharacter : public QueuedActor
{
public:
    virtual bool BackgroundClone();
    void AttachHeadParts();
};

bool QueuedCharacter::BackgroundClone()
{
    MemoryContextScope scope(uiMemoryContext);
    bool bResult = QueuedReference::BackgroundClone();
    if (bResult && p3D)
    {
        NiPointer<TESObjectREFR> spref(GetSmartPointer(hRef));
        NiAVObject* pClone3D = p3D;
        TESObjectREFR_pBackgroundLoadingRef = spref;
        TESObjectREFR_pBackgroundLoading3D = pClone3D;
        AttachHeadParts();
        TESObjectREFR_pBackgroundLoadingRef = 0;
        TESObjectREFR_pBackgroundLoading3D = 0;
    }
    return bResult;
}
}   // namespace ns_QueuedCharacter_BackgroundClone

// @f4 0x1400e6250  shared/fileio/ModelLoader.cpp:1262
namespace ns_QueuedCharacter_QueueModels {
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};


class TESNPC;
class QueuedReference;

enum IO_TASK_PRIORITY {};
enum RESET_3D_FLAGS {};

class BipedAnim {
public:
    ~BipedAnim();
    void QueueBipedParts(IO_TASK_PRIORITY aePriority, QueuedReference* apQueued);
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (arOther.pObject)
            _InterlockedIncrement(&arOther.pObject->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};


template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) { this->uiHandle = arOther.uiHandle; }
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    char pad30[0xe0 - 0x30];
    TESNPC* pObjectReference;       // e0
};

struct SmartPtr {
    SmartPtr() : pObject(0) {}
    ~SmartPtr()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    TESObjectREFR* operator->() const { return pObject; }
    operator TESObjectREFR*() const { return pObject; }
    TESObjectREFR* pObject;
};

__declspec(noalias) bool ResolveHandle(const unsigned int* apHandle, SmartPtr& arSmartPointer);

class AIProcess {
public:
    bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
    void ClearAll3DUpdateFlags();
};

struct ActorRuntimeData {
    char pad00[0x10];
    uint32_t uiFlags;
    bool QSkinFlag() const { return (uiFlags >> 13) & 1; }
};


struct TESRace {
    char pad00[0x1a0];
    uint32_t Data_iFlags;
    bool QHeadFlag() const { return (Data_iFlags >> 1) & 1; }
};

class TESNPC {
public:
    void InitParts(TESObjectREFR* apRef, const BSTSmartPointer<BipedAnim>& arBiped, bool abUpdate);
    char pad00[0x1b8];
    TESRace* pRace;
};

class ModelLoader {
public:
    void QueueHead(BSPointerHandle<TESObjectREFR> ahRef, NiPointer<QueuedHead>& arHead, IO_TASK_PRIORITY aePriority, QueuedFile* apFile);
};
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
inline ModelLoader* GetModelLoader() { return BSTSingletonSDMBase_pinstanceS_ModelLoader; }

void CreateBipedAnim(BSTSmartPointer<BipedAnim>& arBiped, TESObjectREFR* apRef);

class QueuedReference {
public:
    virtual ~QueuedReference();
    char pad08[0x7];
    uint8_t cPriority;            // 0f
    char pad10[0x30];
    uint32_t uiMemContext;        // 40
    char pad44[0x308 - 0x44];
    BSPointerHandle<TESObjectREFR> hRef; // 308
    char pad30c[0x328 - 0x30c];
};

class QueuedActor : public QueuedReference {
protected:
    virtual void QueueModels();
};

class QueuedCharacter : public QueuedActor {
protected:
    virtual void QueueModels();
public:
    NiPointer<QueuedHead> spQueuedHead;   // 328
};

// src: PC_PDB_2019 0x1400e6250
void QueuedCharacter::QueueModels()
{
    MemoryContextScope scope(uiMemContext);
    SmartPtr spref;
    uint32_t handle = hRef.uiHandle;
    ResolveHandle(&handle, spref);
    if (spref) {
        TESNPC* pnpc = spref->pObjectReference;
        BSTSmartPointer<BipedAnim> spbipedAnim((*(BSTSmartPointer<BipedAnim>& (**)(TESObjectREFR*))(*(int64_t*)spref.pObject + 0x510))(spref));
        if (!spbipedAnim)
            CreateBipedAnim(spbipedAnim, spref);
        if (spbipedAnim) {
            bool bupdate = false;
            Actor* pactor = spref->cFormType == 0x41 ? (Actor*)spref.pObject : 0;
            ActorRuntimeData* pdata = *(ActorRuntimeData**)((char*)pactor + 0xb8);
            if (pdata && pdata->QSkinFlag()) {
                if (!(*(void* (**)(Actor*))(*(int64_t*)pactor + 0x460))(pactor)) {
                    if (pactor->UpdateSkyCellSkin())
                        bupdate = true;
                }
            }
            AIProcess* pprocess = *(AIProcess**)((char*)pactor + 0x300);
            if (pprocess && pprocess->Get3DUpdateFlag((RESET_3D_FLAGS)0x40))
                bupdate = true;
            pnpc->InitParts(spref, spbipedAnim, bupdate);
            spbipedAnim->QueueBipedParts((IO_TASK_PRIORITY)cPriority, this);
            if (*(AIProcess**)((char*)pactor + 0x300) && !(*(AIProcess**)((char*)pactor + 0x300))->Get3DUpdateFlag((RESET_3D_FLAGS)0x20))
                (*(AIProcess**)((char*)pactor + 0x300))->ClearAll3DUpdateFlags();
            if (pnpc->pRace->QHeadFlag() && !(*(void* (**)(TESObjectREFR*))(*(int64_t*)spref.pObject + 0x408))(spref)) {
                IO_TASK_PRIORITY epriority = (IO_TASK_PRIORITY)cPriority;
                GetModelLoader()->QueueHead(spref->GetHandle(), spQueuedHead, epriority, (QueuedFile*)this);
            }
        }
        QueuedActor::QueueModels();
    }
}
}   // namespace ns_QueuedCharacter_QueueModels

// @f4 0x1400e67a0  shared/fileio/ModelLoader.cpp:1666
namespace ns_UpdateSecondaryQueueCallback {
// A background task. Its holders count it, and the last one to let go deletes it.
class IOTask
{
public:
    virtual ~IOTask();
    virtual void GetDescription();
    virtual void Run();
    virtual void Finish();
    virtual void Cancel();
    virtual void Process();
    virtual void PostProcess();   // 0x30

    unsigned int DecRef()
    {
        unsigned int uiCount = _InterlockedDecrement(&uiRefCount);
        if (!uiCount)
            delete this;
        return uiCount;
    }

    unsigned char pad_0008[0x28];
    long          uiRefCount;   // 0x30
};

// Reference-counted pointer.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    // Q14: the pointer is cleared after the release. With the store there, the release of an already empty
    // pointer is only dropped once the frame has been laid out, which leaves the home slot ahead of the
    // pointer unused, as in the game.
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRef();
        m_pObject = 0;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;   // 0x0
};

namespace IOManager
{
    // Tasks that have finished on the loader threads and wait for the main thread.
    class ProcessQueue
    {
    public:
        // Hands out the next waiting task, or clears the pointer when none is left.
        void Pop(NiPointer<IOTask>& arTask);
    };
}

class ModelLoader
{
public:
    bool UpdateReferencesToQueue();

    unsigned char           pad_0000[0x80];
    IOManager::ProcessQueue SecondaryQueue;   // 0x80
};

// ModelLoader* pinstanceS
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;

namespace
{
    // src: PC_PDB_2019 0x1400e67a0
    // Post-processes every task waiting in the loader's secondary queue, then has the loader bring its
    // queued references up to date.
    // Q14: the block is the body of ModelLoader::UpdateAttachDistant3DQueue (0x1400e47b0), which the game
    // expands here; that function always answers true, so "!= false" stands for the "&&" with its result.
    bool UpdateSecondaryQueueCallback()
    {
        ModelLoader* pLoader = BSTSingletonSDMBase_pinstanceS_ModelLoader;
        {
            NiPointer<IOTask> spTask;
            for (pLoader->SecondaryQueue.Pop(spTask); spTask; pLoader->SecondaryQueue.Pop(spTask))
                spTask->PostProcess();
        }
        return BSTSingletonSDMBase_pinstanceS_ModelLoader->UpdateReferencesToQueue() != false;
    }
}
}   // namespace ns_UpdateSecondaryQueueCallback

// @f4 0x1400e7130  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Add_char {
// Appends a BSFixedString built from a C string to an owner's string array and returns the new element's index.

class BSFixedString
{
public:
    BSFixedString(const char* a_string);

    void* data;
};

struct FixedStringArrayOwner
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    BSTArrayHeapAllocator stringsAllocator;
    BSTArrayBase strings;
};

void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Reserve(FixedStringArrayOwner* a_owner);

int BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Add_char(FixedStringArrayOwner* a_owner, const char* aP0)
{
    void* slot = BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Reserve(a_owner);
    new (slot) BSFixedString(aP0);
    return a_owner->strings.size - 1;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Add_char

// @f4 0x1400e7490  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_QueuedReference {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool Is3DCritical() const;              // src: PC_PDB_2019 0x1403f6d20

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0   // src: reasoned name (the value given to references whose 3D is critical)
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    // src: PC_PDB_2019 0x1400f8b00
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPoint);
};

// The game's TES singleton.
extern TES* tes_2;     // src: reasoned name (the TES singleton)

// src: RTTI (QueuedReference; its IOTask base, which owns the virtual functions, the count and the priority, is
// folded in)
// src: reasoned name (the priority is a byte at 0f, changed through virtual slot 7)
class QueuedReference
{
public:
    virtual ~QueuedReference();                             // 00
    virtual void GetDescription();                                   // 01
    virtual void Run();                                   // 02
    virtual void Finish();                                   // 03
    virtual void Cancel();                                   // 04
    virtual void Process();                                   // 05
    virtual void PostProcess();                                   // 06
    virtual void SetPriority(IO_TASK_PRIORITY aePriority);  // 07

    long m_uiRefCount;          // 08
    uint8_t state;              // 0c
    uint8_t unk0d;              // 0d
    uint8_t unk0e;              // 0e
    uint8_t priority;           // 0f
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
enum ForEachResult
{
    Continue = 1                // src: reasoned name (go on with the next element)
};
}

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::PriorityUpdater: holds the cell whose references are critical)
struct PriorityUpdater
{
    const TESObjectCELL* pCell;     // 00

    // Q14: the call operator is forced inline; written as a plain in-class member it stays an out-of-line call
    // and the for-each comes out at less than half its size.
    __forceinline BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahRef,
                                                        const NiPointer<QueuedReference>& aspQueuedRef) const
    {
        // Look the reference up by its handle; the second holder drops the reference at the end.
        NiPointer<TESObjectREFR> pref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, pref);
        TESObjectCELL* pRefCell = pref ? pref->parentCell : 0;
        BSScopedHandleRef<TESObjectREFR> spref(pref);
        if (pRefCell) {
            IO_TASK_PRIORITY eOldPriority = (IO_TASK_PRIORITY)aspQueuedRef->priority;
            // A reference in the updater's cell whose 3D is critical gets the top priority; any other one gets
            // the priority of its cell.
            // Q14: the priority is set on both branches; preset to the top priority and changed on the second
            // branch only, the top priority gets a saved register of its own.
            IO_TASK_PRIORITY ePriority;
            if (pRefCell == pCell && spref->Is3DCritical())
                ePriority = IO_TASK_PRIORITY_CRITICAL;
            else
                ePriority = tes_2->GetCellPriority(pRefCell, 0);
            // Requeue the entry only when its priority changes.
            if (eOldPriority != ePriority)
                aspQueuedRef->SetPriority(ePriority);
        }
        return BSContainer::Continue;
    }
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key,Value,BSTScatterTableDefaultKVStorage>: key 0, value 08, chain link 10)
// src: modding-community layout (a slot is free while its chain link is empty)
template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,KVStorage,HashPolicy,Allocator,8>)
template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, KVStorage> EntryType;
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>; 0x28 bytes, the entries at 20)
// src: modding-community layout (the BSTScatterTableKernel members)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType EntryType;

    // src: reasoned name (walks the used slots; it stops at the end of the slot array)
    struct const_iterator
    {
        const_iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        const EntryType& operator*() const { return *pEntry; }
        const EntryType* operator->() const { return pEntry; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    // src: reasoned name (the first used slot, or no slot when the table has no slot array)
    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pTable) {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            // Q14: the search for the first used slot stops through a found flag; the plain
            // 'while (entry < end && entry is free) ++entry;' is compiled with its test moved to the bottom.
            bool bFound = false;
            while (!bFound && it.pEntry < it.pEnd) {
                if (it.pEntry->pNext)
                    bFound = true;
                else
                    ++it.pEntry;
            }
        }
        return it;
    }

    // src: reasoned name (one past the last slot, or no slot when the table has no slot array)
    const_iterator end() const
    {
        EntryType* pEnd = pTable ? pTable + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(const F& aFunctor) const;

    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    EntryType* pTable;          // 20
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<RefHandle, NiPointer<QueuedReference>, BSTScatterTableDefaultKVStorage> QueuedRefEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<RefHandle, NiPointer<QueuedReference>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefHandle>,
    BSTScatterTableHeapAllocator<QueuedRefEntry>, 8> > QueuedRefTable;

// src: PC_PDB_2019 0x1400e7490
// Calls the functor with the handle and the queued reference of every used slot of the table.
template <>
template <>
void QueuedRefTable::ForEachImpl<PriorityUpdater>(const PriorityUpdater& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        // Q14: the handle is copied into a local before the call; passed straight from the slot, the lookup
        // reads it in place and the code differs.
        RefHandle hKey = it->key;
        aFunctor(hKey, it->value);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_QueuedReference

// @f4 0x1400ea190  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_dtor {
class ScrapHeap;

class BSTObjectArenaScrapAllocBase
{
public:
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* pHeap;   // guess: name
};

class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
public:
    void Deallocate(void* apMemory) const;
};




// Queued I/O work; ModelLoader passes a QueuedReference to IOManager::CancelTask as an IOTask.
class IOTask
{
public:
    virtual ~IOTask();

    long DecRefCount()
    {
        long iCount = _InterlockedDecrement(&iRefCount);
        if (iCount == 0)
            delete this;
        return iCount;
    }

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    long iRefCount;         // guess: name
};

class QueuedModel : public IOTask
{
};

class QueuedReference : public QueuedModel
{
};


template <class T, class U>
class BSPointerHandle
{
public:
    uint32_t iHandle;   // guess: name
};

template <unsigned int N, unsigned int M> class BSUntypedPointerHandle;

namespace
{
    // An entry of the cancel list; field names are guesses from their types.
    struct CancelRefData
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
        NiPointer<TESObjectREFR> spRef;
        NiPointer<QueuedReference> spQueuedRef;
    };
}

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];   // a page holds N objects before its next-page link
        Page* pNext;
    };

    ~BSTObjectArena() { Clear(true); }

    void RemoveHeadPage(bool abFreeMemory)
    {
        Page* pNext = pHead->pNext;
        if (pHead == pCurr)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = reinterpret_cast<char*>(pNext);
        }
        if (abFreeMemory)
        {
            this->Deallocate(pHead);
        }
        else
        {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = pNext;
    }

    void ClearFront(bool abFreeMemory)
    {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= reinterpret_cast<char*>(pHead->aItems + N))
            RemoveHeadPage(abFreeMemory);
        --Size;
    }

    void Clear(bool abFreeMemory)
    {
        while (Size)
            ClearFront(abFreeMemory);
        while (pHead)
            RemoveHeadPage(abFreeMemory);
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFreeMemory)
        {
            while (pAvail)
            {
                Page* pNext = pAvail->pNext;
                this->Deallocate(pAvail);
                pAvail = pNext;
            }
        }
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1400ea190
template BSTObjectArena<CancelRefData, BSTObjectArenaScrapAlloc, 128>::~BSTObjectArena();
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_dtor

// @f4 0x1400ea2f0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_dtor {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The base of the scrap-heap page allocators: holds the heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // BSFixedString::~BSFixedString  // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    void* data;
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// Frees every item and page.  src: PC_PDB_2019 0x1400ea2f0
template <>
BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_dtor

// @f4 0x1400eaa30
namespace ns_BSFaceGenPendingHeadData_dtor {
class TESNPC;




namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;
    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {};

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType;

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;


namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            T* pE = this->pEntry;
            if (pE) {
                DB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pE)) {
                    pDB->ReleaseQueue.Push(pE);
                }
            }
        }
    };
}

typedef BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;


class __declspec(novtable) BSFaceGenPendingHeadData : public QueuedFile {
public:
    virtual ~BSFaceGenPendingHeadData();
    TESNPC* pNPC;
    uint64_t hActor;
    ModelHandle hFaceGenGeom;
    NiPointer<BSFaceGenNiNode> spFaceNode;
    bool bChargen;
    bool bPrepareForShaders;
    bool bCreated;
    bool bCustomizationPending;
    bool bForceBake;
    bool bUpdateBodyTint;
};

// src: PC_PDB_2019 0x1400eaa30
BSFaceGenPendingHeadData::~BSFaceGenPendingHeadData() {
}
}   // namespace ns_BSFaceGenPendingHeadData_dtor

// @f4 0x1400eaba0  bsmain/BSQueuedResourceCollection.h:117
namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSTextureDB_2 {
class NiTexture;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
        ~HandleEntry();
    };
};

// src: PC_PDB_2019 0x1400eaba0
template <>
BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>::HandleEntry::~HandleEntry() {}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSTextureDB_2

// @f4 0x1400ebb00  shared/fileio/ModelLoader.cpp:2145
namespace ns_PriorityUpdater_operator_call {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool Is3DCritical() const;              // src: PC_PDB_2019 0x1403f6d20

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0   // src: reasoned name (the value given to references whose 3D is critical)
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    // src: PC_PDB_2019 0x1400f8b00
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPoint);
};

// The game's TES singleton.
extern TES* tes_2;     // src: reasoned name (the TES singleton)

// src: RTTI (QueuedReference; its IOTask base, which owns the virtual functions, the count and the priority, is
// folded in)
// src: reasoned name (the priority is a byte at 0f, changed through virtual slot 7)
class QueuedReference
{
public:
    virtual ~QueuedReference();                             // 00
    virtual void GetDescription();                                   // 01
    virtual void Run();                                   // 02
    virtual void Finish();                                   // 03
    virtual void Cancel();                                   // 04
    virtual void Process();                                   // 05
    virtual void PostProcess();                                   // 06
    virtual void SetPriority(IO_TASK_PRIORITY aePriority);  // 07

    long m_uiRefCount;          // 08
    uint8_t state;              // 0c
    uint8_t unk0d;              // 0d
    uint8_t unk0e;              // 0e
    uint8_t priority;           // 0f
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
enum ForEachResult
{
    Continue = 1                // src: reasoned name (go on with the next element)
};
}

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::PriorityUpdater: holds the cell whose references are critical)
struct PriorityUpdater
{
    const TESObjectCELL* pCell;     // 00

    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahRef,
                                          const NiPointer<QueuedReference>& aspQueuedRef) const;
};
}

// src: PC_PDB_2019 0x1400ebb00
BSContainer::ForEachResult PriorityUpdater::operator()(const BSPointerHandle<TESObjectREFR>& ahRef,
                                                       const NiPointer<QueuedReference>& aspQueuedRef) const
{
    // Q14: the result is declared and set to the top priority before the lookup; declared after the cell is
    // read (or inside the branch) the zero and the cell trade their saved registers.
    IO_TASK_PRIORITY ePriority = IO_TASK_PRIORITY_CRITICAL;
    // Look the queued reference up by its handle.
    // Q14: the lookup fills a plain pointer and a second holder takes over the release; the cell is read from
    // the plain pointer before that holder is declared. With the holder declared first (or one holder handed
    // straight to the lookup) the null reference skips straight to the end, and the code differs from the game's.
    NiPointer<TESObjectREFR> pref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, pref);
    TESObjectCELL* pRefCell = pref ? pref->parentCell : 0;
    BSScopedHandleRef<TESObjectREFR> spref(pref);
    if (pRefCell) {
        IO_TASK_PRIORITY eOldPriority = (IO_TASK_PRIORITY)aspQueuedRef->priority;
        // A reference in the updater's cell whose 3D is critical keeps the top priority; any other one gets
        // the priority of its cell.
        if (pRefCell != pCell || !spref->Is3DCritical())
            ePriority = tes_2->GetCellPriority(pRefCell, 0);
        // Requeue the entry only when its priority changes.
        if (eOldPriority != ePriority)
            aspQueuedRef->SetPriority(ePriority);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PriorityUpdater_operator_call

// @f4 0x1400ed720  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTextureDB_48 {
class NiTexture;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? aLocal : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x1400ed720
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<48> >::Clear(bool abFreeMemory) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTextureDB_48

// @f4 0x1400edc60  shared/extradata/ExtraDataList.h:1841
namespace ns_ExtraDataList_ClearFurnitureEntryData {
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
void BaseExtraList_RemoveExtra_uchar(void* object, uint8_t value);

struct LockScope {
    LockScope(void* lock) : held(lock) {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~LockScope() {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }
    void* held;
};

struct ExtraDataList {
    uint64_t unk00;
    uint64_t ExtraData_pHead;
    uint64_t ExtraData_ppTail;
    uint64_t ExtraData_pFlags;
    uint64_t ExtraRWLock;
    void ClearFurnitureEntryData();
};

void ExtraDataList::ClearFurnitureEntryData()
{
    LockScope scope(&ExtraRWLock);
    BaseExtraList_RemoveExtra_uchar(&ExtraData_pHead, 0xd4);
}
}   // namespace ns_ExtraDataList_ClearFurnitureEntryData

// @f4 0x1400edd10  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_ModelDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct RingQueue;
void* RingQueuePop(RingQueue* queue);

struct SpinWait
{
    uint32_t count;

    SpinWait() : count(0) {}

    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock
{
    uint32_t value;

    void Lock()
    {
        SpinWait spinWait;
        while (_InterlockedCompareExchange((long*)&value, 1, 0) != 0) {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange((long*)&value, 0);
    }
};

struct SimpleLocker
{
    BSNonReentrantSpinLock* lock;

    SimpleLocker(BSNonReentrantSpinLock* target) : lock(target) { lock->Lock(); }
    ~SimpleLocker()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct Resource
{
    uint32_t unk00;     // 00
    uint32_t unk04;     // 04
    uint32_t RefCount_Value;     // 08
    uint32_t flags;     // 0C

    uint32_t GetState() const { return flags & 0x70000000; }
    bool IsReady() const
    {
        uint32_t state = GetState();
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }

};

struct Task
{
    void* unk00;                    // 00
    void* unk08;                    // 08
    void* unk10;                    // 10
    Task* next;           // 18
    void* unk20;                    // 20
    void* unk28;                    // 28
    Task** slot;          // 30
    Resource* resource;   // 38
};

enum
{
    kTableSize = 0x2000,
    kTableMask = kTableSize - 1
};

struct RingQueue
{
    Task* buffer[kTableSize];         // 00000
    __declspec(align(128)) uint32_t readIndex;  // 10000
    __declspec(align(128)) uint32_t reserved;   // 10080
    __declspec(align(128)) uint32_t writeIndex; // 10100
};

struct Manager
{
    Task* table[kTableSize];      // 00000
    Task* pending[4][kTableSize]; // 10000
    RingQueue queue;              // 50000
    Task* unk60180[0x6050];       // 60180
    BSNonReentrantSpinLock lock;                        // 90400
    uint32_t unk90404;                      // 90404
    void* unk90408[0x12];                   // 90408
    Task* removed;                // 90498
    uint32_t count;                         // 904A0

    void BSResource_Streamer_ScheduleRequest_ModelDB(Task* task);
    bool BSResource_Streamer_ConsumeToSchedule_ModelDB(Task** deferred);
};

bool Manager::BSResource_Streamer_ConsumeToSchedule_ModelDB(Task** appDeadHead)
{
    SimpleLocker locker(&lock);
    bool inserted = false;
    Task* task = (Task*)RingQueuePop(&queue);
    while (task) {
        _mm_mfence();
        Resource* resource = task->resource;
        if (resource && resource->IsReady()) {
            BSResource_Streamer_ScheduleRequest_ModelDB(task);
            uint32_t index = (uint32_t)((uintptr_t)task->resource >> 4) & kTableMask;
            uint32_t found = kTableSize;
            for (uint32_t probes = kTableSize; found == kTableSize && probes; --probes) {
                Task* entry = table[index];
                if (!entry || entry == removed) {
                    found = index;
                }
                index = (index * 5 + 1) & kTableMask;
            }

            inserted = true;
            Task** slot = &table[found];
            task->slot = slot;
            *slot = task;
            ++count;
        } else {
            task->next = *appDeadHead;
            *appDeadHead = task;
        }
        task = (Task*)RingQueuePop(&queue);
    }
    return inserted;
}
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_ModelDB

// @f4 0x1400ede80  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_TRI {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_TRI(void* queue);
extern void BSResource_Streamer_ScheduleRequest_TRI(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* aTable[0x400];
    uint8_t padTable[0x8000];
    uint8_t kQueue[0x7400];
    LightLock kLock;
    uint8_t padLock[0x94];
    StreamRequest* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1400ede80
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(kLock);
    bool bScheduled = false;

    for (StreamRequest* pReq = BSTLocklessQueue_PtrMultiProdCons_Next_TRI(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next_TRI(kQueue)) {
        _mm_mfence();
        Entry* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_TRI(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3ff);
                uint32_t slot = 0x400;
                uint32_t probes = 0x400;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3ff;
                    --probes;
                } while (slot == 0x400);
                bScheduled = true;
                StreamRequest** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_TRI

// @f4 0x1400edff0  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_NiTexture {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_NiTexture(void* queue);
extern void BSResource_Streamer_ScheduleRequest_NiTexture(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* aTable[0x800];
    uint8_t padTable[0x10000];
    uint8_t kQueue[0xe400];
    LightLock kLock;
    uint8_t padLock[0x94];
    StreamRequest* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1400edff0
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(kLock);
    bool bScheduled = false;

    for (StreamRequest* pReq = BSTLocklessQueue_PtrMultiProdCons_Next_NiTexture(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next_NiTexture(kQueue)) {
        _mm_mfence();
        Entry* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_NiTexture(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x7ff);
                uint32_t slot = 0x800;
                uint32_t probes = 0x800;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x7ff;
                    --probes;
                } while (slot == 0x800);
                bScheduled = true;
                StreamRequest** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_NiTexture

// @f4 0x1400ee320  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTextureDB_2 {
namespace BSTextureDB { struct DBTraits; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_NiTexture(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x22700];
    struct {
        ReleaseQueue Buckets[64];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 63;
            BSResource_EntryQueue_Push_NiTexture(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    ReleaseState* state = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                        state->ReleaseQueueData.Push(released, 63);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>::HandleEntry TextureHandleEntry;

template <>
// src: PC_PDB_2019 0x1400ee320
void BSTArray<TextureHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    TextureHandleEntry* items = static_cast<TextureHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    TextureHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~TextureHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_BSTextureDB_2

// @f4 0x1400ee6d0  bsresource/BSResourceEntryDB.h:1569
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_Force {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
private:
    const char* text;
};

struct TextureEntry {
    void* texture;
    uint32_t referenceCount;
    uint32_t control;
};

struct TextureHandle {
    TextureEntry* entry;
};

struct TextureLoadOptions {
    uint32_t loadLevel;
    bool cubeMap;
    bool replicateCubeMap;
    bool ddx;
    bool srgb;
    bool allowDegrade;

    TextureLoadOptions()
        : loadLevel(0), cubeMap(false), replicateCubeMap(false), ddx(false),
          srgb(false), allowDegrade(true)
    {
    }
};

struct TextureLoadArguments {
    TextureLoadOptions options;
    BSFixedString entryName;
};

struct TextureStreamer {};

struct TextureDBBase {
    uint64_t streamerState[32];
    TextureStreamer streamer;
};

struct TextureDB {
    uint64_t entryCacheState[32];
    TextureDBBase database;
};

TextureEntry* BSResource_Streamer_PopMatchingEntry_NiTexture(TextureStreamer*, const TextureEntry*, TextureLoadArguments&);
bool BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB(TextureDBBase*, TextureEntry*, const TextureLoadArguments&, bool);

enum TextureLoadResult {
    kLoadSuccess = 0,
    kLoadFailed = 1
};

TextureLoadResult BSResource_EntryDB_BSTextureDB_DBTraits_Force(TextureDB* db, const TextureHandle& arHandle)
{
    TextureLoadResult result = kLoadSuccess;
    TextureEntry* entry = arHandle.entry;
    const uint32_t state = entry->control & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u) {
        TextureDBBase& database = db->database;
        {
            TextureLoadArguments arguments;
            if (BSResource_Streamer_PopMatchingEntry_NiTexture(&database.streamer, entry, arguments))
                BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB(&database, entry, arguments, false);
        }

        const uint32_t loadedState = entry->control & 0x70000000u;
        if (loadedState != 0x30000000u && loadedState != 0x40000000u)
            result = kLoadFailed;
    }
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_Force

// @f4 0x1400ef830  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

class NiTexture;

namespace BSTextureDB {
struct DBTraits {
    typedef NiPointer<NiTexture> DataType;
    class ArgsType {
    public:
        uint32_t uiLoadLevel;
        bool bIsCubeMap;
        bool bReplicateCubeMap;
        bool bIsDDX;
        bool bIsSRGB;
        bool AllowDegrade;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BSTextureDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[17568];
    EntryBucketQueue<EntryType, 64> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1400ef830
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BSTextureDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB

// @f4 0x1400ef9a0  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_ModelDB {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource


namespace BGSCombinedCellGeometryDB {
class LoadTask;
namespace ModelDB {
struct DBTraits {
    struct StorageType {
        NiPointer<NiNode> spNode;
        NiPointer<LoadTask> spOwner;
    };
    typedef StorageType DataType;
    struct ArgsType {
        uint64_t baseArgs[2];
        NiPointer<LoadTask> spOwner;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace ModelDB
}  // namespace BGSCombinedCellGeometryDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[73888];
    EntryBucketQueue<EntryType, 4> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1400ef9a0
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BGSCombinedCellGeometryDB::ModelDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_ModelDB

// @f4 0x1400efb10  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_TRI {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

namespace BSFaceGenDB {
namespace TRI {
class TriData;
struct DBTraits {
    typedef BSTSmartPointer<TriData> DataType;
    struct ArgsType {
        BSFixedString WrinkleMapPath;
        uint32_t uiBaseVertexCount;
        bool bHair;
        bool bOverrideBaseVertexCount;
        bool bHasWrinkleData;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace TRI
}  // namespace BSFaceGenDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[8864];
    EntryBucketQueue<EntryType, 32> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1400efb10
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BSFaceGenDB::TRI::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_TRI

// @f4 0x1400f1cd0  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_ModelDB {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits { struct StorageType { uint64_t unk00; }; struct ArgsType { uint8_t unk00[0x18]; ~ArgsType(); }; }; } }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> {
public:
    uint8_t unk00[0x90700];
    EntryBucketQueue<TargetEntry, 4> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x10200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_ModelDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_ModelDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x10000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x10200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x1400f1cd0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 4096>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 4096>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_ModelDB

// @f4 0x1400f1d90  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_TRI {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

class TaskObject;

struct ObjectHolder
{
    TaskObject* object;
};

struct PoolSlot
{
    uint8_t unk00[0x38];
    TaskObject* object;  // 38
};

struct SlotName
{
    BSFixedString name;  // 00
    uint64_t unk08;      // 08
    BSFixedString path;  // 10
};

struct SlotFreeList
{
    uint8_t unk0000[0x2200];

    void BSTLocklessQueue_PtrMultiProdCons_Add_TRI(PoolSlot* slot);
};

struct PendingQueue
{
    uint8_t unk00[0x18];

    void BSResource_EntryQueue_Push_TRI(TaskObject* object);
};

struct PendingQueueRing
{
    PendingQueue queues[32];  // 00
    uint32_t frame;           // 300
};

struct QueueManager
{
    uint8_t unk00000[0x11700];
    PendingQueueRing pendingQueues;  // 11700
};

extern QueueManager* BSTSingletonSDMBase_pinstanceS_TRI;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TaskObject* object);

struct SlotPool
{
    uint8_t unk0000[0x2000];
    PoolSlot slots[0x288];   // 2000
    SlotFreeList freeList;   // c200
    SlotName names[0x288];   // e400

    void BSResource_Streamer_ReleaseRequest_BSTSmartPointer(PoolSlot* slot);
};

// Releases a slot: clears its object, destroys its names, returns it to the free list and
// queues the object on the previous frame's queue.
void SlotPool::BSResource_Streamer_ReleaseRequest_BSTSmartPointer(PoolSlot* apReq)
{
    ObjectHolder held = { apReq->object };
    apReq->object = 0;
    uint32_t index = static_cast<uint32_t>(apReq - slots);
    names[index].~SlotName();
    freeList.BSTLocklessQueue_PtrMultiProdCons_Add_TRI(apReq);
    if (held.object)
    {
        QueueManager* manager = BSTSingletonSDMBase_pinstanceS_TRI;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(held.object))
        {
            PendingQueueRing& ring = manager->pendingQueues;
            uint32_t previous = ring.frame + 31;
            const uint32_t* frame = &previous;
            ring.queues[*frame & 31].BSResource_EntryQueue_Push_TRI(held.object);
        }
    }
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_TRI

// @f4 0x1400f1e50  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_NiTexture {
class NiTexture;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x4200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs[2];
        BSFixedString NameText;
    };
    uint8_t unk00[0x4000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x4200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x1400f1e50
template <>
void BSResource::Streamer<BSResource::TargetHandle, 1024>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_NiTexture

// @f4 0x1400f2120  bsresource/bsresourcestreamer.h:298
namespace ns_BSResource_Streamer_ReleaseRequestList_NiTexture {
class NiTexture;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x4200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs[2];
        BSFixedString NameText;
    };
    uint8_t unk00[0x4000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x4200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x1400f2120
template <>
void BSResource::Streamer<BSResource::TargetHandle, 1024>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_NiTexture

// @f4 0x1400f3cb0  shared/fileio/ModelLoader.cpp:189
namespace ns_QueuedHead_TryCompleteTask {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSHandleRefObject {
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

class TESObjectREFR;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    Interface::GetSmartPointer(aHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};


class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase() throw();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const throw();
};

class TESNPC
{
public:

    char pad000[0x160];
    IKeywordFormBase kKeywords;
};



extern const TESNPC* TESNPC_GetRootFaceNPC(const TESNPC* self) throw();  // TESNPC::GetRootFaceNPC

namespace BSFaceGenUtils
{
    void ApplyGeneticsToActor(const TESNPC& arNPC1, const TESNPC& arNPC2, TESNPC& arFaceNPC, TESNPC* apBaseNPC) throw();
}

class BSFaceGenManager
{
public:
    static bool CheckNPCUsesPreCalcFace(TESNPC* apNPC) throw();
};

extern BGSKeyword* PlayerChildKeyword_pForm;
extern TESNPC* PlayerSpouseFemale_pForm;
extern TESNPC* PlayerSpouseMale_pForm;
extern Actor* pPlayer_2;

class BSFaceGenPendingHeadData
{
public:
    virtual ~BSFaceGenPendingHeadData() throw();
protected:
    bool UpdateLoadState() throw();
public:

    char pad008[0x58];
    TESNPC* pNPC;                    // 60
    ObjectRefHandle hRef;            // 68
    char pad06c[0x17];
    bool bCancelled;                 // 83
    bool bFaceChanged;               // 84
    char pad085[0x3];
};

class QueuedHead : public BSFaceGenPendingHeadData
{
public:
    virtual bool TryCompleteTask();

    bool bGeneticsApplied;
    bool bCustomMorphsApplied;
};

// src: PC_PDB_2019 0x1400f3cb0
bool QueuedHead::TryCompleteTask()
{
    ScopedMemoryContext scope(0x4d);
    BSPointerHandleSmartPointer<RefManager> spref(hRef);
    TESNPC* pBaseNPC = pNPC;
    if (spref.m_pObject && pBaseNPC)
    {
        if (!bGeneticsApplied)
        {
            if (pBaseNPC->kKeywords.HasKeyword(PlayerChildKeyword_pForm, 0))
            {
                TESNPC* pMale = PlayerSpouseFemale_pForm;
                TESNPC* pFemale = PlayerSpouseMale_pForm;
                const TESNPC* pFaceNPC = TESNPC_GetRootFaceNPC(pBaseNPC);
                if (pMale && pFemale && pFaceNPC)
                {
                    if (pPlayer_2->GetSex() == 0)
                        BSFaceGenUtils::ApplyGeneticsToActor(*pFemale, *pMale, const_cast<TESNPC&>(*pFaceNPC), pBaseNPC);
                    else
                        BSFaceGenUtils::ApplyGeneticsToActor(*pMale, *pFemale, const_cast<TESNPC&>(*pFaceNPC), pBaseNPC);
                    bFaceChanged = true;
                }
            }
            bGeneticsApplied = true;
        }
        if (!bCustomMorphsApplied)
        {
            if (!BSFaceGenManager::CheckNPCUsesPreCalcFace(pBaseNPC))
                bFaceChanged = true;
            bCustomMorphsApplied = true;
        }
        return UpdateLoadState();
    }
    return bCancelled || !spref.m_pObject;
}
}   // namespace ns_QueuedHead_TryCompleteTask

// @f4 0x1429a7a20  shared/fileio/ModelLoader.cpp:136
namespace ns_init_fLODBoundRadiusMult {
// src: PC_PDB_2019 0x1429a7a20: fLODBoundRadiusMult. One definition, two functions: its dynamic initializer 0x1429a7a20 and its atexit
// destructor 0x142b55430.
SettingT<INISettingCollection> fLODBoundRadiusMult("fLODBoundRadiusMult:LOD", 10.0f);
}   // namespace ns_init_fLODBoundRadiusMult

// @f4 0x1429a7a90  shared/fileio/ModelLoader.cpp:137
namespace ns_init_fLODFadeOutPercent {
// src: PC_PDB_2019 0x1429a7a90: fLODFadeOutPercent. One definition, two functions: its dynamic initializer 0x1429a7a90 and its atexit
// destructor 0x142b55470.
SettingT<INISettingCollection> fLODFadeOutPercent("fLODFadeOutPercent:LOD", 0.6f);
}   // namespace ns_init_fLODFadeOutPercent

// @f4 0x142b55430
namespace ns_atexit_fLODBoundRadiusMult {
// src: PC_PDB_2019 0x1429a7a20: fLODBoundRadiusMult. One definition, two functions: its dynamic initializer 0x1429a7a20 and its atexit
// destructor 0x142b55430.
SettingT<INISettingCollection> fLODBoundRadiusMult("fLODBoundRadiusMult:LOD", 10.0f);
}   // namespace ns_atexit_fLODBoundRadiusMult

// @f4 0x142b55470
// src: PC_PDB_2019 0x1429a7a90: fLODFadeOutPercent. One definition, two functions: its dynamic initializer 0x1429a7a90 and its atexit
// destructor 0x142b55470.
SettingT<INISettingCollection> fLODFadeOutPercent("fLODFadeOutPercent:LOD", 0.6f);
