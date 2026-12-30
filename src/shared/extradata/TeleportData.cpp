// Functions of shared/extradata/TeleportData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/Point3.h"
#include "shared/RefCounted.h"
#include "shared/ReferenceHandle.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "Actor.h"
#include "types/TESObjectCELL.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraDataList.h"
#include "types/TESFullName.h"

// @f4 0x1400dfe30  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TeleportData_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1400dfe50  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TeleportData_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TeleportData_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1400dfe90  shared/extradata/TeleportData.cpp:40
namespace ns_DoorTeleportData_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct BoundPoint
{
    float x;
    float y;
    float z;

    void Reset(float coordinate)
    {
        x = coordinate;
        y = coordinate;
        z = coordinate;
    }
};

struct BoundingBox
{
    BoundPoint minimum;
    BoundPoint maximum;
    bool initialized;

    void Reset()
    {
        const float unsetCoordinate = 3.4028135e38f;
        initialized = false;
        minimum.Reset(unsetCoordinate);
        maximum.Reset(unsetCoordinate);
    }
};

class TESObjectCELL;
struct DoorTeleportData
{
    TESObjectCELL* pTransitionCell;
    uint32_t hLinkedDoor;
    BoundingBox position;
};

// Resets the bounds to the unset state: no owner, the current allocation context, both corners at the largest value.
DoorTeleportData* DoorTeleportData_ctor(DoorTeleportData* bounds)
{
    bounds->pTransitionCell = 0;
    bounds->hLinkedDoor = BSUntypedPointerHandle_21_5_hNull;
    bounds->position.Reset();
    return bounds;
}
}   // namespace ns_DoorTeleportData_ctor

// @f4 0x1400dfee0  shared/extradata/TeleportData.cpp:58
// Does nothing (an empty override or callback).
void DoorTeleportData_dtor()
{
}

// @f4 0x1400dfef0  shared/extradata/TeleportData.cpp:74
namespace ns_DoorTeleportData_GetLinkedDoorPtr {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Acquire()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESFileArray;
struct TESObjectREFR
{
    void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    NiRefObject handle;
};

struct ReferencePtr
{
    TESObjectREFR* reference;

    void CopyFrom(const ReferencePtr& other)
    {
        TESObjectREFR* previous = reference;
        if (previous != other.reference)
        {
            if (other.reference)
                other.reference->handle.Acquire();
            reference = other.reference;
            if (previous)
                previous->handle.Release();
        }
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

class TESObjectCELL;
struct DoorTeleportData
{
    TESObjectCELL* pTransitionCell;
    ReferenceHandle handle;
    void GetLinkedDoorPtr(ReferencePtr* result) const;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle* handle, ReferencePtr* reference);

void DoorTeleportData::GetLinkedDoorPtr(ReferencePtr* result) const
{
    ReferenceHandle handle = this->handle;
    ReferencePtr reference = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &reference);
    result->CopyFrom(reference);
    reference.Release();
}
}   // namespace ns_DoorTeleportData_GetLinkedDoorPtr

// @f4 0x1400dff90  shared/extradata/TeleportData.cpp:107
namespace ns_DoorTeleportData_GetTeleportPosition {
struct DoorTeleportData {
    uint64_t pTransitionCell;
    uint32_t hLinkedDoor;
    uint8_t unk0C;
    void* GetTeleportPosition();
};

void* DoorTeleportData::GetTeleportPosition() {
    return &unk0C;
}
}   // namespace ns_DoorTeleportData_GetTeleportPosition

// @f4 0x1400dffa0  shared/extradata/TeleportData.cpp:119
namespace ns_DoorTeleportData_GetTeleportRotation {
struct DoorTeleportData {
    uint64_t pTransitionCell;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    void* GetTeleportRotation();
};

void* DoorTeleportData::GetTeleportRotation() {
    return &unk18;
}
}   // namespace ns_DoorTeleportData_GetTeleportRotation

// @f4 0x1400dffb0  shared/extradata/TeleportData.cpp:157
namespace ns_DoorTeleportData_GetTeleportCell {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, void** out);

struct DoorTeleportData {
    uint8_t unk00[8];
    uint32_t hLinkedDoor;
};

extern "C" void* DoorTeleportData_GetTeleportCell(DoorTeleportData* self)
{
    uint32_t key = self->hLinkedDoor;
    void* spdoor = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&key, &spdoor);
    void* ptr = spdoor;
    if (ptr != nullptr) {
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0xb8);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return rbx;
    }
    return nullptr;
}
}   // namespace ns_DoorTeleportData_GetTeleportCell

// @f4 0x1400e00d0  shared/extradata/TeleportData.cpp:175
namespace ns_DoorTeleportData_GetTeleportWorldSpace {
// src: PC_PDB_2019 0x1400e00d0

class TESWorldSpace;
class TESObjectCELL;
class TESObjectREFR;

class BSHandleRefObject
{
public:
	virtual void* GetRTTI();
	virtual void DeleteThis();

	unsigned int m_uiRefCount;
};

template <unsigned int FREE, unsigned int AGE>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}

	unsigned int m_bits;
};


template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	__declspec(noalias) static bool GetSmartPointer(
		const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
		NiPointer<T>& aspPointer);
};

class TESObjectCELL
{
public:
	char _pad_00[0x40];
	unsigned char cCellFlags;
	char _pad_41[0xc8 - 0x41];
	TESWorldSpace* pWorldSpace;
};

class TESObjectREFR
{
public:
	virtual void* GetRTTI();
	virtual void DeleteThis();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void Virt005();
	virtual void Virt006();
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
	virtual void Virt032();
	virtual void Virt033();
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
	virtual void Virt04c();
	virtual void Virt04d();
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
	virtual void Virt070();
	virtual void Virt071();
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
	virtual void Virt08b();
	virtual void Virt08c();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual void GetVisualsRace();
	virtual void GetPhysicsTransform();
	virtual void GetBoundMin();
	virtual void GetBoundMax();
	virtual void GetBehaviorRootNameOverrides();
	virtual void GetBehaviorRootNameReplacement();
	virtual void GetBehaviorRootData();
	virtual void OnHeadInitialized();
	virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder();
	virtual void ModifyAnimationUpdateData();
	virtual void ShouldSaveAnimationOnUnloading();
	virtual void ShouldSaveAnimationOnSaving();
	virtual void ShouldPerformRevert();
	virtual void UpdateAnimation();
	virtual void CollectPickNodes();
	virtual void Virt0a1();
	virtual void Virt0a2();
	virtual void GetCurrentBiped();
	virtual void SetBiped();
	virtual void AttachWeapon();
	virtual void RemoveWeapon();
	virtual void CreateInventoryList();
	virtual void DestroyInventoryList();
	virtual void SetRunsInLow();
	virtual void SetObjectReference();
	virtual void MoveHavok();
	virtual void GetLinearVelocity();
	virtual void ApplyMovementDelta();
	virtual void SetActionComplete();
	virtual void SetMovementComplete();
	virtual void Disable();
	virtual void ResetInventory();
	virtual void GetCurrent3D();
	virtual void Virt0b3();
	virtual void Virt0b4();
	virtual void Virt0b5();
	virtual void Virt0b6();
	virtual void OnAddCellPerformQueueReference();
	virtual void DoMoveToHigh();
	virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel();
	virtual void SetDisplayGeometry();
	virtual void TryUpdateActorLastSeenTime();
	virtual void SaveGameTest();
	virtual TESObjectCELL* GetParentCell();

	char _pad_08[0x18];
	BSHandleRefObject handleRef;
	char _pad_after_handle[0xb8 - 0x20 - sizeof(BSHandleRefObject)];
	TESObjectCELL* pParentCell;
};

class DoorTeleportData
{
public:
	TESWorldSpace* GetTeleportWorldSpace();

	TESObjectCELL* pTransitionCell;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedDoor;
	char _pad_0c[0x28 - 0x0c];
	unsigned char cFlags;
};

TESWorldSpace* DoorTeleportData::GetTeleportWorldSpace()
{
	TESWorldSpace* pretworld = 0;
	NiPointer<TESObjectREFR> spdoor;
	spdoor.m_pObject = 0;

	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDoor = hLinkedDoor;
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hDoor, spdoor);

	TESObjectREFR* pDoor = spdoor.m_pObject;
	if (pDoor)
	{
		TESObjectCELL* pCell = pDoor->pParentCell;
		if (!pCell)
		{
			pCell = pDoor->GetParentCell();
		}
		if (pCell)
		{
			if ((pCell->cCellFlags & 1) == 0)
			{
				pretworld = pCell->pWorldSpace;
			}
		}

		BSHandleRefObject* pRef = &pDoor->handleRef;
		unsigned int uiNewRefCount = static_cast<unsigned int>(_InterlockedDecrement(
			reinterpret_cast<long*>(&pRef->m_uiRefCount)));
		if ((uiNewRefCount & 0x3ff) == 0)
		{
			pRef->DeleteThis();
		}
	}

	return pretworld;
}
}   // namespace ns_DoorTeleportData_GetTeleportWorldSpace

// @f4 0x1400e0160  shared/extradata/TeleportData.cpp:199
uint64_t DoorTeleportData_GetTeleportSpace();

uint64_t DoorTeleportData_GetTeleportWorldLocation(uint64_t self, uint64_t arOutTeleportWorld)
{
    const uint64_t callResult1 = DoorTeleportData_GetTeleportSpace();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0xc);
    *reinterpret_cast<uint64_t*>(arOutTeleportWorld + 0x10) = callResult1;
    *reinterpret_cast<uint32_t*>(arOutTeleportWorld) = value2;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    *reinterpret_cast<uint32_t*>(arOutTeleportWorld + 0x4) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(self + 0x14);
    *reinterpret_cast<uint32_t*>(arOutTeleportWorld + 0x8) = value7;
    return callResult1;
}

// @f4 0x1400e01a0  shared/extradata/TeleportData.cpp:206
namespace ns_DoorTeleportData_GetTeleportSpace {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) throw() : handle(rhs.handle) {}

    const uint32_t* GetBits() const { return &handle.iHandle; }

    Handle handle;
};

typedef BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


// src: PC_PDB_2019 (TESObjectREFR; only the parts used here)
class TESObjectREFR
{
public:
    TESForm* GetSpace() const throw();

    char pad00[0x20];
    BSHandleRefObject handleRef;  // 20
};

struct SmartPtr
{
    SmartPtr() throw() : pObject(0) {}

    TESObjectREFR* pObject;
};

// src: shared symbol map (BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer)
bool ResolveHandle(const unsigned int* phHandle, SmartPtr& arspObject) throw();

// src: Gamebryo NiPointer<T> (for references released through the handle ref count)
template <class T>
class NiPointer
{
public:
    // Takes over a reference the caller already holds.
    struct Adopt {};
    NiPointer(T* apObject, Adopt) throw() : ptr(apObject) {}
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// src: PC_PDB_2019 (DoorTeleportData)
struct DoorTeleportData
{
    char pad00[8];
    ObjectRefHandle linkedDoor;  // 08

    TESForm* GetTeleportSpace();
};

// src: PC_PDB_2019 0x1400e01a0
TESForm* DoorTeleportData::GetTeleportSpace()
{
    ObjectRefHandle hDoor(linkedDoor);
    SmartPtr spdoor;
    ResolveHandle(hDoor.GetBits(), spdoor);
    NiPointer<TESObjectREFR> spRef(spdoor.pObject, NiPointer<TESObjectREFR>::Adopt());
    if (spRef)
        return spRef->GetSpace();
    return 0;
}
}   // namespace ns_DoorTeleportData_GetTeleportSpace

// @f4 0x1400e0220  shared/extradata/TeleportData.cpp:130
namespace ns_DoorTeleportData_SetTeleportPosition {
struct DoorTeleportData {
    uint64_t pTransitionCell;  // 00
    uint32_t hLinkedDoor;  // 08
    Point3 point;  // 0C

    void DoorTeleportData_SetTeleportPosition(const Point3& a_point);
};

void DoorTeleportData::DoorTeleportData_SetTeleportPosition(const Point3& aTeleportPos)
{
    point = aTeleportPos;
}
}   // namespace ns_DoorTeleportData_SetTeleportPosition

// @f4 0x1400e0240  shared/extradata/TeleportData.cpp:144
namespace ns_DoorTeleportData_SetTeleportRotation {
struct DoorTeleportData {
    uint64_t pTransitionCell;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Point3 point;  // 18

    void DoorTeleportData_SetTeleportRotation(const Point3& a_point);
};

void DoorTeleportData::DoorTeleportData_SetTeleportRotation(const Point3& aTeleportRot)
{
    point = aTeleportRot;
}
}   // namespace ns_DoorTeleportData_SetTeleportRotation

// @f4 0x1400e0260  shared/extradata/TeleportData.cpp:82
namespace ns_DoorTeleportData_SetConnectedCellsPublic {
uint64_t DoorTeleportData_GetTeleportCell();
uint64_t TESObjectCELL_GetOwner(uint64_t);
uint64_t TESObjectCELL_SetTempPublic(uint64_t, uint32_t);
uint64_t TESObjectCELL_SetWarnToLeave(uint64_t, uint32_t);

void DoorTeleportData_SetConnectedCellsPublic(uint64_t self, uint64_t apDoorRef, bool abIsPublic)
{
    if (!(apDoorRef == 0)) {
        const uint64_t callResult311 = DoorTeleportData_GetTeleportCell();
        if (!(callResult311 == 0)) {
            const uint64_t callResult471 = TESObjectCELL_GetOwner(callResult311);
            if (!(callResult471 == 0)) {
                TESObjectCELL_SetTempPublic(callResult311, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abIsPublic))));
                TESObjectCELL_SetWarnToLeave(callResult311, 0);
            }
        }
        const uint64_t value791 = *reinterpret_cast<const uint64_t*>(apDoorRef + 0xb8);
        if (!(value791 == 0)) {
            const uint64_t callResult941 = TESObjectCELL_GetOwner(value791);
            if (!(callResult941 == 0)) {
                TESObjectCELL_SetTempPublic(value791, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abIsPublic))));
                TESObjectCELL_SetWarnToLeave(value791, 0);
            }
        }
    }
}
}   // namespace ns_DoorTeleportData_SetConnectedCellsPublic

// @f4 0x1400e0300  shared/extradata/TeleportData.cpp:376
namespace ns_DoorTeleportData_Load {

struct NiPoint3
{
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
};

enum CHUNK_ID
{
    CHUNK_XTEL = 'LETX'
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int aSize);
};

class DoorTeleportData
{
public:
    void Load(TESFile* apFile);

private:
    TESObjectCELL* pTransitionCell;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedDoor;
    NiPoint3 position;
    NiPoint3 rotation;
    unsigned char cFlags;
};

extern bool bAllowTransitionCells_uValue_str;

// src: PC_PDB_2019 0x1400e0300
void DoorTeleportData::Load(TESFile* apFile)
{
    if (apFile && apFile->GetTESChunk() == CHUNK_XTEL)
    {
        struct TeleportChunk
        {
            unsigned int linkedDoor;
            NiPoint3 position;
            NiPoint3 rotation;
            unsigned char flags;
            unsigned int transitionCell;
        };

        TeleportChunk data = {};
        apFile->GetChunkData(&data, sizeof(data));

        hLinkedDoor.handle.value = data.linkedDoor;
        if (bAllowTransitionCells_uValue_str)
            pTransitionCell = reinterpret_cast<TESObjectCELL*>(static_cast<size_t>(data.transitionCell));
        position = data.position;
        rotation = data.rotation;
        cFlags = data.flags;
    }
}
}   // namespace ns_DoorTeleportData_Load

// @f4 0x1400e03d0  shared/extradata/TeleportData.cpp:415
namespace ns_DoorTeleportData_InitItem {
class TESObjectCELL;

// src: PC_PDB_2019 0x140411410
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int value;
};

template <class Object, class Storage>
class BSPointerHandle
{
public:
    Storage handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }





// src: RTTI and the base form type check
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
    ObjectRefHandle GetHandle();

    // The intervening reference state is unresolved.
    uint64_t unmapped60;
    uint64_t unmapped68;
    uint64_t unmapped70;
    uint64_t unmapped78;
    uint64_t unmapped80;
    uint64_t unmapped88;
    uint64_t unmapped90;
    uint64_t unmapped98;
    uint64_t unmappedA0;
    uint64_t unmappedA8;
    uint64_t unmappedB0;
    uint64_t unmappedB8;
    uint64_t unmappedC0;
    uint64_t unmappedC8;
    uint64_t unmappedD0;
    uint64_t unmappedD8;
    TESForm* baseObject;
};



// src: RTTI and the transition cell's extra-data access
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    uint64_t unmapped30;
    uint64_t unmapped38;
    uint64_t unmapped40;
    ExtraDataList* extraList;
};

// src: reasoned names for the form types, flags, and extra-data type used here
enum
{
    kDoorFormType = 0x20,
    kPublicCellFlag = 0x10,
    kLockListExtra = 0xc5
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull; // src: invalid handle assigned before lookup
// src: fallback transform components
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

TESFile* TESForm_GetFile(TESForm* form, int index); // src: TESForm::GetFile
void TESForm_AddCompileIndex(unsigned int& formID, TESFile* file); // src: TESForm::AddCompileIndex
TESForm* TESForm_GetFormByNumericID(unsigned int formID); // src: TESForm::GetFormByNumericID

// src: PC_PDB_2019 0x1400e03d0
class DoorTeleportData
{
public:
    bool InitItem(TESForm* apOwner);

    TESObjectCELL* pTransitionCell;
    ObjectRefHandle hLinkedDoor;
    NiPoint3 position;
    NiPoint3 rotation;
    unsigned char cFlags;
};

// src: PC_PDB_2019 0x1400e03d0
bool DoorTeleportData::InitItem(TESForm* apOwner)
{
    unsigned int tempID = hLinkedDoor.handle.value;
    hLinkedDoor.handle.value = BSUntypedPointerHandle_21_5_hNull;

    TESForm_AddCompileIndex(tempID, TESForm_GetFile(apOwner, -1));
    TESObjectREFR* linkedDoor = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(tempID));
    if (!linkedDoor || !linkedDoor->baseObject)
        return false;

    switch (linkedDoor->baseObject->cFormType)
    {
    case kDoorFormType:
    {
        // Before initialization, the transition cell slot holds the saved form ID.
        const unsigned int savedCellID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pTransitionCell));
        unsigned int uitempint = savedCellID;
        if (savedCellID && apOwner)
        {
            TESForm_AddCompileIndex(uitempint, TESForm_GetFile(apOwner, -1));
            TESObjectCELL* resolvedCell = dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(uitempint));
            pTransitionCell = resolvedCell;
            // Q14: Check the cast result before testing the cell member.
            if (!resolvedCell)
                goto validateTransform;
        }

        if (TESObjectCELL* transitionCell = pTransitionCell)
        {
            transitionCell->iFormFlags |= kPublicCellFlag;
            pTransitionCell->extraList->RemoveExtra(kLockListExtra);
        }

    validateTransform:
        if (!_finite(position.x) || !_finite(position.y) || !_finite(position.z) ||
            _isnan(position.x) || _isnan(position.y) || _isnan(position.z))
        {
            position.x = NiPoint3_ZERO;
            position.y = NiPoint3_ZERO_y;
            position.z = NiPoint3_ZERO_z;
        }

        if (!_finite(rotation.x) || !_finite(rotation.y) || !_finite(rotation.z) ||
            _isnan(rotation.x) || _isnan(rotation.y) || _isnan(rotation.z))
        {
            rotation.x = NiPoint3_ZERO;
            rotation.y = NiPoint3_ZERO_y;
            rotation.z = NiPoint3_ZERO_z;
        }

        hLinkedDoor = linkedDoor->GetHandle();
        return true;
    }
    default:
        return false;
    }
}
}   // namespace ns_DoorTeleportData_InitItem

// @f4 0x1400e0620  shared/extradata/TeleportData.cpp:502
namespace ns_DoorTeleportData_Copy {
struct Arg1;
struct DoorTeleportData;

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
};

struct DoorTeleportData
{
	unsigned __int64 pTransitionCell;
	unsigned int hLinkedDoor;
	unsigned int position_x;
	unsigned int position_y;
	unsigned int position_z;
	unsigned int rotation_x;
	unsigned int rotation_y;
	unsigned int rotation_z;
	unsigned char cFlags;
    void Copy(Arg1* apArg1);
};

void DoorTeleportData::Copy(Arg1* apCopy)
{
	hLinkedDoor = apCopy->u8;
	pTransitionCell = apCopy->u0;
	position_x = apCopy->uc;
	position_y = apCopy->u10;
	position_z = apCopy->u14;
	rotation_x = apCopy->u18;
	rotation_y = apCopy->u1c;
	rotation_z = apCopy->u20;
	unsigned char u242 = apCopy->u24;
	cFlags = (unsigned char)u242;
}
}   // namespace ns_DoorTeleportData_Copy

// @f4 0x1400e06d0  shared/extradata/TeleportData.cpp:545
namespace ns_DoorTeleportData_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};



// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};



// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};


// src: PC_PDB_2019
class DoorTeleportData
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    TESObjectCELL* pTransitionCell;     // 00
    ObjectRefHandle hLinkedDoor;        // 08
    NiPoint3 position;                  // 0c
    NiPoint3 rotation;                  // 18
    uint8_t cFlags;                     // 24
};

// src: PC_PDB_2019 0x1400e06d0
void DoorTeleportData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(position);
    apSaveGameBuffer->Write(rotation);
    apSaveGameBuffer->Write(cFlags);
    HandlePointer<TESObjectREFR> splinkedDoor = LookupHandle(hLinkedDoor);
    apSaveGameBuffer->SaveFormID(splinkedDoor.m_pointer, 0);
    if (splinkedDoor.m_pointer)
        splinkedDoor.m_pointer->DecRefHandle();
}
}   // namespace ns_DoorTeleportData_SaveGame

// @f4 0x1400e0840  shared/extradata/TeleportData.cpp:556
extern void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, unsigned int size, unsigned int alignment);
extern void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* stream, void* reference);
// src: reasoned name; streams two three-component vectors, a flag, and a reference.
void SerializeVectorPairRecord(void* record, void* stream)
{
    char* state = static_cast<char*>(record);
    BGSLoadGameBuffer_LoadDataEndian(stream, state + 0xc, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, state + 0x18, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, state + 0x24, 1, 1);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(stream, state + 8);
}

// @f4 0x1400e08c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TeleportData_lambda_a911ac0a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TeleportData_lambda_a911ac0a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TeleportData_lambda_a911ac0a_operator_call

// @f4 0x1400e0940  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TeleportData_lambda_6736db25_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TeleportData_lambda_6736db25_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TeleportData_lambda_6736db25_operator_call

// @f4 0x1400e09d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TeleportData_lambda_a96b4eef_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TeleportData_lambda_a96b4eef_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TeleportData_lambda_a96b4eef_operator_call

// @f4 0x1400e0a20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TeleportData_lambda_a96b4eef_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1400e0aa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TeleportData_lambda_71303cf9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TeleportData_lambda_71303cf9_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TeleportData_lambda_71303cf9_operator_call

// @f4 0x1400e0ac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TeleportData_lambda_71303cf9_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TeleportData_lambda_71303cf9_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TeleportData_lambda_71303cf9_helper_func_cdecl

// @f4 0x1400e0b60  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectCELL_DEFINED")
namespace ns_TESForm_InitItemTT_TESObjectCELL {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectCELL_DEFINED
#define F4_FORM_REFERENCE_TESObjectCELL_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESObjectCELL(FormReference<TESObjectCELL>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESObjectCELL*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESObjectCELL
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectCELL_DEFINED")

// @f4 0x1400e0bf0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESObjectCELL_operator_call {

struct FormRequest {
    int formID;
};

TESForm* TESForm_GetFormByNumericID(int formID);

// TESForm_DefaultFormIDResolver_TESObjectCELL_operator_call: resolve a form by id and cast it to a cell.
TESObjectCELL* TESForm_DefaultFormIDResolver_TESObjectCELL_operator_call(void* unused, FormRequest* auiID) {
    TESForm* form = TESForm_GetFormByNumericID(auiID->formID);
    return dynamic_cast<TESObjectCELL*>(form);
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESObjectCELL_operator_call

// @f4 0x1429a7770  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData

// @f4 0x1429a77a0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TeleportData(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429a77b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData

// @f4 0x1429a77c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData

// @f4 0x1429a77d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData

// @f4 0x1429a77e0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData);
}

// @f4 0x1429a77f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData

// @f4 0x1429a7800  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TeleportData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TeleportData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TeleportData, 0);
}

// @f4 0x142b55230
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportData

// @f4 0x142b55290
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportData

// @f4 0x142b552a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TeleportData()
{
}

// @f4 0x142b552b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportData

// @f4 0x142b552c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TeleportData

// @f4 0x142b552d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TeleportData
