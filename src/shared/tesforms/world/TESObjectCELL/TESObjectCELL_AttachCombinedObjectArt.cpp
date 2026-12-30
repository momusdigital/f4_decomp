// Attaches a cell's precombined geometry: for every combined mesh listed in the cell's extra data, finds its loaded
// node, records it, works out the node it attaches under (the combined-object node, a multibound or portal node, or
// a child node of the cell), traverses its geometry, adds its collision to the world, then attaches the combined
// collision root and refreshes the combined references and visibility.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "BaseFormComponent.h"
#include <new>
#include "shared/QueuedFile.h"
#include "BSExtraData.h"
#include "types/BGSLightingTemplate.h"
#include "types/INTERIOR_DATA.h"

extern __declspec(thread) uint32_t etMemContextS;

class NiAVObject : public NiRefObject
{
public:
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
    uint64_t unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8;
    uint64_t unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
};

class NiNode;

// Q14: the node's child array (its pointers read directly)
class NiNodeChildArray
{
public:
    virtual ~NiNodeChildArray();

    NiAVObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    virtual void GetRTTI();
    virtual void Vfunc018();
    virtual void Vfunc020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    NiNodeChildArray m_kChildren;   // 120
};

class BSMultiBoundNode : public NiNode
{
};

// Q14: the engine's reference-counted pointer (the proven generic form)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    // Q14: forced inline (inlined at every site in the game; the large caller exhausts the inline budget otherwise)
    __forceinline NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    // Q14: forced inline, as above
    __forceinline NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arOther.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
protected:
    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }
    void Release(T* apObject) { if (apObject) apObject->DecRefCount(); }
    T* m_pObject;
};

// Q14: the array iterator (the game's inline form)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    T* pCurrent;
};

// Q14: the heap array of node pointers with its inline add
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(), sizeof(T));
        if (uiIndex != (unsigned int)-1)
            new (static_cast<T*>(QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
    unsigned int BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add(const T& arItem);

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiKey, unsigned int auiSeed);
}

// Q14: the reference handle, returned through an address
class ReferenceHandle
{
public:
    ReferenceHandle() : iBits(0) {}
    ReferenceHandle(const ReferenceHandle& arOther) : iBits(arOther.iBits) {}
    bool operator==(const ReferenceHandle& arOther) const { return iBits == arOther.iBits; }
    unsigned int iBits;
};

inline unsigned int ScatterHashValue(const unsigned int& arKey) { return arKey; }
inline unsigned int ScatterHashValue(const ReferenceHandle& arKey) { return arKey.iBits; }

// Q14: the scatter table keyed by a 32-bit value
template <class TKey, class TValue>
class KeyedScatterTable
{
public:
    struct Entry
    {
        TKey key;
        TValue value;
        Entry* pNext;
    };

    // Q14: forced inline (the game inlines the lookup at both call sites; the large caller exhausts the inline budget otherwise)
    __forceinline Entry* Find(const TKey& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, ScatterHashValue(arKey), 0);
        if (!pEntries)
            return 0;
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        Entry* pFound = 0;
        do
        {
            if (pEntry->key == arKey)
            {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pFound;
    }

    unsigned __int64 unk00;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;
    unsigned __int64 uiAllocatorPad;
    Entry* pEntries;
};

class bhkWorld;
class ExtraDataList;
class BSPortal;

namespace BGSCombinedCellGeometryDB
{
struct Data
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    KeyedScatterTable<unsigned int, NiPointer<NiNode> > GeometryMap;   // 30
    NiPointer<NiNode> spCollisionRoot;            // 60
};

struct Entry
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    Data* pData;   // 20
};

struct Handle
{
    Entry* pEntry;
};
}

int BGSCombinedCellGeometryDB_UpdateRequest(BGSCombinedCellGeometryDB::Handle& arHandle, NiPointer<QueuedFile>& arspFile, const class TESObjectCELL* apCell, int aePriority);   // BGSCombinedCellGeometryDB::UpdateRequest

struct LOADED_CELL_DATA
{
    unsigned __int64 unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    unsigned __int64 unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    BSTArray<NiPointer<NiNode> > CombinedGeometryA;   // c0
    unsigned __int64 unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    unsigned __int64 unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180;
    BGSCombinedCellGeometryDB::Handle hCombinedGeometry;   // 188
    NiPointer<QueuedFile> spCombinedGeometryFile;          // 190
    unsigned __int64 unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    NiNode* p3D;                                           // 1c0
    unsigned __int64 unk1c8, unk1d0, unk1d8, unk1e0;
    NiPointer<NiNode> spCombinedCollision;                 // 1e8
    unsigned __int64 unk1f0, unk1f8, unk200, unk208;
    long iCombinedAttached;                       // 210
};

class TESFile
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350;
    unsigned int uiMasterCount;   // 358
};

TESFile* TESForm_GetFile(TESForm* apForm, int aiIndex);   // TESForm::GetFile
void TESForm_AddCompileIndex(unsigned int& aruiFormID, TESFile* apFile);   // TESForm::AddCompileIndex
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);   // TESForm::GetFormByNumericID


class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm
{
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Vfunc260();
    virtual void Vfunc268();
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
    virtual void Vfunc380();
    virtual void Vfunc388();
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
    virtual void Vfunc458();
    virtual NiAVObject* Get3D() const;

    class ReferenceHandle TESObjectREFR_GetHandle();   // GetHandle

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0;
    class TESObjectCELL* pParentCell;   // b8
    OBJ_REFR data;                      // c0
    LOADED_REF_DATA* pLoadedData;                  // f0
    BGSInventoryList* pInventoryList;               // f8
    ExtraDataList* spExtraList;         // 100
};

class ExtraDataList
{
public:
    bhkWorld* ExtraDataList_GetbhkWorld() const;              // GetbhkWorld
    BSExtraData* ExtraDataList_GetExtraData(unsigned char aucType);   // GetByType
    BSPortal* ExtraDataList_GetPortal();                    // GetPortal
};

class BSPortal
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    NiPointer<NiNode> spPortalNode;   // 140
};

// Q14: the cell's list of combined parent form IDs
class ExtraCombinedParents
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    BSTArray<unsigned int> ParentsA;   // 48
};

class ExteriorCellSingleton
{
public:
    bhkWorld* pWorld;
};
extern ExteriorCellSingleton* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;   // ExteriorCellSingleton::pInstanceS

extern bool bUseCombinedObjects_uValue_str;
extern TESForm* pBoundMarker;
extern TESForm* pRoomMarker;
extern TESForm* pPortalMarker;

class bhkWorld
{
public:
    bool bhkWorld_AddObjects(NiAVObject* apObject, bool abA, bool abB, unsigned int auiC, bool abD, const void* apE);   // AddObjects
};

void bhkNPCollisionObject_ResetSim(NiAVObject* apObject, bool abReset);   // bhkNPCollisionObject::ResetSim

class NiCamera;
struct NiUpdateData
{
    NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;
    NiCamera* pCamera;
    unsigned int uiFlags;
    unsigned int uiRenderObjects;
    unsigned int uiFadeNodeDepth;
};
void NiAVObject_Update(NiAVObject* apObject, NiUpdateData& arData);   // NiAVObject::Update

class TESFullName : public BaseFormComponent
{
public:
    void* sFullName;
};

class TESObjectCELL;

// Q14: the traversal lambda's captures
struct AttachTraverseFunctor
{
    TESObjectCELL* pCell;
    unsigned int uiParentFormID;
    unsigned int* puiGeomCount;
    NiPointer<NiNode>* pspAttach;
};
void BSVisit_TraverseScenegraphGeometries_lambda_27a7d64a(NiAVObject* apRoot, AttachTraverseFunctor& arFunc);   // BSVisit::TraverseScenegraphGeometries

struct CombinedRefFunctor
{
};

class TESObjectLAND;
class NavMeshArray;
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void AttachCombinedObjectArt();
    NiNode* CombinedObjectNode() const;
    NiNode* Get3D() const;
    NiNode* TESObjectCELL_GetChildNode(unsigned int auiType) const;   // GetChildNode
    KeyedScatterTable<ReferenceHandle, NiPointer<BSMultiBoundNode> >* TESObjectCELL_GetMultiboundRefMap();   // GetMultiboundRefMap
    void TESObjectCELL_ForEachCombinedRef_lambda_b622a7c2(const CombinedRefFunctor& arFunc);   // ForEachCombinedRef
    void RegisterCombinedObjectVisibility();

    BSSpinLock GrassCreateLock;          // 30
    BSSpinLock GrassTaskLock;            // 38
    unsigned short sCellFlags;           // 40
    unsigned short sCellGameFlags;       // 42
    unsigned char cCellState;            // 44
    bool bAutoWaterLoaded;               // 45
    bool bCellDetached;                  // 46
    ExtraDataList* spExtraList;          // 48
    INTERIOR_DATA* pCellData;                     // 50
    TESObjectLAND* pCellLand;                     // 58
    float fWaterHeight;                  // 60
    NavMeshArray* pNavMeshes;                    // 68
    uint64_t unk70, unk78, unk80;        // 70
    void* spAutoWater;                   // 88
    uint64_t unk90, unk98, unka0, unka8, unkb0, unkb8;   // 90
    BSSpinLock kSpinLock;                // c0
    void* pWorldSpace;                   // c8
    LOADED_CELL_DATA* pLoadedData;       // d0
    BGSLightingTemplate* pLightingTemplate;             // d8
    void* hVisibilityData;               // e0
    unsigned int RootVisibilityCellID;   // e8
    unsigned short usVisCalcDate;        // ec
    unsigned short usPreCombineDate;     // ee
};

// Q14: files the thread's allocations under a memory context for the scope
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x1403b30f0
NiNode* TESObjectCELL::Get3D() const
{
    return pLoadedData ? pLoadedData->p3D : 0;
}

// Q14: the child-node lookup the target calls (its body, so the caller knows what the call touches)
NiNode* TESObjectCELL::TESObjectCELL_GetChildNode(unsigned int auiType) const
{
    NiNode* p3D = Get3D();
    if (p3D && auiType < p3D->m_kChildren.m_usSize)
        return static_cast<NiNode*>(p3D->m_kChildren.m_pBase[auiType]);
    return 0;
}

// src: PC_PDB_2019 0x1403b3c20
void TESObjectCELL::AttachCombinedObjectArt()
{
    MemoryContextScope kContext(0x67);

    if (bUseCombinedObjects_uValue_str && pLoadedData
        && BGSCombinedCellGeometryDB_UpdateRequest(pLoadedData->hCombinedGeometry, pLoadedData->spCombinedGeometryFile, this, 0) == 0
        && _InterlockedCompareExchange(&pLoadedData->iCombinedAttached, 1, 0) == 0)
    {
        pLoadedData->spCombinedCollision = pLoadedData->hCombinedGeometry.pEntry->pData->spCollisionRoot;

        bhkWorld* pWorld;
        if (sCellFlags & 1)
            pWorld = spExtraList->ExtraDataList_GetbhkWorld();
        else
            pWorld = BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pWorld;

        ExtraCombinedParents* pParents = reinterpret_cast<ExtraCombinedParents*>(spExtraList->ExtraDataList_GetExtraData(0xc5));
        if (pParents)
        {
            for (BSTArrayIterator<unsigned int> it = pParents->ParentsA.begin(), itEnd = pParents->ParentsA.end(); it != itEnd; ++it)
            {
                // Q14: the id read through a reference to the iterator's position keeps that position in its stack slot
                unsigned int* const& rpCurrent = it.pCurrent;
                unsigned int uiID = *rpCurrent;
                KeyedScatterTable<unsigned int, NiPointer<NiNode> >::Entry* pEntry = pLoadedData->hCombinedGeometry.pEntry->pData->GeometryMap.Find(uiID);
                if (!pEntry || !pEntry->value)
                    continue;
                NiPointer<NiNode> spGeom(pEntry->value);
                pLoadedData->CombinedGeometryA.Add(spGeom);

                NiPointer<NiNode> spattach;
                if (sCellFlags & 1)
                {
                    if (uiID == 0)
                    {
                        spattach = CombinedObjectNode();
                    }
                    else
                    {
                        unsigned int uiparentformID = uiID & 0x7fffffff;
                        unsigned int uiFileIndex = uiparentformID >> 24;
                        TESFile* pFile = TESForm_GetFile(this, -1);
                        if (uiparentformID && pFile && uiFileIndex <= pFile->uiMasterCount)
                        {
                            TESForm_AddCompileIndex(uiparentformID, pFile);
                            TESForm* pForm = TESForm_GetFormByNumericID(uiparentformID);
                            if (pForm && pForm->IsReference() && static_cast<TESObjectREFR*>(pForm)->Get3D())
                            {
                                TESObjectREFR* pRef = static_cast<TESObjectREFR*>(pForm);
                                TESForm* pBase = reinterpret_cast<TESForm*>(pRef->data.pObjectReference);
                                if (pBase == pBoundMarker || pBase == pRoomMarker)
                                {
                                    NiPointer<BSMultiBoundNode> spMultiBound;
                                    KeyedScatterTable<ReferenceHandle, NiPointer<BSMultiBoundNode> >::Entry* pMB = TESObjectCELL_GetMultiboundRefMap()->Find(pRef->TESObjectREFR_GetHandle());
                                    if (pMB)
                                        spMultiBound = pMB->value;
                                    spattach = spMultiBound;
                                }
                                else if (pBase == pPortalMarker)
                                {
                                    spattach = pRef->spExtraList->ExtraDataList_GetPortal()->spPortalNode;
                                }
                            }
                            if (!spattach)
                                uiID = 0xffffffff;
                        }
                        if (!spattach && !(uiID & 0x40000000))
                            spattach = CombinedObjectNode();
                    }
                }
                else if (uiID & 0x40000000)
                {
                    spattach = TESObjectCELL_GetChildNode(9);
                }
                else
                {
                    spattach = CombinedObjectNode();
                }

                unsigned int uigeomcount = 0;
                AttachTraverseFunctor traverseFunc = { this, uiID, &uigeomcount, &spattach };
                BSVisit_TraverseScenegraphGeometries_lambda_27a7d64a(spGeom, traverseFunc);

                if (pWorld)
                {
                    bhkNPCollisionObject_ResetSim(spGeom, true);
                    pWorld->bhkWorld_AddObjects(spGeom, true, false, 7, false, 0);
                    NiUpdateData ud;
                    NiAVObject_Update(spGeom, ud);
                }
            }
        }

        if (pWorld && pLoadedData->spCombinedCollision)
        {
            pLoadedData->CombinedGeometryA.BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add(pLoadedData->spCombinedCollision);
            CombinedObjectNode()->AttachChild(pLoadedData->spCombinedCollision, true);
            bhkNPCollisionObject_ResetSim(pLoadedData->spCombinedCollision, true);
            pWorld->bhkWorld_AddObjects(pLoadedData->spCombinedCollision, true, false, 7, false, 0);
            NiUpdateData ud;
            NiAVObject_Update(pLoadedData->spCombinedCollision, ud);
        }

        TESObjectCELL_ForEachCombinedRef_lambda_b622a7c2(CombinedRefFunctor());
    }

    RegisterCombinedObjectVisibility();
}
