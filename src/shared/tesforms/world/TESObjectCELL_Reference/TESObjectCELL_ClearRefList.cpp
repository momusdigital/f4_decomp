#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "OBJ_REFR.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <memory>
#include "BSNonReentrantSpinLock.h"
#include "shared/HandleManager.h"
#include "shared/TESDataHandler.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESFullName.h"

// src: PC_PDB_2019 0x1403df670 (function name); src: PDB 1.10.155 (class, member, method and parameter names, layouts)
// The kit ships TESObjectCELL's bases but no TESObjectCELL header: a private stand-in is used (flag-only debt;
// see the note). TESObjectREFR likewise (the kit header declares no virtual list).

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class NiAVObject;
class LOADED_REF_DATA;
class BGSInventoryList;
template <class T> class BSTArrayIterator;
template <int I0, int I1> class BSUntypedPointerHandle;
template <class T0> class NiPointer;


// src: PDB 1.10.155 (class template: the array iterator over NiPointer<TESObjectREFR>)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator() : pCurrent(0) {}
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& arOther) { if (this != &arOther) pCurrent = arOther.pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }
    T* operator->() const { return pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin, RemoveFast and Clear as the game's
// own copies have them; the kit's BSTArray_inst.h declares the class empty, so the members the game inlines are
// written here over the kit base types)
template <class T, class TAllocator>
class BSTArray2 : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()));
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pCurrent - static_cast<T*>(this->QBuffer()));
        RemoveFast(uiIndex);
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(this->QBuffer()) + uiIndex);
    }
    void RemoveFast(unsigned int auiIndex)
    {
        unsigned int uiCount = 1;
        const unsigned int uiAfter = size - auiIndex - 1;
        if (uiAfter < uiCount)
            uiCount = uiAfter;
        static_cast<T*>(this->QBuffer())[auiIndex].~T();
        MoveItems(this->QBuffer(), auiIndex, size - uiCount, uiCount, sizeof(T));
        --size;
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
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (bases, the constructor, the members used, at their offsets, static members, the size, 0xf0, gaps named by their offset)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    TESObjectCELL();

    static const unsigned int uiTypeID;
    static const TESObjectCELL* pOptWorldSearchCell;
    static TESWorldSpace* pOptWorldFound;
    static int iNodeCullFlags;
    static SettingT<GameSettingCollection> sDefaultCellName;
    static SettingT<GameSettingCollection> fSeenDataUpdateRadius;
    static SettingT<GameSettingCollection> iHoursToClearCorpses;
    static SettingT<GameSettingCollection> iHoursToRespawnCell;
    static SettingT<GameSettingCollection> iHoursToRespawnCellCleared;
    static SettingT<GameSettingCollection> fSkyCellRefProcessDistanceMult;
    static SettingT<GameSettingCollection> sDefaultInteriorCubeMapName;
    static float fLodFadeTime;
    static float fLodFadeThreshold;
    static float fLodFadeInThreshold;
    static float fLodFadeOutThreshold;
    static bool bLoadingTempData;
    static BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > AutoWaterReflectList;
    static BSNonReentrantSpinLock AutoWaterListLock;
    static const unsigned int uiMAX_CELL_NAME_LENGTH;
    static const unsigned int sMaxHeightXYGranularity;

    void ClearRefList();
    void RemoveObstaclesAndDoors();
    bool GetPersistentCell() const;

private:
    void CellRefLockEnter();
    void CellRefLockLeave();

public:
    unsigned char unknown030[0x10];
    unsigned short sCellFlags;
    unsigned char unknown042[0x2e];
    BSTArray2<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    unsigned char unknown088[0x68];
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = apObject;
            if (m_pObject) m_pObject->IncRefCount();
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator!=(T* pObject) const { return m_pObject != pObject; }
    T* m_pObject;
};

// src: PDB 1.10.155 (the class's bases and members; the size, 0x110). GetRefPersists and GetHandle are the game's
// out-of-line members; SetParentCell is the virtual at +0x5f8.
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // TESObjectREFR's new virtuals in the PDB's order (slots 74-191); SetParentCell is slot 191 (+0x5f8) and
    // the Get3D pair sits at slots 139-140 in descending order. The unnamed slots are unknown<offset>.
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void* unknown260();
    virtual void* unknown268();
    virtual void* unknown270();
    virtual void* unknown278();
    virtual void* unknown280();
    virtual void* unknown288();
    virtual void* unknown290();
    virtual void* unknown298();
    virtual void* unknown2a0();
    virtual void* unknown2a8();
    virtual void* unknown2b0();
    virtual void* unknown2b8();
    virtual void* unknown2c0();
    virtual void* unknown2c8();
    virtual void* unknown2d0();
    virtual void* unknown2d8();
    virtual void* unknown2e0();
    virtual void* unknown2e8();
    virtual void* unknown2f0();
    virtual void* unknown2f8();
    virtual void* unknown300();
    virtual void* unknown308();
    virtual void* unknown310();
    virtual void* unknown318();
    virtual void* unknown320();
    virtual void* unknown328();
    virtual void* unknown330();
    virtual void* unknown338();
    virtual void* unknown340();
    virtual void* unknown348();
    virtual void* unknown350();
    virtual void* unknown358();
    virtual void* unknown360();
    virtual void* unknown368();
    virtual void* unknown370();
    virtual void* unknown378();
    virtual void* unknown380();
    virtual void* unknown388();
    virtual void* unknown390();
    virtual void* unknown398();
    virtual void* unknown3a0();
    virtual void* unknown3a8();
    virtual void* unknown3b0();
    virtual void* unknown3b8();
    virtual void* unknown3c0();
    virtual void* unknown3c8();
    virtual void* unknown3d0();
    virtual void* unknown3d8();
    virtual void* unknown3e0();
    virtual void* unknown3e8();
    virtual void* unknown3f0();
    virtual void* unknown3f8();
    virtual void* unknown400();
    virtual void* unknown408();
    virtual void* unknown410();
    virtual void* unknown418();
    virtual void* unknown420();
    virtual void* unknown428();
    virtual void* unknown430();
    virtual void* unknown438();
    virtual void* unknown440();
    virtual void* unknown448();
    virtual void* unknown450();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void* unknown468();
    virtual void* unknown470();
    virtual void* unknown478();
    virtual void* unknown480();
    virtual void* unknown488();
    virtual void* unknown490();
    virtual void* unknown498();
    virtual void* unknown4a0();
    virtual void* unknown4a8();
    virtual void* unknown4b0();
    virtual void* unknown4b8();
    virtual void* unknown4c0();
    virtual void* unknown4c8();
    virtual void* unknown4d0();
    virtual void* unknown4d8();
    virtual void* unknown4e0();
    virtual void* unknown4e8();
    virtual void* unknown4f0();
    virtual void* unknown4f8();
    virtual void* unknown500();
    virtual void* unknown508();
    virtual void* unknown510();
    virtual void* unknown518();
    virtual void* unknown520();
    virtual void* unknown528();
    virtual void* unknown530();
    virtual void* unknown538();
    virtual void* unknown540();
    virtual void* unknown548();
    virtual void* unknown550();
    virtual void* unknown558();
    virtual void* unknown560();
    virtual void* unknown568();
    virtual void* unknown570();
    virtual void* unknown578();
    virtual void* unknown580();
    virtual void* unknown588();
    virtual void* unknown590();
    virtual void* unknown598();
    virtual void* unknown5a0();
    virtual void* unknown5a8();
    virtual void* unknown5b0();
    virtual void* unknown5b8();
    virtual void* unknown5c0();
    virtual void* unknown5c8();
    virtual void* unknown5d0();
    virtual void* unknown5d8();
    virtual void* unknown5e0();
    virtual void* unknown5e8();
    virtual void* unknown5f0();
    virtual void SetParentCell(TESObjectCELL* apCell);
    bool GetRefPersists() const; // TESObjectREFR::GetRefPersists (src: PDB 1.10.155)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    uint8_t unknown0b8[0x48];
    uint8_t spExtraList[0x8];
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
    uint8_t unknown10c[0x4];
};


// src: PDB 1.10.155 (the handle manager interface: Destroy)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static void Destroy(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle);
};

namespace DeferredDeleter
{
    void Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRef);
}

// src: PDB 1.10.155 (the persistence manager's promote lock guard; size 1)
struct BGSDynamicPersistenceManager
{
    struct RefPromoteAutoLock
    {
        RefPromoteAutoLock();
        ~RefPromoteAutoLock();
        uint8_t unknown000;
    };
};


extern TESObjectREFR* TESObjectREFR_pPlayerRefr; // TESObjectREFR::pPlayerRefr (src: PDB 1.10.155)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler; // the data handler singleton instance (src: PDB 1.10.155); read through its placeholder

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator used here)
enum MEM_CONTEXT
{
    MC_GAME_CELL = 0x67
};

// src: PDB 1.10.155 (the member and the four methods): the thread's memory-context guard: Enter saves the
// thread-local context and sets the new one, Leave puts the saved one back
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x1403df670
void TESObjectCELL::ClearRefList()
{
    AutoMemContext memContext(MC_GAME_CELL, true, __FILE__, __LINE__);
    CellRefLockEnter();
    RemoveObstaclesAndDoors();
    {
        BGSDynamicPersistenceManager::RefPromoteAutoLock promoteautolock;
        BSTArrayIterator<NiPointer<TESObjectREFR> > iter = ReferencesA.begin();
        while (ReferencesA.size != 0)
        {
            TESObjectREFR* pRef = iter->getPtr(); // read again after the removal calls
            if (pRef)
                pRef->IncRefCount();
            iter = ReferencesA.RemoveFast(iter);
            if (pRef)
            {
                if (pRef != TESObjectREFR_pPlayerRefr)
                {
                    bool bClearingData = false;
                    if (GetPersistentCell() && BSTSingletonSDMBase_pinstanceS_TESDataHandler && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData)
                        bClearingData = true;
                    if (pRef->GetRefPersists() && !(sCellFlags & 1) && !bClearingData)
                    {
                        if (GetPersistentCell())
                        {
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(pRef->GetHandle());
                        }
                        else
                        {
                            pRef->SetParentCell(0);
                        }
                    }
                    else
                    {
                        pRef->SetParentCell(0);
                        DeferredDeleter::Add(pRef->GetHandle());
                    }
                }
                else
                {
                    pRef->SetParentCell(0);
                }
                pRef->DecRefCount();
            }
        }
    }
    ReferencesA.Clear(true);
    CellRefLockLeave();
}
