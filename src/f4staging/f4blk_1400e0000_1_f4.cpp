// src/f4staging/f4blk_1400e0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x1400e1500
namespace f4m_1400e1500 {
class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};

template<class T> class NiPointer
{
public:
    NiPointer(T* object = 0) { Attach(object); }
    NiPointer(const NiPointer& other) { Attach(other.ptr); }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    operator T*() const { return ptr; }
private:
    void Attach(T* object) { if (object) object->IncRefCount(); ptr = object; }
    T* ptr;
};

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
}   // namespace f4m_1400e1500

// @f4 0x1400e15e0
namespace f4m_1400e15e0 {
int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class TESForm
{
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void vfunc48();
    virtual void vfunc49();
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void vfunc52();
    virtual void vfunc53();
    virtual void vfunc54();
    virtual void vfunc55();
    virtual void vfunc56();
    virtual void vfunc57();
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

struct SmartPtr_14000ac90
{
    TESObjectREFR* m_pObject;

    SmartPtr_14000ac90(TESObjectREFR* apObject = 0)
        : m_pObject(apObject)
    {
    }

    ~SmartPtr_14000ac90()
    {
        if (m_pObject)
        {
            static_cast<BSHandleRefObject*>(m_pObject)->DecRefCount();
        }
    }

    SmartPtr_14000ac90& operator=(TESObjectREFR* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                static_cast<BSHandleRefObject*>(apObject)->IncRefCount();
            }
            TESObjectREFR* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                static_cast<BSHandleRefObject*>(pOld)->DecRefCount();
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

extern HandleEntry DAT_1438cd030[];

inline bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arSmartPointer)
{
    uint32_t uiHandle = *apHandle;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1fffff;
        uint32_t uiAge = uiHandle & 0x3e00000;
        HandleEntry* pEntry = &DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<TESObjectREFR*>(pEntry->m_pObject);
        uint32_t uiEntryMeta = pEntry->m_uiNextFreeEntry;
        if (((uiEntryMeta >> 26) & 1) == 0 ||
            (uiEntryMeta & 0x3e00000) != uiAge ||
            (static_cast<uint32_t>(static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount) >> 11) != uiIndex)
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

extern FormTypeInfo DAT_1436d67d8[];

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

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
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
            SmartPtr_14000ac90 spref;
            ResolveHandle_14000ac90(&uiHandle, spref);
            if (spref.m_pObject)
            {
                const char* pTypeName = DAT_1436d67d8[spref.m_pObject->m_pObjectReference->m_cFormType].pName;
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
}   // namespace f4m_1400e15e0

// @f4 0x1400e16d0
namespace f4m_1400e16d0 {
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

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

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

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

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

extern TES* DAT_145aa4288;   // the TES singleton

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

extern __declspec(thread) uint32_t DAT_146a8c6d4;   // the thread's texture load level

class ModelLoader
{
public:
    // Sets the thread's texture load level and returns the previous one.
    unsigned int SetTextureLoadLevel(unsigned int auiLevel)
    {
        unsigned int uiOldLevel = DAT_146a8c6d4;
        DAT_146a8c6d4 = auiLevel;
        return uiOldLevel;
    }
};

extern ModelLoader* DAT_1458cee90;   // ModelLoader::pinstanceS

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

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
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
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
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class FixedLengthMemoryManagementPol;

template <class T, int N, class Policy>
class BSStringT
{
private:
    // Names inferred from the fixed-capacity storage and its length fields.
    T cBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

enum IO_TASK_PRIORITY
{
};

enum BS_TASK_STATE
{
};

class IOTask
{
public:
    virtual ~IOTask();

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
            if (DAT_145aa4288->CanAttach3D(spref) && !spref->TESObjectREFR::Get3D()) {
                bool bQueueAnimations = CreateAnimationGraph(spref);
                unsigned int uiLevel = GetDesiredDegradeLevel(spref->data.Location, 0.0f);
                unsigned int uiOldLevel = DAT_1458cee90->SetTextureLoadLevel(uiLevel);
                NiTexture::SetLoadLevel(uiLevel);
                spCloned3D = spref->Load3D(true);
                NiTexture::SetLoadLevel(uiOldLevel);
                DAT_1458cee90->SetTextureLoadLevel(uiOldLevel);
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
}   // namespace f4m_1400e16d0

// @f4 0x1400e1950
namespace f4m_1400e1950 {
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

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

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

extern __declspec(thread) uint32_t DAT_146a8c6d4;   // the thread's texture load level

class ModelLoader
{
public:
    // Sets the thread's texture load level and returns the previous one.
    unsigned int SetTextureLoadLevel(unsigned int auiLevel)
    {
        unsigned int uiOldLevel = DAT_146a8c6d4;
        DAT_146a8c6d4 = auiLevel;
        return uiOldLevel;
    }
};

extern ModelLoader* DAT_1458cee90;   // ModelLoader::pinstanceS

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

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
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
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
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class FixedLengthMemoryManagementPol;

template <class T, int N, class Policy>
class BSStringT
{
private:
    // Names inferred from the fixed-capacity storage and its length fields.
    T cBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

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
        return (uiCapacity & 0x80000000u) ? static_cast<const void*>(&kData) : kData.pHeapBuffer;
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
        unsigned int uiOldLevel = DAT_146a8c6d4;
        DAT_1458cee90->SetTextureLoadLevel(GetDesiredDegradeLevel(spref->data.ptPosition, 0.0f));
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
        DAT_1458cee90->SetTextureLoadLevel(uiOldLevel);
    }
}
}   // namespace f4m_1400e1950
