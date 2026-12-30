// Functions of shared/tesforms/objects/TESLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "NiRefObject.h"
#include "NiMatrix3.h"
#include "BaseFormComponent.h"
#include "NiBound.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/FormFactoryBase.h"
#include "shared/TESMagicTargetForm.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "shared/NiTObjectArray.h"
#include "types/BSLight.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/NiNode.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"

// @f4 0x14031fa70  shared/tesforms/objects/TESLight.cpp:531
namespace ns_TESObjectLIGH_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad30[0x38];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class DestructibleObjectData;
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    DestructibleObjectData* data;
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSLocationRefType;
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    BGSLocationRefType* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    BGSTerminal* terminal;
};

// A form's icon.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESIcon();
    virtual ~TESIcon();
    uint8_t pad08[0x8];
};
// A form's message icon.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSMessageIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSMessageIcon();
    virtual ~BGSMessageIcon();
    uint8_t pad08[0x10];
};
// A form's weight.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESWeightForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESWeightForm();
    virtual ~TESWeightForm();
    uint8_t pad08[0x8];
};
// A form's value.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESValueForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESValueForm();
    virtual ~TESValueForm();
    uint8_t pad08[0x8];
};
// A form's equip slot.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSEquipType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSEquipType();
    virtual ~BGSEquipType();
    uint8_t pad08[0x8];
};
// A form's texture.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    uint8_t pad08[0x8];
};

// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    float r;
    float g;
    float b;
};
class BGSSoundDescriptorForm;
class BGSLensFlare;
class BGSGodRays;

// A light.  src: PC_PDB_2019 (class name, bases and field names)
class TESObjectLIGH : public TESBoundAnimObject, public BGSModelMaterialSwap, public TESIcon, public BGSMessageIcon,
                      public TESWeightForm, public TESValueForm, public BGSDestructibleObjectForm, public BGSEquipType,
                      public BGSPropertySheet, public BGSOpenCloseForm, public BGSKeywordForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESObjectLIGH();
    virtual ~TESObjectLIGH();

    // The light's data record.  src: PC_PDB_2019 (struct name); fields src: modding community (CommonLibF4);
    // alignment src: reasoned (the game clears it 8 bytes at a time)
    struct __declspec(align(8)) OBJ_LIGH {
        int32_t time;
        uint32_t radius;
        uint32_t color;
        uint32_t flags;
        float falloffExponent;
        float fov;                        // +14
        float nearDistance;               // +18
        float flickerPeriod;
        float flickerIntensityAmplitude;
        float flickerMovementAmplitude;
        float constant;                   // +28
        float scalar;                     // +2C
        float exponent;                   // +30
        float godRaysNearClip;            // +34
    };

    OBJ_LIGH data;                // +148
    float fFade;                  // +180
    uint32_t pad184;
    BGSSoundDescriptorForm* pSound;   // +188
    TESTexture kGoboTexture;      // +190
    NiColor EmittanceColor;       // +1A0
    BGSLensFlare* pLensFlare;     // +1B0
    BGSGodRays* pGodRays;         // +1B8
};

// Builds an empty light with the default light data.
// src: PC_PDB_2019 0x14031fa70
TESObjectLIGH::TESObjectLIGH()
{
    formType = 0x22;
    pSound = 0;
    memset(&data, 0, sizeof(data));
    data.nearDistance = 0.001f;
    fFade = 1.0f;
    data.fov = 90.0f;
    data.constant = 0.0f;
    data.scalar = 1.0f;
    data.exponent = 2.0f;
    data.godRaysNearClip = 10.0f;
    pLensFlare = 0;
    pGodRays = 0;
}
}   // namespace ns_TESObjectLIGH_ctor

// @f4 0x140320580  shared/tesforms/objects/TESLight.cpp:570
namespace ns_TESObjectLIGH_Clone3D {
extern __declspec(thread) uint32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    uint32_t QLength() const;
    void* pData;
};




template<class K> struct BSTScatterTableDefaultHashPolicy;
template<class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;

template<class Traits> class BSTScatterTableBase
{
public:
    BSTScatterTableBase(void* apSentinel) : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(apSentinel), pTable(0) {}
protected:
    ~BSTScatterTableBase();
public:
    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad18;
    void* pTable;
};

struct BSTScatterTablePad
{
    uint64_t uiPad;
};

template<class Traits> class BSTHashMap_140320580 : public BSTScatterTablePad, public BSTScatterTableBase<Traits>
{
public:
    BSTHashMap_140320580(void* apSentinel) : BSTScatterTableBase<Traits>(apSentinel) {}
};

class NiObject;

typedef BSTScatterTableTraits<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >, 256> CloneMapTraits;
typedef BSTScatterTableTraits<NiObject*, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >, 256> ProcessMapTraits;

extern uint32_t NiObjectNET_ms_eCopyType;
extern char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess
{
public:
    NiCloningProcess(float afScale)
        : m_kCloneMap(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), m_kProcessMap(&BSTScatterTableKernel_deadbeef_NiObject_bool_256),
          m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) { m_kScale.z = afScale; m_kScale.y = afScale; m_kScale.x = afScale; }
    BSTHashMap_140320580<CloneMapTraits> m_kCloneMap;
    BSTHashMap_140320580<ProcessMapTraits> m_kProcessMap;
    uint32_t m_eCopyType;
    char m_cAppendChar;
    NiPoint3 m_kScale;
};

class NiNode;

class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Unk018();
    virtual void Unk020();
    virtual void IsSwitchNode();
    virtual NiNode* IsNode();
    NiObject* Clone(NiCloningProcess& arProcess);
};

class NiObjectNET : public NiObject
{
public:
    void NiObjectNET_SetName_2(const BSFixedString& arName);
    void SetName(const BSFixedString& arName) { NiObjectNET_SetName_2(arName); }
    uint8_t unk10[0xf8];
};

inline bool Bit_140320580(uint64_t f, int n) { return (f >> n) & 1; }

class NiAVObject : public NiObjectNET
{
public:
    NiNode* AsNode() { return Bit_140320580(m_uFlags, 14) ? IsNode() : 0; }
    uint64_t m_uFlags;
};

class NiNode : public NiAVObject
{
public:
};

enum ENUM_LOD_MULT { LOD_MULT_0 };

class BSFadeNode : public NiNode
{
public:
    BSFadeNode();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0x10, true); }
    void SetLODMultType(ENUM_LOD_MULT aeType);
    uint8_t unk110[0xb0];
};


namespace Workshop
{
    bool IsWorkshopItem(const TESObjectREFR& arRef);
    bool IsPowered(TESObjectREFR& arRef);
}

class BGSOpenCloseForm
{
public:
    static bool SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abFlag);
};

class NiLight;

class TESObjectLIGH
{
public:
    virtual void Unk000();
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
    virtual const char* GetFormEditorID();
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
    virtual void Unk270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk290();
    virtual void IncRef();
    virtual void DecRef();
    virtual NiAVObject* Create3D(TESObjectREFR* apRequester);
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d);
    NiLight* GenDynamic(TESObjectREFR* apRef, NiAVObject* apObject, bool abA, bool abB, bool abC, NiPointer<BSLight>* apLight, float afValue, bool abD);
    uint8_t unk008[0x68];
    BSFixedString cModel;
    uint8_t unk078[0xdc];
    uint32_t uiFlags;
    const BSFixedString& GetModelString() const { return cModel; }
};

// src: PC_PDB_2019 0x140320580 (Shared/TESForms/Objects/TESLight.cpp)
void TESObjectLIGH::Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d)
{
    MemoryContextScope scope(0x64);
    arsp3d = 0;
    NiAVObject* p = Create3D(apRequester);
    NiPointer<NiAVObject> sp3D = p;
    if (p)
    {

        if (!cModel.QLength())
        {
            arsp3d = sp3D->AsNode();
            NiAVObject* p3D = arsp3d;
            if (p3D)
                p3D->SetName(BSFixedString(GetFormEditorID()));
        }
        float fScale = 1.0f;
        if (apRequester)
            fScale = apRequester->GetScale();
        NiCloningProcess cloneData(fScale);
        if (cModel.QLength())
        {
            arsp3d = static_cast<NiAVObject*>(sp3D->Clone(cloneData));
        }
        else if (!arsp3d)
        {
            BSFadeNode* pNode = new BSFadeNode;
            arsp3d = pNode;
            pNode->SetLODMultType(static_cast<ENUM_LOD_MULT>(10));
        }
        bool bGen = true;
        if (apRequester && Workshop::IsWorkshopItem(*apRequester))
            bGen = Workshop::IsPowered(*apRequester);
        else
            BGSOpenCloseForm::SetOpenState(apRequester, Bit_140320580(uiFlags, 5), true);
        if (bGen)
            GenDynamic(apRequester, arsp3d, false, false, false, 0, 0.0f, false);
    }
}
}   // namespace ns_TESObjectLIGH_Clone3D

// @f4 0x1403208c0  shared/tesforms/objects/TESLight.cpp:736
namespace ns_TESObjectLIGH_UnClone3D {
// src: modding community (TESObjectLIGH::UnClone3D, reconstructed 1.10.984 PDB, paired by vtable slot)
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

class TESObjectREFR;

class TESObjectLIGH
{
public:
    virtual ~TESObjectLIGH();
    virtual void UnClone3D(TESObjectREFR* reference);
};

void TESObject_ClearRequesterHandle(TESObjectLIGH* object, TESObjectREFR* reference);   // the base class's UnClone3D

void TESObjectLIGH::UnClone3D(TESObjectREFR* pRequester)
{
    MemoryContextScope scope(0x64);
    TESObject_ClearRequesterHandle(this, pRequester);
}
}   // namespace ns_TESObjectLIGH_UnClone3D

// @f4 0x140321bf0  shared/tesforms/objects/TESLight.cpp:682
namespace ns_TESObjectLIGH_LoadGraphics {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// Cell's temporary loading data, stored in thread-local storage.  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;


// NiNode vtable order, only the slots this function calls are named.  // src: PDB 1.10.155
struct NiNode
{
    virtual void v00() {}
    virtual void DeleteThis() {}
    virtual void GetRTTI() {}
    virtual void v03() {}
    virtual NiNode* IsNode_2() { return nullptr; }  // slot 4, +0x20
    virtual void IsSwitchNode() {}
    virtual void IsFadeNode() {}
    virtual void IsMultiBoundNode() {}
    virtual void IsGeometry() {}
    virtual void IsTriStrips() {}
    virtual void IsTriShape() {}
    virtual void IsDynamicTriShape() {}
    virtual void IsSegmentedTriShape() {}
    virtual void IsSubIndexTriShape() {}
    virtual void IsNiGeometry() {}
    virtual void IsNiTriBasedGeom() {}
    virtual void IsNiTriShape() {}
    virtual void IsParticlesGeom() {}
    virtual void IsParticleSystem() {}
    virtual void IsLinesGeom() {}
    virtual void IsLight() {}
    virtual void IsBhkNiCollisionObject() {}
    virtual void IsBhkBlendCollisionObject() {}
    virtual void IsBhkRigidBody() {}
    virtual void IsBhkLimitedHingeConstraint() {}
    virtual void IsbhkNPCollisionObject() {}
    virtual void CreateClone() {}
    virtual void LoadBinary() {}
    virtual void LinkObject() {}
    virtual void RegisterStreamables() {}
    virtual void SaveBinary() {}
    virtual void IsEqual() {}
    virtual void ProcessClone() {}
    virtual void PostLinkObject() {}
    virtual void StreamCanSkip() {}
    virtual void GetStreamableRTTI() {}
    virtual void GetBlockAllocationSize() {}
    virtual void GetGroup() {}
    virtual void SetGroup() {}
    virtual void IsNiControllerManager() {}
    virtual void UpdateControllers() {}
    virtual void PerformOp() {}
    virtual void AttachProperty() {}
    virtual void SetMaterialNeedsUpdate() {}
    virtual void SetDefaultMaterialNeedsUpdateFlag() {}
    virtual void SetAppCulled() {}
    virtual void GetObjectByName() {}
    virtual void SetSelectiveUpdateFlags() {}
    virtual void UpdateDownwardPass() {}
    virtual void UpdateSelectedDownwardPass() {}
    virtual void UpdateRigidDownwardPass() {}
    virtual void UpdateWorldBound() {}
    virtual void UpdateWorldData() {}
    virtual void UpdateTransformAndBounds() {}
    virtual void UpdateTransforms() {}
    virtual void PreAttachUpdate() {}
    virtual void PostAttachUpdate() {}
    virtual void OnVisible() {}
    virtual void AttachChild(NiNode* child, bool firstAvail) {}  // slot 58, +0x1d0
};


// TESModel  // src: PDB 1.10.155
struct TESModel : BaseFormComponent
{
    virtual const char* GetModel() { return nullptr; }  // slot 7, +0x38

    const char* cModel;         // BSFixedString
    void* pTextures;
    void* pMaterials;
    void* pAddons;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

// BGSModelMaterialSwap  // src: PDB 1.10.155

// Stand-in for TESBoundAnimObject and the rest of the primary base chain; the
// BGSModelMaterialSwap base sits at +0x68.  // src: PDB 1.10.155
struct TESBoundAnimObject
{
    virtual void v00() {}
    char pad[0x60];
};

// TESObjectLIGH  // src: PDB 1.10.155
struct TESObjectLIGH : TESBoundAnimObject, BGSModelMaterialSwap
{
    NiNode* LoadGraphics(TESObjectREFR* apRef);
};

NiNode* TESObject_LoadGraphics(TESObjectLIGH* self, TESObjectREFR* apRef);  // TESObject::LoadGraphics  // src: PDB 1.10.155
NiNode* NiNode_ctor(NiNode* self, unsigned int numChildren);     // NiNode::NiNode  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, unsigned __int64 size, unsigned int align, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);             // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// Saves the thread-local tag on construction and restores it on destruction.  // src: PDB 1.10.155
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x64; }
    ~Marker() { etMemContextS = saved; }
};

// Loads the light's model graph; an empty model name yields a bare root node.  // src: PDB 1.10.155
NiNode* TESObjectLIGH::LoadGraphics(TESObjectREFR* apRef)
{
    Marker marker;

    NiNode* graphics;
    NiNode* result;
    if (strlen(GetModel()) != 0)
    {
        graphics = TESObject_LoadGraphics(this, apRef);
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 0x10, true);
        if (memory != nullptr)
            graphics = NiNode_ctor((NiNode*)memory, 0);
        else
        {
            result = nullptr;
            goto done;
        }
    }

    if (graphics != nullptr && graphics->IsNode_2() == nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 0x10, true);
        NiNode* wrapper;
        if (memory != nullptr)
            wrapper = NiNode_ctor((NiNode*)memory, 0);
        else
            wrapper = nullptr;
        wrapper->AttachChild(graphics, true);
        result = wrapper;
    }
    else
    {
        result = graphics;
    }

done:
    return result;
}
}   // namespace ns_TESObjectLIGH_LoadGraphics

// @f4 0x140322320  shared/tesforms/objects/TESLight.cpp:797
namespace ns_FindLight {
extern const NiRTTI NiLight_ms_RTTI;











class NiLight : public NiAVObject {};

// src: PC_PDB_2019 0x140322320
NiLight* FindLight(NiNode* apNode)
{
    NiLight* light = 0;
    if (!apNode)
        return 0;
    for (unsigned int i = 0; i < apNode->m_kChildren.m_usSize && !light; ++i)
    {
        NiAVObject* child = apNode->m_kChildren.m_pBase[i];
        if (child)
        {
            NiPointer<NiAVObject> keepAlive(child);
            if (child->IsNode())
                light = FindLight(static_cast<NiNode*>(child));
            else
            {
                for (const NiRTTI* type = child->GetRTTI(); type; type = type->m_pkBaseRTTI)
                    if (type == &NiLight_ms_RTTI)
                        return static_cast<NiLight*>(child);
            }
        }
    }
    return light;
}
}   // namespace ns_FindLight

// @f4 0x140322c10  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 34 (0x22); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectLIGH;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESObjectLIGH, 34, 6, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_ctor

// @f4 0x140322d20
namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_dtor {
// The destructor of ConcreteFormFactory<TESObjectLIGH, 34>: clears the factory slot of form type 34 (0x22), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectLIGH;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectLIGH, 34>::ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_dtor

// @f4 0x1429c4730  shared/tesforms/objects/TESLight.cpp:129
namespace ns_init_bUseConstant {
// src: PC_PDB_2019 0x1429c4730: bUseConstant. One definition, two functions: its dynamic initializer 0x1429c4730 and its atexit
// destructor 0x142b645f0.
SettingT<INISettingCollection> bUseConstant("bUseConstant:bLightAttenuation", false);
}   // namespace ns_init_bUseConstant

// @f4 0x1429c4790  shared/tesforms/objects/TESLight.cpp:130
// src: PC_PDB_2019 0x1429c4790: bUseLinear. One definition, two functions: its dynamic initializer 0x1429c4790 and its atexit
// destructor 0x142b64630.
SettingT<INISettingCollection> bUseLinear("bUseLinear:bLightAttenuation", false);

// @f4 0x1429c47f0  shared/tesforms/objects/TESLight.cpp:131
namespace ns_init_bUseQuadratic {
// src: PC_PDB_2019 0x1429c47f0: bUseQuadratic. One definition, two functions: its dynamic initializer 0x1429c47f0 and its atexit
// destructor 0x142b64670.
SettingT<INISettingCollection> bUseQuadratic("bUseQuadratic:bLightAttenuation", true);
}   // namespace ns_init_bUseQuadratic

// @f4 0x142b645f0
// src: PC_PDB_2019 0x1429c4730: bUseConstant. One definition, two functions: its dynamic initializer 0x1429c4730 and its atexit
// destructor 0x142b645f0.
SettingT<INISettingCollection> bUseConstant("bUseConstant:bLightAttenuation", false);

// @f4 0x142b64630
namespace ns_atexit_bUseLinear {
// src: PC_PDB_2019 0x1429c4790: bUseLinear. One definition, two functions: its dynamic initializer 0x1429c4790 and its atexit
// destructor 0x142b64630.
SettingT<INISettingCollection> bUseLinear("bUseLinear:bLightAttenuation", false);
}   // namespace ns_atexit_bUseLinear

// @f4 0x142b64670
// src: PC_PDB_2019 0x1429c47f0: bUseQuadratic. One definition, two functions: its dynamic initializer 0x1429c47f0 and its atexit
// destructor 0x142b64670.
SettingT<INISettingCollection> bUseQuadratic("bUseQuadratic:bLightAttenuation", true);

// @f4 0x142b646b0
namespace ns_atexit_sLightFactory {
// Destroys the global ConcreteFormFactory<TESObjectLIGH, 34>: clears the factory slot of form type 34 (0x22), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectLIGH;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectLIGH (form type 34).
extern ConcreteFormFactory<TESObjectLIGH, 34> sLightFactory;

// Destroys the global factory at shutdown.
void atexit_sLightFactory()
{
    sLightFactory.ConcreteFormFactory<TESObjectLIGH, 34>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sLightFactory
