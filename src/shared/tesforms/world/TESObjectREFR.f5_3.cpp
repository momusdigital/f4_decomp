// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include <xmmintrin.h>
#include "types/NiUpdateData.h"

// @f4 0x1404076a0  shared/tesforms/world/TESObjectREFR.cpp:7227
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS 1
// src: PC_PDB_2019 0x1404076a0
#define BSTARRAY_SPECIAL_MEMBERS 1
#define BSSCRAPARRAY_SPECIAL_MEMBERS 1
#define NIPOINT3_SPECIAL_MEMBERS 1
#define NIPOINT3OPS_SPECIAL_MEMBERS 1

extern float fBS2HkScaleSC_TESObjectREFR;
extern float fDefaultWaterfallCurrentVelocity_uValue_str;
extern float real_3f800000;
extern float real_3f000000;

class bhkWorld;
class bhkNPCollisionObject;
class hknpBSWorld;
class NiAVObject;
class NiCamera;

void hknpBSWorld_markForWrite(const hknpBSWorld* pWorld); // hknpBSWorld::markForWrite
void hknpBSWorld_unmarkForWrite(const hknpBSWorld* pWorld); // hknpBSWorld::unmarkForWrite
void hknpBSWorld_unmarkForRead(const hknpBSWorld* pWorld); // hknpBSWorld::unmarkForRead

// src: PDB 1.10.155 (size 0x4, member uiFilter, constructors)
class CFilter
{
public:
    CFilter(unsigned int uiFilter);
    unsigned int GetLowerBits() const { return uiFilter & 0xffffu; }
    void SetSystemGroup(unsigned short usGroup) { uiFilter = GetLowerBits() | (static_cast<unsigned int>(usGroup) << 16); }
    void SetSubSystemFlag(unsigned int uiBit) { uiFilter |= (1u << uiBit); }
    unsigned int uiFilter;
};


namespace BSCurrent
{
    class Action
    {
    public:
        enum TYPE
        {
            kType3 = 3
        };
    };

    // src: PDB 1.10.155 (members, Add)
    class ActionArray
    {
    public:
        Action* Add(const __m128& kLinear, const __m128& kAngular, const __m128& kPosition, const __m128& kDirection, Action::TYPE eType);
        __m128* pBuffer;
        unsigned int uiBufferSize;
        unsigned int uiEffectiveSize;
        unsigned int GetCount() const { return uiCount; }
        unsigned int uiCount;
    };
}

namespace BGSWaterCollisionManager
{
    class BGSWaterUpdateI
    {
    public:
        void SetCurrent(BSCurrent::ActionArray* pCurrent);
        uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070;
    };

    // src: PDB 1.10.155 (constructor taking the collision object)
    class bhkWaterfall : public BGSWaterUpdateI
    {
    public:
        bhkWaterfall(bhkNPCollisionObject* pCollisionObject);
    };
}

// src: PDB 1.10.155 (the spWorldNP member at 0x60)
class bhkWorld
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    hknpBSWorld* GetWorldNP() const { return spWorldNP; }
    hknpBSWorld* spWorldNP;
};

class ExtraDataList
{
public:
    void SetWater(BGSWaterCollisionManager::BGSWaterUpdateI* pWater);
    void GetWaterCurrentZoneLinearVelocity(NiPoint3& kLinearVelocity) const;
    void GetWaterCurrentZoneAngularVelocity(NiPoint3& kAngularVelocity) const;
    BSCurrent::ActionArray* GetWaterCurrentActionArray(bool bCreate, unsigned int uiSize);
    void ClearWaterCurrentActionArray();
};

template <class TSmartObject, template <class> class TSmartPolicy>
class BSTSmartPointer
{
public:
    TSmartObject* get() const { return pPtr; }
    TSmartObject* operator->() const { return get(); }
    TSmartObject* pPtr;
};

template <class TSmartObject>
struct BSTSmartPointerIntrusiveRefCount;

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
    void AddWaterObject(BGSWaterCollisionManager::BGSWaterUpdateI& rWater);
};

// src: PDB 1.10.155 (object base with IsNode in slot 4 and IsTriShape in slot 10; the other slots by their offset)
class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void unknown018();
    virtual class NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual class BSTriShape* IsTriShape();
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
};

// src: PDB 1.10.155 (members m_kWorld and m_kWorldBound, SetAppCulled in slot 45, Update)
struct NiBound
{
    NiPoint3 m_kCenter;
    float GetRadius() const { return m_fRadius; }
    float m_fRadius;
};

class NiAVObject : public NiObject
{
public:
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool bAppCulled);
    void Update(NiUpdateData& kUpdateData);
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
    NiTransform m_kWorld;
    const NiTransform& GetWorldTransform() const { return m_kWorld; }
    const NiPoint3& GetWorldTranslate() const { return GetWorldTransform().m_Translate; }
    const NiMatrix3& GetWorldRotate() const { return GetWorldTransform().m_Rotate; }
    const NiBound& GetWorldBound() const { return m_kWorldBound; }
    NiBound m_kWorldBound;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118;
};

class BSTriShape : public NiAVObject
{
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk120;
    NiAVObject** pChildren;
    uint16_t m_kChildren_m_usMaxSize;
    unsigned short usChildCount;
    unsigned int GetArrayCount() const { return usChildCount; }
    NiAVObject* GetChildUnchecked(unsigned int uiIndex) const { return pChildren[uiIndex]; }
    NiAVObject* GetAt(unsigned int uiIndex) const { if (GetArrayCount() > uiIndex) return GetChildUnchecked(uiIndex); return 0; }
};

// src: PDB 1.10.155 (AddToWorld in slot 46, SetCollisionFilterInfo in slot 48, GetCollisionFilterInfo)
class bhkNPCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld(bhkWorld& rWorld);
    virtual void RemoveFromWorld();
    virtual bool SetCollisionFilterInfo(CFilter kFilter);
    CFilter GetCollisionFilterInfo() const;
};

// src: PDB 1.10.155 (Get3D in slot 140, pParentCell at 0xb8, spExtraList at 0x100; the other slots by their offset)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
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
    virtual void unknownVirtual0c0();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void unknownVirtual108();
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
    virtual void unknown190();
    virtual void unknown198();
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
    virtual void unknown260();
    virtual void unknown268();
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
    virtual void unknown380();
    virtual void unknown388();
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
    virtual void unknown458();
    virtual NiAVObject* Get3D() const;
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    ExtraDataList* GetExtraList() const { return spExtraList.get(); }
    void InitHavokForWaterfall();

    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0;
    TESObjectCELL* pParentCell;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
    uint32_t unk10c;
};

template <class TArrayItem, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(); }
    void Clear()
    {
        if (QBuffer())
        {
            ReleaseBuffer();
            this->size = 0;
        }
    }
    void ReleaseBuffer() { TArrayAllocator::Deallocate(); }
    unsigned int QSize() const { return this->size; }
    bool empty() const { return QSize() == 0; }
    TArrayItem& operator[](unsigned int uiIndex) { return static_cast<TArrayItem*>(QBuffer())[uiIndex]; }
};

namespace
{
    static inline float ScaleToHavok(float fGameUnits) { return fBS2HkScaleSC_TESObjectREFR * fGameUnits; }
    static inline void ScaleToHavok(NiPoint3& rPoint) { rPoint *= fBS2HkScaleSC_TESObjectREFR; }

    static inline const NiPoint4& GetMatrixCol(const NiMatrix3& rMat, unsigned int uiCol)
    {
        return rMat.m_pEntry[uiCol];
    }
    static inline float GetMatrixEntry(const NiMatrix3& rMat, unsigned int uiCol, unsigned int uiRow)
    {
        return GetMatrixCol(rMat, uiCol).m_pt[uiRow];
    }

    template <unsigned int UILane>
    static inline void SetQuadComponent(__m128& rQuad, float fValue)
    {
        rQuad.m128_f32[UILane] = fValue;
    }
    static inline void SetQuadXYZ(__m128& rQuad, float fX, float fY, float fZ)
    {
        SetQuadComponent<0>(rQuad, fX);
        SetQuadComponent<1>(rQuad, fY);
        SetQuadComponent<2>(rQuad, fZ);
    }
    static inline void SetQuadW(__m128& rQuad, float fW)
    {
        SetQuadComponent<3>(rQuad, fW);
    }

    // src: PDB 1.10.155 (the collector holding the current planes and the 3D root)
    class CurrentPlaneCollector : public BSTArray<NiAVObject*, BSScrapArrayAllocator>
    {
    public:
        explicit CurrentPlaneCollector(NiAVObject* p3D) : sp3D(p3D) {}
        NiAVObject* GetRoot() const { return sp3D; }
        NiPointer<NiAVObject> sp3D;
    };

    // Closure capture for the collision object traversal callback.
    struct CollisionObjectCapture
    {
        explicit CollisionObjectCapture(bhkNPCollisionObject*& rpCollisionObject) : rpCollisionObject(rpCollisionObject) {}
        bhkNPCollisionObject*& rpCollisionObject;
    };

    // Byte at 0x1539 in the thread-local block (stand-in until a shared header names it).
    extern __declspec(thread) uint8_t bhkAutoWorldMark_UseEmptyMarks;

    // src: PDB 1.10.155 (the world write access taken for the waterfall registration; layout read from the bytes)
    class WorldAccessGuard
    {
    public:
        explicit WorldAccessGuard(bhkWorld* pWorld) : iMode(1)
        {
            Acquire(pWorld);
        }
        ~WorldAccessGuard()
        {
            Release();
        }
        void Acquire(bhkWorld* pWorld)
        {
            if (!bhkAutoWorldMark_UseEmptyMarks)
            {
                this->pWorldNP = pWorld->GetWorldNP();
                if (this->pWorldNP)
                    MarkForWrite();
            }
            else
            {
                this->pWorldNP = 0;
                iMode = 2;
            }
        }
        void Release()
        {
            if (pWorldNP)
            {
                if (!iMode)
                    UnmarkForRead();
                else
                    UnmarkForWrite();
            }
        }
        void MarkForWrite() { hknpBSWorld_markForWrite(pWorldNP); }
        void UnmarkForRead() { hknpBSWorld_unmarkForRead(pWorldNP); }
        void UnmarkForWrite() { hknpBSWorld_unmarkForWrite(pWorldNP); }
    private:
        hknpBSWorld* pWorldNP;
        int iMode;
    };
}

int BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector(NiAVObject* pObject, CurrentPlaneCollector& rVisitor); // BSVisit::TraverseScenegraphAVObjects<CurrentPlaneCollector>
int BSVisit_TraverseScenegraphNPCollision_lambda_cdd2bb87(NiAVObject* pObject, const CollisionObjectCapture& rCapture); // BSVisit::TraverseScenegraphNPCollision<lambda>

// src: PC_PDB_2019 0x1404076a0
void TESObjectREFR::InitHavokForWaterfall()
{
    if (!GetParentCell())
        return;
    NiAVObject* p3D = Get3D();
    if (!p3D)
        return;
    CurrentPlaneCollector visitor(p3D);
    BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector(visitor.GetRoot(), visitor);
    if (visitor.empty())
        return;
    NiUpdateData update;
    update.fTime = 0.0f;
    update.pCamera = 0;
    update.Flags = 0;
    update.RenderObjects = 0;
    update.FadeNodeDepth = 0;
    Get3D()->Update(update);
    bhkWorld* pWorld = GetParentCell()->GetbhkWorld();
    if (!pWorld)
        return;
    bhkNPCollisionObject* pcolObj = 0;
    BSVisit_TraverseScenegraphNPCollision_lambda_cdd2bb87(Get3D(), CollisionObjectCapture(pcolObj));
    if (!pcolObj)
        return;
    BGSWaterCollisionManager::bhkWaterfall* pWaterfall;
    {
        WorldAccessGuard guard(pWorld);
        pcolObj->AddToWorld(*pWorld);
        CFilter bodyFilter = pcolObj->GetCollisionFilterInfo();
        bodyFilter.SetSystemGroup(0);
        bodyFilter.SetSubSystemFlag(17);
        pcolObj->SetCollisionFilterInfo(bodyFilter);
        pWaterfall = new BGSWaterCollisionManager::bhkWaterfall(pcolObj);
        GetExtraList()->SetWater(pWaterfall);
        GetParentCell()->AddWaterObject(*pWaterfall);
    }
    __m128 angular4;
    NiPoint3 linear3 = NiPoint3::ZERO;
    GetExtraList()->GetWaterCurrentZoneLinearVelocity(linear3);
    if (linear3 == NiPoint3::ZERO)
        linear3.y = fDefaultWaterfallCurrentVelocity_uValue_str;
    NiPoint3 angular3 = NiPoint3::ZERO;
    GetExtraList()->GetWaterCurrentZoneAngularVelocity(angular3);
    SetQuadXYZ(angular4, angular3.x, angular3.y, angular3.z);
    SetQuadW(angular4, real_3f800000);
    BSCurrent::ActionArray* pActionArray = GetExtraList()->GetWaterCurrentActionArray(false, 0x400);
    if (!pActionArray || pActionArray->GetCount() != visitor.QSize())
    {
        if (pActionArray)
            GetExtraList()->ClearWaterCurrentActionArray();
        pActionArray = GetExtraList()->GetWaterCurrentActionArray(true, visitor.QSize() * 4);
        for (unsigned int uiIndex = 0; uiIndex < visitor.QSize(); ++uiIndex)
        {
            NiAVObject* pPlane = visitor[uiIndex];
            pPlane->SetAppCulled(true);
            BSTriShape* pTriShape = pPlane->IsTriShape();
            if (!pTriShape)
            {
                NiNode* pNode = pPlane->IsNode();
                NiAVObject* pChild = pNode ? pNode->GetAt(0) : 0;
                pTriShape = pChild ? pChild->IsTriShape() : 0;
            }
            if (pTriShape)
            {
                __m128 v0;
                __m128 linear4;
                __m128 v1;
                NiPoint3 kPosition;
                kPosition.x = pTriShape->GetWorldTranslate().x;
                kPosition.y = pTriShape->GetWorldTranslate().y;
                // Constant lane defaults for linear velocity w and position type.
                linear4.m128_f32[3] = 0.0f;
                v0.m128_f32[3] = 3.0f;
                kPosition.z = pTriShape->GetWorldTranslate().z;
                ScaleToHavok(kPosition);
                const NiMatrix3& kRotate = pTriShape->GetWorldRotate();
                NiPoint4 kDirection;
                kDirection.v.x = GetMatrixEntry(kRotate, 0, 0) * NiPoint3::UNIT_Z.x + GetMatrixEntry(kRotate, 1, 0) * NiPoint3::UNIT_Z.y + GetMatrixEntry(kRotate, 2, 0) * NiPoint3::UNIT_Z.z;
                kDirection.v.y = GetMatrixEntry(kRotate, 0, 1) * NiPoint3::UNIT_Z.x + GetMatrixEntry(kRotate, 1, 1) * NiPoint3::UNIT_Z.y + GetMatrixEntry(kRotate, 2, 1) * NiPoint3::UNIT_Z.z;
                kDirection.v.z = GetMatrixEntry(kRotate, 0, 2) * NiPoint3::UNIT_Z.x + GetMatrixEntry(kRotate, 1, 2) * NiPoint3::UNIT_Z.y + GetMatrixEntry(kRotate, 2, 2) * NiPoint3::UNIT_Z.z;
                NiPoint3 kLinear;
                kLinear.x = GetMatrixEntry(kRotate, 0, 0) * linear3.x + GetMatrixEntry(kRotate, 1, 0) * linear3.y + GetMatrixEntry(kRotate, 2, 0) * linear3.z;
                kLinear.y = GetMatrixEntry(kRotate, 0, 1) * linear3.x + GetMatrixEntry(kRotate, 1, 1) * linear3.y + GetMatrixEntry(kRotate, 2, 1) * linear3.z;
                kLinear.z = GetMatrixEntry(kRotate, 0, 2) * linear3.x + GetMatrixEntry(kRotate, 1, 2) * linear3.y + GetMatrixEntry(kRotate, 2, 2) * linear3.z;
                linear4.m128_f32[0] = kLinear.x;
                linear4.m128_f32[1] = kLinear.y;
                linear4.m128_f32[2] = kLinear.z;
                v0.m128_f32[0] = kPosition.x;
                v0.m128_f32[1] = kPosition.y;
                v0.m128_f32[2] = kPosition.z + real_3f000000;
                v1.m128_f32[0] = kDirection.v.x;
                v1.m128_f32[1] = kDirection.v.y;
                v1.m128_f32[2] = kDirection.v.z;
                v1.m128_f32[3] = ScaleToHavok(pTriShape->GetWorldBound().GetRadius());
                pActionArray->Add(linear4, angular4, v0, v1, BSCurrent::Action::kType3);
            }
        }
    }
    pWaterfall->SetCurrent(pActionArray);
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
