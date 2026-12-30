// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include <new>
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "types/ScrapHeap.h"
#include "types/LOADED_REF_DATA.h"
#include "types/INTERIOR_DATA.h"
#include "types/TESObjectLAND.h"
#include "types/NavMeshArray.h"

// @f4 0x1403b8680  shared/tesforms/world/TESObjectCELL.cpp:6069
namespace ns_TESObjectCELL_PickRandomTeleportDoorInSpace {

class TESForm : public BaseFormComponent {
public:
    virtual ~TESForm();
};

class TESObjectCELL;
class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetPersistentCell() const;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

typedef BSTArray<TESObjectREFR*, BSScrapArrayAllocator> TeleportDoorArray;

struct RandomTeleportDoorVisitor {
    TESForm* destination;
    TeleportDoorArray* matches;
};

// src: reasoned name; visits cell references with the destination and result array.
extern "C" uint32_t TESObjectCELL_ForEachReference_PickRandomTeleportDoorInSpaceFunctor(TESObjectCELL* cell, const RandomTeleportDoorVisitor& visitor);
// src: PC_PDB_2019 0x1403c4720; Locker::Lock receives the enclosing cell.
extern "C" void TESObjectCELL_CellRefLockEnter(TESObjectCELL* cell);

namespace BSRandom {
    int Int(int first, int last);
}

class TESObjectCELL : public TESForm {
public:
    static TESObjectREFR* PickRandomTeleportDoorInSpace(TESForm* source, TESForm* destination,
                                                       TESObjectREFR** lastDoor);

private:
    uint8_t precedingReferenceLock[0xb8];
    BSSpinLock referenceLock;
};

// src: PC_PDB_2019 0x1403b8680
TESObjectREFR* TESObjectCELL::PickRandomTeleportDoorInSpace(TESForm* apDoorSpace, TESForm* apTargetSpace,
                                                           TESObjectREFR** appOutBackUp) {
    TESObjectREFR* choice = nullptr;
    if (apDoorSpace && apTargetSpace && appOutBackUp && apDoorSpace != apTargetSpace) {
        TeleportDoorArray doorA;
        TESObjectCELL* interior = dynamic_cast<TESObjectCELL*>(apDoorSpace);
        TESObjectCELL* cell = nullptr;
        if (interior) {
            cell = interior;
        } else if (TESWorldSpace* world = dynamic_cast<TESWorldSpace*>(apDoorSpace)) {
            if (world->GetPersistentCell()) {
                cell = world->GetPersistentCell();
            }
        }
        TESObjectCELL_CellRefLockEnter(cell);
        RandomTeleportDoorVisitor func = {apTargetSpace, &doorA};
        TESObjectCELL_ForEachReference_PickRandomTeleportDoorInSpaceFunctor(cell, func);
        cell->referenceLock.Unlock();
        if (doorA.GetSize()) {
            choice = doorA[BSRandom::Int(0, doorA.GetSize())];
        }
    }
    return choice;
}
}   // namespace ns_TESObjectCELL_PickRandomTeleportDoorInSpace

// @f4 0x1403bb660  shared/tesforms/world/TESObjectCELL.cpp:7644
namespace ns_TESObjectCELL_ChangeWorldSpace {
class TESObjectCELL;
class TESWorldSpace;
class TESForm;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, InitialReserve and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    TESObjectCELL* GetPersistentCell() const;
    TESForm* GetStartingWorldOrCell();
};

// The base of every form.  src: PC_PDB_2019 (TESForm layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t ucPad1B;
    uint32_t uiPad1C;
};


// BSTSmartPointer<ExtraDataList>.  src: PC_PDB_2019
class Unknown_ExtraListPtr {
public:
    ExtraDataList* operator->() const { return pObject; }

    ExtraDataList* pObject;
};

class Actor;

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, spExtraList at 0x100)
class TESBoundObject;
class BGSInventoryList;
class TESObjectREFR : public TESForm {
public:
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void Unk260();
    virtual void Unk268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual bool GetFullLODRef();

    Actor* AsActor();

    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* pSinksA_pBuffer;
    void* unk70;
    void* unk78;
    void* pPendingRegistersA_pBuffer;
    void* unk88;
    void* unk90;
    void* pPendingUnregistersA_pBuffer;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESBoundObject* data_pObjectReference;
    void* unke8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown_ExtraListPtr spExtraList;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

// Form type 0x41 is an actor.
inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
class Unknown_RefPtr {
public:
    Unknown_RefPtr(TESObjectREFR* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    Unknown_RefPtr(const Unknown_RefPtr& o) : m_pObject(o.m_pObject)
    {
        TESObjectREFR* p = o.m_pObject;
        if (p) {
            p->kRefObject.IncRefCount();
        }
        m_pObject = p;
    }
    ~Unknown_RefPtr()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    operator TESObjectREFR*() const { return m_pObject; }

    TESObjectREFR* m_pObject;
};

// A BSScrapArray<NiPointer<TESObjectREFR> >.  src: PC_PDB_2019 BSScrapArray
class Unknown_RefArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_RefArray(uint32_t reserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, reserve, sizeof(Unknown_RefPtr));
    }
    ~Unknown_RefArray()
    {
        if (pBuffer) {
            Unknown_RefPtr* item = static_cast<Unknown_RefPtr*>(pBuffer);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~Unknown_RefPtr();
                ++item;
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    Unknown_RefPtr& operator[](uint32_t index) { return static_cast<Unknown_RefPtr*>(pBuffer)[index]; }
};

// src: PC_PDB_2019 TESWorldSpace
class TESWorldSpace {
public:
    TESObjectCELL* GetPersistentCell() const;
    void RemovePersistentRef(TESObjectREFR* apRef);
    void RemoveFromSky(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (UpdateUnlockedReferenceOwner)
void UpdateUnlockedReferenceOwner(void* apOwner, void* apRef);

// A cell.  src: PC_PDB_2019 TESObjectCELL (ReferencesA at 0x70, kSpinLock at 0xc0, pWorldSpace at 0xc8)
class TESObjectCELL : public TESForm {
public:
    void CellRefLockExit() { kSpinLock.Unlock(); }

    void ChangeWorldSpace(TESWorldSpace* apWorld);

    void* unk20;
    void* strFullName_StringData_pData;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArrayHeapAllocator ReferencesAllocator;
    BSTArrayBase ReferencesA;
    void* spAutoWater;
    void* unk90;
    void* unk98;
    void* unka0;
    void* WaterSet_pTerminator;
    void* unkb0;
    void* WaterSet_pTable;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;

private:
    void CellRefLockEnter();
};

// Moves an exterior cell to another worldspace: the persistent references of the old worldspace's persistent cell
// leave the old worldspace, except those still shown in its sky, which are removed from the sky instead.
// src: PC_PDB_2019 0x1403bb660
void TESObjectCELL::ChangeWorldSpace(TESWorldSpace* apWorld)
{
    if (!(sCellFlags & 1)) {
        TESWorldSpace* pOldWorld = pWorldSpace;
        if (pOldWorld != apWorld) {
            bool bRemoveFromSky = (iFormFlags >> 13) & 1;
            pWorldSpace = apWorld;
            if (pOldWorld && apWorld) {
                Unknown_RefArray removeFromSkyArray(16);
                CellRefLockEnter();
                for (int32_t i = ReferencesA.size - 1; i >= 0; --i) {
                    TESObjectREFR* pRef = static_cast<TESObjectREFR**>(ReferencesAllocator.data)[i];
                    if (pRef) {
                        Unknown_RefPtr spRef(pRef);
                        if (pRef->spExtraList->GetPersistentCell() == pOldWorld->GetPersistentCell()) {
                            if (bRemoveFromSky && !pRef->AsActor() && !pRef->GetFullLODRef() && pRef->spExtraList->GetStartingWorldOrCell() != reinterpret_cast<TESForm*>(apWorld)) {
                                Unknown_Functor functor;
                                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                                functor.allocator = &removeFromSkyArray;
                                uint32_t index = removeFromSkyArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), removeFromSkyArray.uiAllocSize, sizeof(Unknown_RefPtr));
                                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                                if (index != 0xffffffff) {
                                    Unknown_RefPtr* slot = &removeFromSkyArray[index];
                                    if (slot) {
                                        new (slot) Unknown_RefPtr(spRef);
                                    }
                                }
                            } else {
                                pOldWorld->RemovePersistentRef(pRef);
                                UpdateUnlockedReferenceOwner(pWorldSpace, pRef);
                            }
                        }
                    }
                }
                for (uint32_t i = 0; i < removeFromSkyArray.size; ++i) {
                    pOldWorld->RemoveFromSky(removeFromSkyArray[i]);
                }
                CellRefLockExit();
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_ChangeWorldSpace

// @f4 0x1403cd3c0  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiPointer_BSFadeNode {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

class BSMultiBoundRoom : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
        {
            long count = _InterlockedDecrement(&object->m_uiRefCount);
            if (count == 0)
                object->DeleteThis();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class Arg>
    unsigned int Add(Arg aP0);

};

// src: PC_PDB_2019 0x1403cd3c0
template <>
template <>
unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Add<NiPointer<BSMultiBoundRoom> >(NiPointer<BSMultiBoundRoom> aP0)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != 0xFFFFFFFF)
    {
        NiPointer<NiAVObject> item(aP0);
        new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiPointer_BSFadeNode
