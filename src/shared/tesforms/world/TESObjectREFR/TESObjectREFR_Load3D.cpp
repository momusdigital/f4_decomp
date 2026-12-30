#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSTEventSource.h"
#include "BSHandleRefObject.h"
#include "ActorState.h"
#include "MagicTarget.h"
#include <stdlib.h>
#include <intrin.h>
#include <math.h>
#include <malloc.h>
#include "AIProcess.h"
#include "shared/NiColor.h"
#include "TESForm.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeyword.h"
#include "types/BSLight.h"
#include "enums/ENUM_LOD_MULT.h"
#include "types/BSShaderProperty.h"

// The virtual slot labels, names of partial views, and local names for
// base subobjects and register values are ours where the symbols omit them.
typedef unsigned int uint32;
typedef unsigned __int64 uint64;

class NiAVObject;
struct NiNode;
struct BSFadeNode;
struct NiTexture;
struct TESObjectCELL;
struct TESObjectLAND;
class TESObjectREFR;
class TESBoundObject;
struct TESModel;
struct BGSTextureSet;
struct BGSModelMaterialSwap;
struct TBO_InstanceData;
struct ExtraDataList;
struct BaseExtraList;
class Actor;
struct LOADED_REF_DATA;
struct OBJ_REFR;
struct IKeywordFormBase;
struct GenerationParams;
struct ArgsType;
struct NavMeshObstacleManager;

extern __declspec(thread) NiAVObject *TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;

#include "NiExtraData.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <xmmintrin.h>

// Q14: ReferencePoint is our name for the 16-byte aligned points in OBJ_REFR.
// The shared NiPoint3A lacks the alignment used by the position correction.
class __declspec(align(16)) ReferencePoint : public NiPoint3
{
  public:
    ReferencePoint(const NiPoint3 &pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
    }
    ReferencePoint(const __m128 &kV) { _mm_store_ps(&x, kV); }
    ReferencePoint operator-(const ReferencePoint &pt) const
    {
        return ReferencePoint(_mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x)));
    }
    // Q14: add the offset as the left operand.
    ReferencePoint &operator+=(const ReferencePoint &pt)
    {
        _mm_store_ps(&x, _mm_add_ps(_mm_load_ps(&pt.x), _mm_load_ps(&x)));
        return *this;
    }
};

struct __declspec(align(16)) OBJ_REFR
{
    ReferencePoint Angle;
    ReferencePoint Location;
    TESBoundObject *pObjectReference;
};

#include "NiPointer.h"

#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiTransform.h"


// NiFlags and FormFlags are our names for the two flag views.
struct NiFlags
{
    // Q14: set the fade mask through this helper.
    void Set(unsigned __int64 auiMask) { value |= auiMask; }

    unsigned __int64 value;
};

class NiCollisionObject;
class NiAVObject : public NiRefObject
{
  public:
    static void *operator new(size_t auiSize);
    virtual void GetRTTI();
    virtual void vf003();
    virtual NiNode *IsNode();
    virtual void IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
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
    virtual bool StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual bool GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool abCulled);
    bool TestNiFlag(unsigned int bit) const { return ((m_uiFlags.value >> bit) & 1) != 0; }

    BSFixedString m_kName;
    struct NiTimeController *m_spControllers;
    struct NiExtraDataContainer *pExtra;
    NiAVObject *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    NiFlags m_uiFlags;
    unsigned __int64 m_uiUserData;
    float m_fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

struct NiNode : NiAVObject
{
    // Our name for the NiTObjectArray view.
    struct ChildArray
    {
        virtual ~ChildArray();
        NiPointer<NiAVObject> *m_pBase;
        unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    } m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

struct BSShaderPropertyLightData
{
    unsigned int uiLightListFence, uiShadowAccumFlags, uiLightListChanged;
    BSTArray<BSLight *, BSTArrayHeapAllocator> lLightList;
};

struct BSFadeNode : NiNode
{
    BSFadeNode();
    struct FlattenedGeometryData;
    BSShaderPropertyLightData kLightData;
    BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator> kGeomArray;
    BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> MergedGeomBounds;
    float fNearDistSqr, fFarDistSqr;
    float fCurrentFade;
    float fCurrentDecalFade;
    float fBoundRadius, fTimeSinceUpdate;
    int iFrameCounter;
    float fPreviousMaxA;
    float fCurrentShaderLODLevel, fPreviousShaderLODLevel;
};

struct NiTexture : NiRefObject
{
    BSFixedString m_kName;
    unsigned int uiFlags;
};

class TESBoundObject
{
  public:
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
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
    virtual void vf050();
    virtual void vf051();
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void vf078();
    virtual void UnClone3D();
    virtual bool IsMarker();
    virtual void IsOcclusionMarker();
    virtual void vf082();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Create3D(TESObjectREFR *apRef, NiPointer<NiAVObject> &arSp3D);

    const struct TESFileArray *SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unk1B;
    int unk1C;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 ObjectTemplate_ItemA_pBuffer;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 PreviewTransform_pTransform;
    unsigned __int64 SoundTagComponent;
};

struct BGSBendableSpline : TESBoundObject
{
    struct SplineData
    {
        unsigned __int64 unk00, unk08;
        unsigned int unk10;
        float WindSensibility;
        float Flexibility;
    } Data;
    BGSTextureSet *pTextureSet;
};

struct TESObjectLIGH : TESBoundObject
{
    unsigned __int64 unk68, unk70, unk78, unk80, unk88;
    unsigned __int64 unk90;
    unsigned __int64 pSwapForm;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 TextureName_pData;
    unsigned __int64 unkB8;
    unsigned __int64 unkC0;
    unsigned __int64 Icon_TextureName_pData;
    unsigned __int64 unkD0;
    unsigned __int64 unkD8;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 pData;
    unsigned __int64 unk100;
    unsigned __int64 pEquipSlot;
    unsigned __int64 unk110;
    unsigned __int64 pProperties;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 pKeywordsA;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    float fFade;
    struct BGSSoundDescriptorForm *pSound;
    // Our name for the TESTexture view.
    struct GoboTexture
    {
        virtual void vf000();
        BSFixedString TextureName;
    } kGoboTexture;
};

struct IKeywordFormBase
{
    virtual void vf000();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, bool abUnk);
};

struct LOADED_REF_DATA
{
    struct HandleListHead
    {
        void *pHead;
    } HandleList;
    NiAVObject *m_spData3D;
    struct TESWaterForm *pCurrentWaterType;
    float fRelevantWaterHeight, fCachedRadius;
    uint16_t iFlags;
    short iUnderwaterCount;
};

struct FormFlags
{
    unsigned int value;
};

class BGSInventoryList;
class TESObjectREFR
{
  public:
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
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
    virtual char GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual bool GetObstacle();
    virtual void QIsLODLandObject();
    virtual bool GetOnLocalMap();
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
    virtual bool IsWater();
    virtual void vf050();
    virtual void vf051();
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
    virtual void vf076();
    virtual void vf077();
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
    virtual void vf112();
    virtual void vf113();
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
    virtual NiAVObject *Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual TESModel *GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual NiPoint3 GetBoundMin();
    virtual NiPoint3 GetBoundMax();
    bool TestFormFlag(unsigned int bit) const { return ((iFormFlags.value >> bit) & 1) != 0; }

    const struct TESFileArray *SourceFiles;
    FormFlags iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unk1B;
    BSHandleRefObject handleRef;
    BSTEventSink<struct BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<struct BSAnimationGraphEvent> animationSink;
    BSTEventSink<struct InventoryListEvent> inventorySink;
    unsigned __int64 unk48;
    IKeywordFormBase keywordForm;
    unsigned __int64 unk58;
    BSTEventSource<struct ActorValueChangedEvent> valueEvents;
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA *pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList *spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

struct TBO_InstanceData
{
    virtual ~TBO_InstanceData();
    virtual void GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void GetEnchantmentArray();
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void GetMaterialSwapArray();
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual void GetWeight();
    virtual void GetValue();
    virtual void GetHealth();
    virtual void GetColorRemappingIndex();
    virtual void AttachObjectData(BSFadeNode *apNode, TESObjectREFR *apRef);

    unsigned int m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement((long *)&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement((long *)&m_uiRefCount) == 0)
            delete this;
    }
};

struct BaseExtraList
{
    struct BSExtraData *pHead;
    BSExtraData **ppTail;
    unsigned char *pFlags;
};

#include "BSReadWriteLock.h"

struct ExtraDataList
{
    unsigned __int64 unk00;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

struct BSExtraDataByte
{
    unsigned __int64 unk00, unk08, unk10;
    unsigned char ucValue;
};


// BSProceduralGeometry::BendableSpline::GenerationParams
struct GenerationParams
{
    NiPoint3 StartPos;
    NiPoint3 EndPos;
    float fThickness;
    float fSegmentLength;
    float fSegmentLengthMult;
    float fSlack;
    float fFlexibility;
    float fWindSensibility;
    bool bEndDetached;
    float fNumTiles;
    NiColor Color;
    unsigned short usNumSlices;
    unsigned char ucBendAxis;
    bool bScaleTextureCoords;

    GenerationParams()
        : StartPos(NiPoint3::ZERO), EndPos(NiPoint3::ZERO), fThickness(10.0f), fSegmentLength(0.0f),
          fSegmentLengthMult(1.0f), fSlack(0.0f), fFlexibility(0.0f), fWindSensibility(0.0f), bEndDetached(false),
          fNumTiles(1.0f)
    {
        Color.r = 0.1f;
        Color.g = 0.1f;
        Color.b = 0.1f;
        usNumSlices = 4;
        ucBendAxis = 0xFF;
        bScaleTextureCoords = true;
    }
};

// BSModelDB::DBTraits::ArgsType
struct ArgsType
{
    unsigned int eLODFadeMult;
    unsigned int uiLoadLevel;
    bool bPrepareAfterLoad : 1;
    bool bFaceGenModel : 1;
    bool bUseErrorMarker : 1;
    bool bPerformProcess : 1;
    bool bCreateFadeNode : 1;
    bool bLoadTextures : 1;
};

// Q14: name the zero update time.
static const float kNoTime = 0.0f;
struct NiUpdateData
{
    float fTime;
    struct NiCamera *pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;

    NiUpdateData() : fTime(kNoTime), pCamera(nullptr), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

struct TESModel
{
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void GetModel();
    virtual void SetModel();
    virtual BGSModelMaterialSwap *GetMaterialSwap();
};

struct TESObjectLAND
{
    virtual void vf000();
    const struct TESFileArray *SourceFiles;
    unsigned int iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned __int64 unk20;
    struct OBJ_LAND
    {
        unsigned int iFlags;
    } Data;

    OBJ_LAND *GetLandData() { return &Data; }
};

// WorldRoot is our name for the camera owner.
struct WorldRoot
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    unsigned __int64 unkB8;
    unsigned __int64 unkC0;
    unsigned __int64 unkC8;
    unsigned __int64 unkD0;
    unsigned __int64 unkD8;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    NiAVObject *spCamera;
};

struct BGSDefaultObjectManager
{
    virtual void vf000();
    const struct TESFileArray *SourceFiles;
    unsigned int iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;

    // kCollisionMarker is our name for the default object at index 258.
    enum
    {
        kCollisionMarker = 258
    };
    TESForm *pObjectArray[394];
    bool pObjectInitArray[394];
};

class Actor : public TESObjectREFR
{
  public:
    // HasActorFlag is our name.
    // Q14: check the actor cast, then read the flags from the input reference.
    static bool HasActorFlag(TESObjectREFR *apRef, unsigned int bit)
    {
        Actor *pActor = apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : nullptr;
        return pActor ? apRef->TestFormFlag(bit) : false;
    }

    MagicTarget magicTarget;
    ActorState actorState;
    BSTEventSink<struct BSMovementDataChangedEvent> movementSink;
    BSTEventSink<struct BSTransformDeltaEvent> transformSink;
    BSTEventSink<struct BSSubGraphActivationUpdate> activationSink;
    BSTEventSink<struct bhkCharacterMoveFinishEvent> moveFinishSink;
    BSTEventSink<struct bhkNonSupportContactEvent> contactSink;
    BSTEventSink<struct bhkCharacterStateChangeEvent> stateChangeSink;
    unsigned __int64 unk168;
    BSTEventSource<struct MovementMessageUpdateRequestImmediate> movementEvents;
    BSTEventSource<struct PerkValueChangedEvent> perkEvents;
    BSTEventSource<struct PerkEntryUpdatedEvent> perkEntryEvents;
    BSTEventSource<struct ActorCPMEvent> cpmEvents;
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm *pEditorLocForm;
    struct BGSLocation *pEditorLocation;
    AIProcess *pCurrentProcess;
};
extern unsigned char TESObjectREFR_bPrimitivesOn_uValue_str;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern unsigned char FixedStrings_strArrowQuiver[];
extern unsigned __int64 pDoorMarker;
extern unsigned __int64 pCollisionMarker;
extern unsigned __int64 pTravelMarker;
extern BSFixedString GOBO;
extern unsigned S43_TESObjectREFR;
extern unsigned __int64 PlayerChildKeyword_pForm;
extern unsigned __int64 tes_2;
extern WorldRoot *Main_spWorldRoot;

void TES_IncrementPlaceableWaterCount(unsigned __int64 apTes);
void TESObjectREFR_CreateLoadedData(TESObjectREFR *apRef);
TBO_InstanceData *ExtraDataList_GetInstanceData(ExtraDataList *apExtraList);
void *ExtraDataList_GetPrimitive(ExtraDataList *apExtraList);
static_assert(sizeof(TESObjectREFR) == 0x110, "TESObjectREFR size");
static_assert(sizeof(ArgsType) == 0xC, "ArgsType size");
static_assert(sizeof(GenerationParams) == 0x48, "GenerationParams size");
static_assert(sizeof(NiAVObject) == 0x120, "NiAVObject size");
static_assert(sizeof(BSFadeNode) == 0x1C0, "BSFadeNode size");
void BSShaderUtil_SetMaterialAlpha(NiAVObject *apObject, float afAlpha, bool abOnlyFade);
bool Workshop_IsWorkshopItem(TESObjectREFR *apRef);
void Workshop_HandleLoad3DForSpline(TESObjectREFR *apRef, NiAVObject *ap3D);
void TESObjectREFR_GetSplineGenerationParams(TESObjectREFR *apRef, GenerationParams *apParams);
void *BGSTextureSet_GetAsShaderTextureSet(BGSTextureSet *apTextureSet);
void BSProceduralGeometry_BendableSpline_CreateInstance(NiNode *apNode, const GenerationParams *apParams, void *apTexture, uint32 auiFlags, bool abUnk);
bool TESObjectREFR_HasAddonFlags(NiNode *apNode);
void *BGSDestructibleObjectForm_GetDestructionForm(TESBoundObject *apObject);
float ExtraDataList_GetObjectHealth(ExtraDataList *apExtraList);
void BGSDestructibleObjectForm_PreloadReplacementModels(void *apForm, TESBoundObject *apObject);
bool BGSDestructibleObjectForm_HideSmallDebris(NiAVObject *apObject);
void ExtraDataList_RemoveSavedHavokData(ExtraDataList *apExtraList);
void BGSDestructibleObjectForm_UpdateCurrentDamageStage(void *apForm, TESObjectREFR *apRef, bool abUnk);
void BSBoneMap_Create(NiAVObject *apObject);
void TESObjectREFR_AddAddonNodes(NiAVObject *apObject);
void TESObjectREFR_RemoveAddonNodes(NiAVObject *apObject);
uint32 BSFixedString_QLength(BSFixedString *apString);
const char *BSFixedString_QString(BSFixedString *apString);
void BSShaderManager_GetTexture(const char *apPath, bool abUnk, NiPointer<NiTexture> *appTexture, bool abUnk2, bool abUnk3,
                   bool abUnk4);
void BSFixedString_ctor_char(BSFixedString *apString, const char *apText);
void atexit_TESObjectREFR_Load3D_GOBO();
int atexit_atonexit(void (*apCleanup)());
void *operator_new(unsigned __int64 auiSize);
void *BSTextureExtra_ctor(void *apMemory, NiTexture *apTexture);
void NiExtraData_SetName(NiExtraData *apExtra, BSFixedString *apName);
void NiObjectNET_AddExtraData(NiAVObject *apObject, NiExtraData *apExtra);
uint32 BSRandom_UnsignedInt_uint(uint32 auiMax);
void TESObjectREFR_RandomizeAddons(NiNode *apNode, float afAmount);
bool RemoveScabbard(NiAVObject *apObject);
void *BSUtilities_GetObjectByName(NiAVObject *apObject, BSFixedString *apName, bool abUnk, bool abUnk2);
NiMatrix3 *TESObjectREFR_GetOrientation(TESObjectREFR *apRef, NiMatrix3 *apRotate);
float TESObjectREFR_GetScale(TESObjectREFR *apRef);
void TESObjectREFR_StoreRefAttachNodeInitialPosition(TESObjectREFR *apRef);
void bhkWorld_Enable(NiAVObject *apObject, bool abEnable, bool abUnk, bool abUnk2);
void NiAVObject_Update(NiAVObject *apObject, NiUpdateData *apUpdateData);
void bhkNPCollisionObject_ResetSim(void *, bool);
void BSFadeNode_CheckFadeRadius(BSFadeNode *apNode, NiAVObject *apCamera);
void TESObjectREFR_CheckAnimsNeedTransformUpdates(TESObjectREFR *apRef, BSFadeNode *apNode);
void *TESObjectREFR_GetTeleport(TESObjectREFR *apRef);
void *DoorTeleportData_GetTeleportCell(void *apTeleport);
void TESObjectCELL_SetLowestProcessToMiddleLow(void *apCell, bool abSet);

void *ExtraDataList_GetExtraData(ExtraDataList *apExtraList, unsigned char aucType);
uint32 BGSObjectInstanceExtra_LoadAndAttach3D(void *apInstanceExtra, NiAVObject *apParent, ArgsType *apArgs, TESObjectREFR *apRef,
                     LOADED_REF_DATA *apLoadedData, bool abForceHiRes, void *apOverride, bool abForceHiRes2);
void TESObjectREFR_AttachEmbeddedWeapons(TESObjectREFR *apRef, NiAVObject *ap3D);
void TESObjectREFR_Set3DSimple(TESObjectREFR *apRef, NiAVObject *ap3D, bool abUnk);
void TESObjectREFR_InitAnimation(TESObjectREFR *apRef);
void Actor_InitLightingPropertyPtr(Actor *apActor, NiAVObject *ap3D);
void BSShaderProperty_SetFlagRecurse(NiAVObject *apObject, int aiFlag, bool abSet, bool abUnk, int aiFlag2);
int Actor_GetProcessLevel(Actor *apActor);
void AIProcess_ClearFaceAnimationData(AIProcess *apProcess);
unsigned int AIProcess_GetFadeState(AIProcess *apProcess);
bool TESHavokUtilities_Should3DRagDoll(TESObjectREFR *apRef, NiAVObject *ap3D);
void *ExtraDataList_GetModelSwap(ExtraDataList *apExtraList);
extern "C" bool ExtraObjectBreakable_ContainsBreakableData(NiAVObject *apObject);
void TESObjectREFR_RestoreRagDollData(TESObjectREFR *apRef, void *apData);
void ExtraDataList_RestoreSavedAnimation(ExtraDataList *apExtraList, TESObjectREFR *apRef);
BGSMaterialSwap *ExtraDataList_GetMaterialSwap(ExtraDataList *apExtraList);
void BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(NiAVObject *ap3D, const BGSModelMaterialSwap *apModel, const BGSMaterialSwap *apSwap,
                   TBO_InstanceData *apInstanceData, void *apUnk);
void BSFaceGenUtils_ApplyBlendedSkinTintToObject(NiAVObject *ap3D);
void NavMeshObstacleManager_AddObstacleForReference(NavMeshObstacleManager *apManager, TESObjectREFR *apRef);
void *BaseExtraList_GetExtraData(BaseExtraList *apBaseExtraList, unsigned char aucType);
void BSShaderUtil_SetEditorAlphaTestRef(NiAVObject *ap3D, unsigned char aucValue);
bool NiAVObject_ShouldMandatoryUpdate(NiAVObject *apObject);
bool TESObjectREFR_GetHasMandatoryAnimUpdate(TESObjectREFR *apRef);
void *BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void Main_AddLoadedComplexSceneObject(TESObjectREFR *apRef);
bool BGSLargeRefData_IsLargeRef(TESObjectREFR *apRef);
bool BGSLargeRefData_ShouldAttachLargeRef(TESObjectREFR *apRef);
void TESProduceForm_UpdateProduce3D(TESObjectREFR *apRef, NiAVObject *ap3D, bool abUnk);
TESObjectLAND *TESObjectCELL_GetLand(TESObjectCELL *apCell);
void bhkUtilFunctions_RemoveHavokFromSceneGraph(NiAVObject *ap3D);
bool TESObjectREFR_IsFurniture(TESObjectREFR *apRef);
bool TESFurniture_ShouldIgnoreNavmeshObstacleCutting(TESBoundObject *apObject);
void TESObjectREFR_AttachStaticAvoidNode(TESObjectREFR *apRef, bool abAttach, float afRadius);

struct BSAutoReadLock
{
    BSReadWriteLock *pLock;
    BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
};

// GetCached3D is our name for selecting the background or loaded object.
// Q14: use a single result and return it at the end.
inline NiAVObject *GetCached3D(TESObjectREFR *apRef)
{
    NiAVObject *p3D = nullptr;
    if (apRef == TESObjectREFR_pBackgroundLoadingRef)
        p3D = TESObjectREFR_pBackgroundLoading3D;
    else if (apRef->pLoadedData != nullptr)
        p3D = apRef->pLoadedData->m_spData3D;
    return p3D;
}

// LoadedNode and Replace are our names.
// Q14: keep the current pointer separate from its owner. Releasing the old
// object can call DeleteThis, so read the owner again on that path.
class LoadedNode : public NiPointer<NiAVObject>
{
  public:
    LoadedNode(NiAVObject *apObject) : NiPointer<NiAVObject>(apObject) {}
    using NiPointer<NiAVObject>::operator=;

    NiAVObject *Replace(NiAVObject *apObject)
    {
        NiAVObject *pCurrent = m_pObject;
        if (pCurrent != apObject)
        {
            NiAVObject *pOldObject = pCurrent;
            m_pObject = Acquire(apObject);
            pCurrent = apObject;
            if (pOldObject)
            {
                pOldObject->DecRefCount();
                pCurrent = m_pObject;
            }
        }
        return pCurrent;
    }
};

// src: PC_PDB_2019 0x140403470
NiAVObject *TESObjectREFR::Load3D(bool abBackgroundLoading)
{
    if (TestFormFlag(5) || TestFormFlag(11))
        return nullptr;

    if (IsWater())
        TES_IncrementPlaceableWaterCount(tes_2);

    TESObjectREFR_CreateLoadedData(this);

    NiPointer<TBO_InstanceData> spInstanceData(ExtraDataList_GetInstanceData(spExtraList));
    LoadedNode sp3D(GetCached3D(this));

    if (sp3D == nullptr || ExtraDataList_GetPrimitive(spExtraList) != nullptr)
    {
        TESBoundObject *pObjectReference = data.pObjectReference;
        if (pObjectReference != nullptr)
        {
            // Q14: carry the borrowed pointer through addon setup. Refresh it
            // after calls and writes that can change the loaded object.
            // Q14: pCurrent3D is our variable, chosen to match the bytes. It copies sp3D and is refreshed from it where the
            // original reloads the pointer. Reading sp3D directly throughout leaves two instructions in a different order.
            NiAVObject *pCurrent3D;
            if (ExtraDataList_GetPrimitive(spExtraList) != nullptr)
            {
                pCurrent3D = sp3D.Replace(new BSFadeNode);
                if (TESObjectREFR_bPrimitivesOn_uValue_str == 0)
                {
                    BSShaderUtil_SetMaterialAlpha(pCurrent3D, 0.0f, false);
                    pCurrent3D = sp3D;
                }
                if (data.pObjectReference != (TESBoundObject *)pCollisionMarker && pCurrent3D != nullptr)
                {
                    pCurrent3D->SetAppCulled(true);
                    pCurrent3D = sp3D;
                }
                if (pLoadedData != nullptr)
                {
                    pLoadedData->iFlags |= 4;
                    pCurrent3D = sp3D;
                }
            }
            else
            {
                TESBoundObject *pBoundObj = data.pObjectReference;
                if (pBoundObj != nullptr && pBoundObj->cFormType == 0x35)
                {
                    sp3D = new BSFadeNode;
                    if (!Workshop_IsWorkshopItem(this))
                    {
                        GenerationParams params;
                        TESObjectREFR_GetSplineGenerationParams(this, &params);

                        BGSBendableSpline *pSpline = static_cast<BGSBendableSpline *>(pBoundObj);
                        void *pTexture = pSpline->pTextureSet ? BGSTextureSet_GetAsShaderTextureSet(pSpline->pTextureSet) : nullptr;
                        BSProceduralGeometry_BendableSpline_CreateInstance(sp3D->IsNode(), &params, pTexture, 0, false);
                    }
                    else
                    {
                        Workshop_HandleLoad3DForSpline(this, sp3D);
                    }
                }
                else
                {
                    pObjectReference->Create3D(this, sp3D);
                }
                pCurrent3D = sp3D;
            }

            if (!abBackgroundLoading)
            {
                if (pCurrent3D != nullptr)
                {
                    TESObjectREFR_Set3DSimple(this, pCurrent3D, true);
                    pCurrent3D = sp3D;
                }
            }
            else
            {
                TESObjectREFR_pBackgroundLoadingRef = this;
                TESObjectREFR_pBackgroundLoading3D = pCurrent3D;
                if (pCurrent3D != nullptr)
                {
                    pCurrent3D->IncRefCount();
                    pCurrent3D = sp3D;
                }
            }

            bool bHasAddons = false;
            if (pCurrent3D != nullptr)
            {
                bHasAddons = TESObjectREFR_HasAddonFlags(pCurrent3D->IsNode());
                if (pLoadedData != nullptr)
                {
                    if (bHasAddons)
                        pLoadedData->iFlags |= 2;
                    else
                        pLoadedData->iFlags &= ~2;
                }
                pCurrent3D = sp3D;
            }

            if (TestFormFlag(27) && pCurrent3D != nullptr)
            {
                if (pCurrent3D->TestNiFlag(14))
                {
                    BSFadeNode *pFadeRoot = pCurrent3D->IsFadeNode();
                    if (pFadeRoot != nullptr)
                    {
                        pFadeRoot->fPreviousMaxA = 1.0f;
                        pFadeRoot->fCurrentDecalFade = 1.0f;
                        pFadeRoot->fCurrentFade = 1.0f;
                        pFadeRoot->m_uiFlags.Set(0x2000000000ULL);
                    }
                    // Q14: refresh only on the path that queried the fade node.
                    pCurrent3D = sp3D;
                }
                iFormFlags.value &= ~0x8000000u;
            }

            if (TestFormFlag(24))
            {
                if (pCurrent3D != nullptr)
                {
                    void *pDestructionForm = BGSDestructibleObjectForm_GetDestructionForm(data.pObjectReference);
                    if (ExtraDataList_GetObjectHealth(spExtraList) != 0.0f && pDestructionForm)
                        BGSDestructibleObjectForm_PreloadReplacementModels(pDestructionForm, data.pObjectReference);
                    if (TestFormFlag(13) && BGSDestructibleObjectForm_HideSmallDebris(sp3D))
                        ExtraDataList_RemoveSavedHavokData(spExtraList);
                    if (pDestructionForm != nullptr)
                        BGSDestructibleObjectForm_UpdateCurrentDamageStage(pDestructionForm, this, false);
                    pCurrent3D = sp3D;
                }
            }

            if (pCurrent3D != nullptr)
            {
                {
                    Actor *pActor = (cFormType == 0x41) ? (Actor *)this : nullptr;
                    if (pActor != nullptr)
                    {
                        BSBoneMap_Create(pCurrent3D);
                        pCurrent3D = sp3D;
                    }
                }

                if (bHasAddons)
                {
                    if (!TestFormFlag(7))
                        TESObjectREFR_AddAddonNodes(pCurrent3D);
                    else
                        TESObjectREFR_RemoveAddonNodes(pCurrent3D);
                }

                if (data.pObjectReference->cFormType == 0x22)
                {
                    BSFixedString *pTextureName =
                        &static_cast<TESObjectLIGH *>(data.pObjectReference)->kGoboTexture.TextureName;
                    if (BSFixedString_QLength(pTextureName) != 0)
                    {
                        NiPointer<NiTexture> spgobo;
                        BSShaderManager_GetTexture(BSFixedString_QString(pTextureName), false, &spgobo, false, false, false);
                        if (spgobo != nullptr)
                        {
                            unsigned int uiGuard = S43_TESObjectREFR;
                            spgobo->uiFlags &= ~0x40u;
                            if ((uiGuard & 1) == 0)
                            {
                                S43_TESObjectREFR = uiGuard | 1;
                                BSFixedString_ctor_char(&GOBO, "GOBO");
                                atexit_atonexit(atexit_TESObjectREFR_Load3D_GOBO);
                            }
                            void *pMemory = operator_new(0x20);
                            NiExtraData *pExtra =
                                pMemory ? (NiExtraData *)BSTextureExtra_ctor(pMemory, spgobo) : nullptr;
                            NiExtraData_SetName(pExtra, &GOBO);
                            NiObjectNET_AddExtraData(sp3D, pExtra);
                        }
                    }
                }

                if (GetRandomAnim())
                {
                    float fAmount = (float)(BSRandom_UnsignedInt_uint(0xFFFFFFFF) % 0x3E8) * 0.01f;
                    TESObjectREFR_RandomizeAddons(sp3D->IsNode(), fAmount);
                }

                if (pObjectReference->cFormType == 0x2B)
                    RemoveScabbard(sp3D);

                if (sp3D != nullptr && pObjectReference->cFormType == 0x33)
                {
                    NiNode *pQuiver = (NiNode *)BSUtilities_GetObjectByName(sp3D, (BSFixedString *)FixedStrings_strArrowQuiver, true, true);
                    if (pQuiver != nullptr)
                        pQuiver->SetAppCulled(true);
                }

                sp3D->m_kLocal.m_Translate = data.Location;

                NiMatrix3 rot;
                // Q14: the rows are copied in a loop through a named root and source
                NiAVObject *pRoot3D = sp3D;
                const NiMatrix3 *pRotate = TESObjectREFR_GetOrientation(this, &rot);
                for (int iRow = 0; iRow < 3; ++iRow)
                    pRoot3D->m_kLocal.m_Rotate.m_pEntry[iRow] = pRotate->m_pEntry[iRow];
                NiAVObject *p3DScale = sp3D; // Q14: root read before the scale call
                p3DScale->m_kLocal.m_fScale = fabsf(TESObjectREFR_GetScale(this));

                TESObjectREFR_StoreRefAttachNodeInitialPosition(this);

                {
                    Actor *pActor = (cFormType == 0x41) ? (Actor *)this : nullptr;
                    if (pActor == nullptr && (iFormFlags.value & 0x100000) != 0)
                    {
                        bhkWorld_Enable(sp3D, false, true, true);
                        NiUpdateData UpdateData;
                        NiAVObject_Update(sp3D, &UpdateData);
                        bhkWorld_Enable(sp3D, true, true, true);
                        if (sp3D->m_kWorldBound.m_fRadius != 0.0f)
                        {
                            // Q14: the offset is built as an unnamed plain NiPoint3
                            data.Location += NiPoint3(data.Location - sp3D->m_kWorldBound.m_kCenter);
                            sp3D->m_kLocal.m_Translate = data.Location;
                        }
                        pActor = (cFormType == 0x41) ? (Actor *)this : nullptr;
                        if (pActor == nullptr)
                            iFormFlags.value &= ~0x100000u;
                    }
                }

                bhkNPCollisionObject_ResetSim(sp3D, true);

                BSFadeNode *pFadeNode = nullptr;
                if (sp3D->TestNiFlag(14))
                {
                    pFadeNode = sp3D->IsFadeNode();
                    if (pFadeNode != nullptr)
                    {
                        BSFadeNode_CheckFadeRadius(pFadeNode, Main_spWorldRoot->spCamera);
                        pFadeNode->m_uiUserData = (uint64)this;
                        TESObjectREFR_CheckAnimsNeedTransformUpdates(this, pFadeNode);
                    }
                }

                if (pObjectReference == (TESBoundObject *)pDoorMarker ||
                    pObjectReference == (TESBoundObject *)pTravelMarker)
                    sp3D->SetAppCulled(true);

                if (TESObjectREFR_GetTeleport(this) != nullptr)
                {
                    if (DoorTeleportData_GetTeleportCell(TESObjectREFR_GetTeleport(this)) != nullptr)
                        TESObjectCELL_SetLowestProcessToMiddleLow(DoorTeleportData_GetTeleportCell(TESObjectREFR_GetTeleport(this)), true);
                }

                if (pFadeNode != nullptr)
                {
                    if (data.pObjectReference == nullptr || !data.pObjectReference->IsMarker())
                    {
                        bool bForceHiResLOD = data.pObjectReference->iFormID == 0x5C;
                        BSAutoReadLock autoLock(&spExtraList->ExtraRWLock);
                        void *pInstanceExtra = ExtraDataList_GetExtraData(spExtraList, 0x35);
                        if (pInstanceExtra != nullptr)
                        {
                            ArgsType args;
                            args.eLODFadeMult = LOD_MULT_NONE;
                            args.uiLoadLevel = 0;
                            args.bPrepareAfterLoad = true;
                            args.bFaceGenModel = false;
                            args.bUseErrorMarker = true;
                            args.bPerformProcess = true;
                            args.bCreateFadeNode = false;
                            args.bLoadTextures = true;
                            BGSObjectInstanceExtra_LoadAndAttach3D(pInstanceExtra, pFadeNode, &args, this, pLoadedData, bForceHiResLOD,
                                          nullptr, bForceHiResLOD);
                        }
                    }
                    TESObjectREFR_AttachEmbeddedWeapons(this, sp3D);
                    TBO_InstanceData *pInstance = ExtraDataList_GetInstanceData(spExtraList);
                    if (pInstance != nullptr)
                        pInstance->AttachObjectData(pFadeNode, this);
                }

                TESObjectREFR_InitAnimation(this);

                {
                    Actor *pActor = (cFormType == 0x41) ? (Actor *)this : nullptr;
                    if (pActor != nullptr)
                    {
                        Actor_InitLightingPropertyPtr(pActor, sp3D);
                        // Q14: the actor cast is repeated for the flag test
                        if (!Actor::HasActorFlag(pActor, 9))
                            BSShaderProperty_SetFlagRecurse(sp3D, BSShaderProperty::BSSP_FLAG_CHARACTER_LIGHT, true, false, BSShaderProperty::BSSP_FLAG_SKEW_SPECULAR_ALPHA);
                        if (pActor->pCurrentProcess != nullptr)
                        {
                            if (Actor_GetProcessLevel(pActor) == 0)
                                AIProcess_ClearFaceAnimationData(pActor->pCurrentProcess);
                            if (AIProcess_GetFadeState(pActor->pCurrentProcess) == 3)
                            {
                                sp3D->m_uiFlags.value &= ~0x2000000000ULL;

                                if (sp3D->TestNiFlag(14))
                                {
                                    BSFadeNode *pFade = sp3D->IsFadeNode();
                                    if (pFade != nullptr)
                                        pFade->fPreviousMaxA = 0.0f;
                                }
                            }
                        }
                    }
                }

                if (TESHavokUtilities_Should3DRagDoll(this, sp3D) && ExtraDataList_GetModelSwap(spExtraList) == nullptr && !ExtraObjectBreakable_ContainsBreakableData(sp3D))
                    TESObjectREFR_RestoreRagDollData(this, nullptr);

                ExtraDataList_RestoreSavedAnimation(spExtraList, this);

                if (pFadeNode != nullptr)
                {
                    BGSModelMaterialSwap *pModel = GetTESModel() ? GetTESModel()->GetMaterialSwap() : nullptr;
                    BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(sp3D, pModel, ExtraDataList_GetMaterialSwap(spExtraList), spInstanceData, nullptr);
                }
            }
        }
    }

    if (data.pObjectReference != nullptr && data.pObjectReference->cFormType != 0x2D)
    {
        if (keywordForm.HasKeyword((BGSKeyword *)PlayerChildKeyword_pForm, false))
            BSFaceGenUtils_ApplyBlendedSkinTintToObject(sp3D);
    }

    if (GetObstacle())
        NavMeshObstacleManager_AddObstacleForReference((NavMeshObstacleManager *)BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, this);

    if (!GetOnLocalMap())
        BSShaderProperty_SetFlagRecurse(sp3D, BSShaderProperty::BSSP_FLAG_HIDE_ON_LOCAL_MAP, true, false, BSShaderProperty::BSSP_FLAG_COUNT);

    if (abBackgroundLoading)
    {
        TESObjectREFR_pBackgroundLoadingRef = nullptr;
        TESObjectREFR_pBackgroundLoading3D = nullptr;
    }

    {
        BSExtraDataByte *pExtra;
        {
            ExtraDataList *pExtraList = spExtraList;
            BSAutoReadLock autoLock(&pExtraList->ExtraRWLock);
            pExtra = (BSExtraDataByte *)BaseExtraList_GetExtraData(&pExtraList->ExtraData, 0x9A);
        }
        if (pExtra != nullptr)
            BSShaderUtil_SetEditorAlphaTestRef(sp3D, pExtra->ucValue);
    }

    if (sp3D != nullptr)
    {
        if (sp3D->TestNiFlag(14))
        {
            BSFadeNode *pFade = sp3D->IsFadeNode();
            if (pFade != nullptr && (NiAVObject_ShouldMandatoryUpdate(pFade) || TESObjectREFR_GetHasMandatoryAnimUpdate(this)))
                pFade->m_uiFlags.value |= 0x10000000ULL;
        }
        TESBoundObject *pCollisionObj = data.pObjectReference;
        if (reinterpret_cast<TESForm *>(pCollisionObj) ==
            ((BGSDefaultObjectManager *)BSTSingletonImplicit_BGSDefaultObjectManager_QInstance())->pObjectArray[BGSDefaultObjectManager::kCollisionMarker])
            Main_AddLoadedComplexSceneObject(this);
    }
    if (sp3D != nullptr && BGSLargeRefData_IsLargeRef(this))
    {
        if (!BGSLargeRefData_ShouldAttachLargeRef(this))
            sp3D->SetAppCulled(true);
    }

    TESProduceForm_UpdateProduce3D(this, sp3D, false);

    // Q14: repeat the land lookup and check the data address. GetLandData is our name.
    if (TestFormFlag(4) && pParentCell != nullptr && TESObjectCELL_GetLand(pParentCell) != nullptr &&
        TESObjectCELL_GetLand(pParentCell)->GetLandData() != nullptr &&
        (TESObjectCELL_GetLand(pParentCell)->GetLandData()->iFlags & 0x20) != 0)
        bhkUtilFunctions_RemoveHavokFromSceneGraph(sp3D);

    if (TESObjectREFR_IsFurniture(this))
    {
        TESBoundObject *pObject = data.pObjectReference;
        if (pObject != nullptr && pObject->cFormType == 0x2A && TESFurniture_ShouldIgnoreNavmeshObstacleCutting(pObject))
        {
            NiPoint3 kDiff(GetBoundMax() - GetBoundMin());
            float fExtent = kDiff.x;
            {
                float fExtentY = kDiff.y;
                if (fExtent <= fExtentY)
                    fExtent = fExtentY;
            }
            float fRadius = fExtent * 0.5f * TESObjectREFR_GetScale(this);
            TESObjectREFR_AttachStaticAvoidNode(this, true, fRadius);
        }
    }

    if (eModelState == 0)
        eModelState = 2;

    return sp3D;
}
