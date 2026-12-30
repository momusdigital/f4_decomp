// Functions of shared/formcomponents/BGSDestructibleObjectForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BaseFormComponent.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "shared/SmartPtr.h"
#include "shared/HandleManager.h"
#include "shared/NiTMapItem.h"
#include "shared/DFALL.h"
#include "types/BGSDebris.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraDataList.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/DestructibleObjectStage.h"
#include "types/BGSSaveLoadGame.h"
#include "types/BGSExplosionData.h"
#include "types/DestructibleObjectData.h"

// @f4 0x140139bd0  shared/formcomponents/BGSDestructibleObjectForm.cpp:2245
namespace ns_BGSDestructibleObjectForm_InitComponent {
// src: PC_PDB_2019 0x140139bd0
// Shared/FormComponents/BGSDestructibleObjectForm.cpp

template <class A, class B> struct BSTTuple;

class TESForm;
class TESFile;
class BGSExplosion;
class BGSModelMaterialSwap;


class TESFileArray;
class TESForm
{
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v028();
    virtual void v030();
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
    virtual void v190();
    virtual void v198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();

    TESFile* GetFile(int auiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    TESFileArray* pSourceFiles;          // 0x08
    unsigned int iFormFlags;     // 0x10
    unsigned int iFormID;        // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;     // 0x1a
    unsigned char pad1b;
    unsigned int pad1c;
};

class BGSExplosion : public TESForm
{
public:
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    unsigned long long unk070;
    unsigned long long unk078;
    unsigned long long unk080;
    unsigned long long unk088;
    unsigned long long unk090;
    unsigned long long unk098;
    unsigned long long unk0a0;
    unsigned long long unk0a8;
    unsigned long long unk0b0;
    unsigned long long unk0b8;
    unsigned long long unk0c0;
    unsigned long long unk0c8;
    unsigned long long unk0d0;
    unsigned long long unk0d8;
    unsigned long long unk0e0;
    unsigned long long unk0e8;
    unsigned long long unk0f0;
    unsigned long long unk0f8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    float Data_fDamage;                  // 0x120
};


class BGSModelMaterialSwap
{
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* apOwner);
};

namespace BGSTypedFormValuePair
{
    union SharedVal;

    void InitItem(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>*& apArray,
                  TESForm* apOwner);
}

struct DestructibleObjectStage
{
    unsigned short unk00;        // 0x00
    unsigned char cFlags;         // 0x02
    unsigned char pad03;         // 0x03
    unsigned int iSelfDamagePerSecond;          // 0x04
    union
    {
        unsigned int uiExplosionID;
        BGSExplosion* pExplosion;
    };                           // 0x08
    union
    {
        unsigned int uiDebrisID;
        BGSDebris* pDebris;
    };                           // 0x10
    unsigned int iDebrisCount;          // 0x18
    unsigned int pad1c;          // 0x1c
    BGSModelMaterialSwap* pModel; // 0x20
    void* pReplacementName;      // 0x28
};

struct DestructibleObjectData
{
    unsigned int uiVersion;      // 0x00
    unsigned char ucStageCount;  // 0x04
    unsigned char ucFlags;       // 0x05
    unsigned short usUnk06;      // 0x06
    DestructibleObjectStage** ppStages; // 0x08
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pStages; // 0x10
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    virtual void InitComponent(TESForm* apOwner);

    DestructibleObjectData* pData; // 0x08
};

void BGSDestructibleObjectForm::InitComponent(TESForm* apOwner)
{
    if (!pData)
        return;

    bool bHasExplosion = false;
    BGSTypedFormValuePair::InitItem(pData->pStages, apOwner);

    for (unsigned int i = 0; i < pData->ucStageCount; ++i)
    {
        if (pData->ppStages[i]->pExplosion)
        {
            unsigned int uitempint = (unsigned int)pData->ppStages[i]->uiExplosionID;
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            pData->ppStages[i]->pExplosion =
                dynamic_cast<BGSExplosion*>(TESForm::GetFormByNumericID(uitempint));
            bHasExplosion = bHasExplosion || (pData->ppStages[i]->pExplosion &&
                                             0.0f < pData->ppStages[i]->pExplosion->Data_fDamage);
            if (!pData->ppStages[i]->pExplosion && apOwner)
                apOwner->GetFormEditorIDLength();
        }
        if (pData->ppStages[i]->pDebris)
        {
            unsigned int uitempint = (unsigned int)pData->ppStages[i]->uiDebrisID;
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            pData->ppStages[i]->pDebris =
                dynamic_cast<BGSDebris*>(TESForm::GetFormByNumericID(uitempint));
            if (!pData->ppStages[i]->pDebris && apOwner)
                apOwner->GetFormEditorIDLength();
        }
        if (pData->ppStages[i]->pModel)
            pData->ppStages[i]->pModel->InitComponent(apOwner);
    }

    if (pData)
    {
        if (bHasExplosion)
            pData->ucFlags |= 0x80;
        else
            pData->ucFlags &= 0x7F;
    }
}
}   // namespace ns_BGSDestructibleObjectForm_InitComponent

// @f4 0x14013c160  shared/formcomponents/BGSDestructibleObjectForm.cpp:1071
namespace ns_BGSDestructibleObjectForm_ApplyTerminalDamage {
class TESFileArray;
class NiAVObject;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESModel {};
class BGSModelMaterialSwap : public TESModel {};
class BGSExplosion;





class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class TESBoundObject : public TESForm {};
struct OBJ_REFR { NiPoint3A rotation, position; TESBoundObject* baseObject; }; // inferred from reference transform and base-form uses

class ExtraDataList
{
public:
    float GetObjectHealth();
    void SetObjectHealth(float health);
    void SetModelSwap(TESModel* model, TESForm* form);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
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
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438();
    virtual void Set3D(NiAVObject* object, bool queueTasks);

    void DetachFromParentRef3D();
    void DetachAllChildRef3D();
    void AttachToParentRef3D();
    void AttachAllChildRef3D();

    TESObjectCELL* pParentCell;                     // +B8
    OBJ_REFR data;                                  // +C0
    LOADED_REF_DATA* pLoadedData;                   // +F0
    BGSInventoryList* pInventoryList;               // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;     // +100
};

// Stage member names are inferred from copying, loading, and applying stages.
class DestructibleObjectStage
{
public:
    unsigned char uiUnknown00; // meaning unknown
    unsigned char healthPercent;
    unsigned int selfDamage;
    BGSExplosion* explosion;
    BGSDebris* debris;
    unsigned int debrisCount;
    BGSModelMaterialSwap* replacementModel;
};

class DestructibleObjectData
{
public:
    unsigned int maxHealth;
    unsigned char stageCount;
    DestructibleObjectStage** stages;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    void ApplyTerminalDamage(TESObjectREFR* apRef);
    bool UpdateCurrentDamageStage(TESObjectREFR* apRef, bool update);
    DestructibleObjectData* pData;
};

inline float RoundUpToWholeFloat(float value)
{
    float whole = static_cast<float>(static_cast<int>(value));
    if (whole - value < 0.0f)
        whole += 1.0f;
    return whole;
}

// src: PC_PDB_2019 0x14013c160
void BGSDestructibleObjectForm::ApplyTerminalDamage(TESObjectREFR* apRef)
{
    float health = apRef->spExtraList.pPtr->GetObjectHealth();
    if (health == -1.0f)
        return;

    unsigned char healthPercent = static_cast<unsigned char>(
        RoundUpToWholeFloat(health * 100.0f / pData->maxHealth));
    unsigned char terminalPercent = 100;
    unsigned int selfDamage = 0;
    TESModel* model = 0;
    for (unsigned int i = 0; i < pData->stageCount; ++i)
    {
        DestructibleObjectStage* stage = pData->stages[i];
        if (stage->healthPercent < healthPercent)
        {
            if (!selfDamage)
                break;
            if (stage->replacementModel)
                model = stage->replacementModel;
        }
        terminalPercent = stage->healthPercent;
        selfDamage = stage->selfDamage;
    }

    if (terminalPercent < healthPercent)
    {
        apRef->spExtraList.pPtr->SetObjectHealth(terminalPercent * 0.01f * pData->maxHealth);
        if (model)
        {
            if (static_cast<bool>((apRef->sInGameFormFlags >> 2) & 1))
            {
                apRef->DetachFromParentRef3D();
                apRef->DetachAllChildRef3D();
            }
            apRef->Set3D(0, true);
            apRef->spExtraList.pPtr->SetModelSwap(model, apRef->data.baseObject);
            if (static_cast<bool>((apRef->sInGameFormFlags >> 2) & 1))
            {
                apRef->AttachToParentRef3D();
                apRef->AttachAllChildRef3D();
            }
        }
        UpdateCurrentDamageStage(apRef, false);
    }
}
}   // namespace ns_BGSDestructibleObjectForm_ApplyTerminalDamage

// @f4 0x14013c5b0  shared/formcomponents/BGSDestructibleObjectForm.cpp:1186
namespace ns_BGSDestructibleObjectForm_CalcDestructionStage {

class TESBoundObject : public TESForm {
};


template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;  // +0x0
};

class BSTSmartPointerIntrusiveRefCount;

class OBJ_REFR {
public:
    float angle[4];                   // +0x00
    float location[4];                // +0x10
    TESBoundObject* objectReference;  // +0x20
    uint64_t unk28;                   // +0x28
};

class BGSInventoryList;

class TESObjectREFR {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    TESObjectCELL* pParentCell;                                               // +0xb8
    OBJ_REFR data;                                                            // +0xc0
    LOADED_REF_DATA* pLoadedData;                                             // +0xf0
    BGSInventoryList* pInventoryList;                                         // +0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +0x100
};


class DestructibleObjectData {
public:
    uint32_t uiHealth;                    // +0x0
    uint8_t cNumStages;                   // +0x4
    DestructibleObjectStage** ppStages;   // +0x8
};


class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    DestructibleObjectData* pData;  // +0x8

    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);
    uint32_t GetMaxHealth(TESObjectREFR* apRef);
    static int CalcDestructionStage(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x14013c5b0
int BGSDestructibleObjectForm::CalcDestructionStage(TESObjectREFR* apRef)
{
    if (apRef) {
        BGSDestructibleObjectForm* pForm = GetDestructionForm(apRef->data.objectReference);
        DestructibleObjectData* pData = pForm ? pForm->pData : 0;
        int iStage = 0;
        if (pData) {
            float fHealth = apRef->spExtraList->GetObjectHealth();
            if (fHealth != -1.0f) {
                float fPercent = fHealth * 100.0f / pForm->GetMaxHealth(apRef);
                float fCeil = (float)(int)fPercent;
                if (fCeil - fPercent < 0.0f)
                    fCeil += 1.0f;
                uint8_t cPercent = (uint8_t)fCeil;
                for (; iStage < pData->cNumStages; ++iStage) {
                    if (pData->ppStages[iStage]->cHealthPercentage < cPercent)
                        return iStage;
                }
                return pData->cNumStages;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}
}   // namespace ns_BGSDestructibleObjectForm_CalcDestructionStage

// @f4 0x14013cb10  shared/formcomponents/BGSDestructibleObjectForm.cpp:1307
extern "C" {
extern float fDangerousObjectExplosionRadius_uValue_str;
extern float fDangerousObjectExplosionDamage_uValue_str;
struct DestructibleData* BGSDestructibleObjectForm_GetDestructionForm(void*);
}

struct Explosive {
    uint8_t base00[0x120];
    float f120;
    float f124;
    float f128;
};

struct Stage {
    uint64_t q00;
    Explosive* exp;
};

struct StageList {
    uint32_t d00;
    uint8_t count;
    uint8_t align05[3];
    Stage** stages;
};

struct DestructibleData {
    uint64_t q00;
    StageList* list;
};

// src: PC_PDB_2019 0x14013cb10
bool LocalFn(void* self) {
    DestructibleData* data = BGSDestructibleObjectForm_GetDestructionForm(self);
    if (data && data->list) {
        uint32_t count = data->list->count;
        for (uint32_t i = 0; i < count; ++i) {
            Explosive* exp = data->list->stages[i]->exp;
            if (exp && exp->f128 >= fDangerousObjectExplosionRadius_uValue_str && exp->f120 >= fDangerousObjectExplosionDamage_uValue_str) {
                return true;
            }
        }
    }
    return false;
}

// @f4 0x14013cb90  shared/formcomponents/BGSDestructibleObjectForm.cpp:1333
class BGSDestructibleObjectForm;
class BGSExplosion;
class TESObjectREFR;
float FloatCeil(float);
class BGSDestructibleObjectForm {
public:
    static BGSDestructibleObjectForm * GetDestructionForm(TESForm *);
    static float CalculateDangerousExplosionDamage(TESObjectREFR * apRef, float afRequiredRadius, float afRequiredDamage, BGSExplosion ** apOutExplosion);
    float CalculateDangerousExplosionDamage(unsigned char, float, float, BGSExplosion **);
};

inline bool bit_24(uint32_t f) { return (f >> 24) & 1; }
inline bool bit_23(uint32_t f) { return (f >> 23) & 1; }

// src: PC_PDB_2019 0x14013cb90
float BGSDestructibleObjectForm::CalculateDangerousExplosionDamage(TESObjectREFR * apRef, float afRequiredRadius, float afRequiredDamage, BGSExplosion ** apOutExplosion)
{
    uint8_t * a1 = (uint8_t *)apRef;
    uint8_t ** a4 = (uint8_t **)apOutExplosion;
    uint32_t *v1;
    uint8_t *self;
    float v2;
    float v3;

    v3 = 3.402823466e+38f;
    if ((((a1 != (uint8_t *)0x0) && (bit_24(*(uint32_t *)(a1 + 0x10)))) && (!bit_23(*(uint32_t *)(a1 + 0x10)))) && (((self = ((uint8_t *)(BGSDestructibleObjectForm::GetDestructionForm((TESForm *)(*(uint8_t **)(a1 + 0xe0))))), self != (uint8_t *)0x0 && (v1 = *(uint32_t **)(self + 8), v1 != (uint32_t *)0x0)) && ((*(uint8_t *)((int64_t)v1 + 5) & 0x80) > 0)))) {
        v2 = ((ExtraDataList *)(*(uint8_t **)(a1 + 0x100)))->GetObjectHealth();
        if (v2 == -1.0f) {
            v2 = (float)*v1;
        }
        if (v2 > 0.0f) {
            v3 = FloatCeil((v2 * 100.0f) / (float)*v1);
            v3 = ((BGSDestructibleObjectForm *)(self))->CalculateDangerousExplosionDamage((uint8_t)(int64_t)v3, afRequiredRadius, afRequiredDamage, (BGSExplosion **)(a4)) ;
        }
    }
    return v3;
}

// @f4 0x14013cd60  shared/formcomponents/BGSDestructibleObjectForm.cpp:1395
namespace ns_BGSDestructibleObjectForm_CalculateDangerousExplosionTerminalTime {
class BGSExplosion;

struct DestructibleObjectStage {
    uint8_t cModelDamageStage;          // +0x0
    uint8_t cHealthPercentage;          // +0x1
    uint8_t cFlags;                     // +0x2
    uint32_t uiSelfDamagePerSecond;     // +0x4
    BGSExplosion* pExplosion;           // +0x8
};

struct DestructibleObjectData {
    uint32_t uiHealth;                  // +0x0
    uint8_t cNumStages;                 // +0x4
    DestructibleObjectStage** ppStages; // +0x8
};


class BGSExplosion {
public:
    uint64_t unk0;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t strFullName_StringData_pData;
    uint64_t unk78;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t pFormEnchanting;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t pFormImageSpaceModifying;
    BGSExplosionData Data;  // +0xd8
};


class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    DestructibleObjectData* pData;  // +0x8
    float CalculateDangerousExplosionTerminalTime(unsigned char acCurrentHealthPercentage, float afRequiredRadius,
                                                  float afRequiredDamage, BGSExplosion** apOutExplosion,
                                                  bool* apOutIsObjectBeingDestroyed);
};

// src: PC_PDB_2019 0x14013cd60
float BGSDestructibleObjectForm::CalculateDangerousExplosionTerminalTime(unsigned char acCurrentHealthPercentage,
                                                                         float afRequiredRadius, float afRequiredDamage,
                                                                         BGSExplosion** apOutExplosion,
                                                                         bool* apOutIsObjectBeingDestroyed)
{
    float fTime = 0.0f;
    uint32_t uiDamagePerSecond = 0;
    float fHealth = (float)pData->uiHealth * (float)acCurrentHealthPercentage * 0.01f;
    for (uint32_t i = 0; i < pData->cNumStages; ++i) {
        DestructibleObjectStage* pStage = pData->ppStages[i];
        if (pStage->cHealthPercentage < acCurrentHealthPercentage) {
            if (!uiDamagePerSecond) {
                break;
            }
            float fStageHealth = (float)pData->uiHealth * (float)pStage->cHealthPercentage * 0.01f;
            fTime += (fHealth - fStageHealth) / (float)uiDamagePerSecond;
            fHealth = fStageHealth;
            if (apOutIsObjectBeingDestroyed && !*apOutIsObjectBeingDestroyed) {
                *apOutIsObjectBeingDestroyed = (pStage->cFlags >> 2) & 1;
            }
            BGSExplosion* pExplosion = pStage->pExplosion;
            if (pExplosion && afRequiredRadius <= pExplosion->Data.fOuterRadius &&
                afRequiredDamage <= pExplosion->Data.fDamage) {
                if (apOutExplosion) {
                    *apOutExplosion = pExplosion;
                }
                return fTime;
            }
        }
        uiDamagePerSecond = pStage->uiSelfDamagePerSecond;
    }
    return -1.0f;
}
}   // namespace ns_BGSDestructibleObjectForm_CalculateDangerousExplosionTerminalTime

// @f4 0x14013d090  shared/formcomponents/BGSDestructibleObjectForm.cpp:1766
namespace ns_BGSDestructibleObjectForm_GetSelfDamage {

class TESObjectREFR
{
public:
	uint8_t unk00[0xE0];
	TESForm* pObjectReference;  // E0
};


struct DestructibleObjectData
{
	unsigned int health;              // 00
	uint8_t numStages;                // 04
	uint8_t pad05[3];
	DestructibleObjectStage** stagesArray;  // 08
};

inline float NiCeil(float f)
{
	float result = (float)(int)f;
	if (result - f < 0.0f)
		result += 1.0f;
	return result;
}

class BGSDestructibleObjectForm
{
public:
	static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);
	unsigned int GetMaxHealth(TESObjectREFR* apRef);
	static unsigned int GetSelfDamage(TESObjectREFR* apRef, float afHealth);

	void* vtbl;
	DestructibleObjectData* pData;  // 08
};

// src: PC_PDB_2019 0x14013d090
unsigned int BGSDestructibleObjectForm::GetSelfDamage(TESObjectREFR* apRef, float afHealth)
{
	if (!apRef || afHealth == 0.0f)
		return 0;
	BGSDestructibleObjectForm* pForm = GetDestructionForm(apRef->pObjectReference);
	if (!pForm)
		return 0;
	DestructibleObjectData* pData = pForm->pData;
	if (!pData)
		return 0;
	const float fPercent = afHealth * 100.0f / (float)pForm->GetMaxHealth(apRef);
	const uint8_t ucPercent = (uint8_t)NiCeil(fPercent);
	unsigned int uiDamage = 0;
	for (unsigned int i = 0; i < pData->numStages; ++i) {
		DestructibleObjectStage* pStage = pData->stagesArray[i];
		if (pStage->cHealthPercentage < ucPercent)
			break;
		uiDamage = pStage->iSelfDamagePerSecond;
	}
	return uiDamage;
}
}   // namespace ns_BGSDestructibleObjectForm_GetSelfDamage

// @f4 0x14013d230  shared/formcomponents/BGSDestructibleObjectForm.cpp:1816
namespace ns_BGSDestructibleObjectForm_ClearDestruction {
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v003();
    virtual NiAVObject* v004();
    virtual void IsSwitchNode();
    virtual NiAVObject* IsFadeNode();

    char pad08[0x108 - 0x08];
    uint64_t uiFlags;
    void SetFlag37() { uiFlags |= 0x2000000000ull; }
    char pad110[0x1a0 - 0x110];
    float f1a0;
    float f1a4;
    char pad1a8[0x1b4 - 0x1a8];
    float f1b4;
    void Set1a0(float f) { f1a0 = f; }
    void Set1a4(float f) { f1a4 = f; }
    void Set1b4(float f) { f1b4 = f; }
};

inline bool TestBit(uint64_t auiFlags, int aiBit) { return (auiFlags >> aiBit) & 1; }
inline bool TestBit32(uint32_t auiFlags, int aiBit) { return (auiFlags >> aiBit) & 1; }
inline bool TestBit8(uint8_t auiFlags, int aiBit) { return (auiFlags >> aiBit) & 1; }

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    uint32_t iHandle;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

class TESForm;
class TESObjectREFR;
class TESObjectCELL;
class QueuedReference;
class TESModel;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};


template <class T>
inline const unsigned int* HandleBits(const BSPointerHandle<T>& arHandle) { return &arHandle.iHandle; }
__declspec(nothrow) bool ResolveHandle(const unsigned int* apHandle, SmartPtr& arSmartPointer);

class ExtraDataList
{
public:
    float GetObjectHealth();
    TESModel* GetModelSwap() const;
};

bool RemoveObjectHealthExtraData(ExtraDataList* apList);
bool RemoveModelSwapExtraData(ExtraDataList* apList);

class TESForm
{
public:
    virtual ~TESForm();

    void SetDestroyed(bool abDestroyed);

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t cInGameFormFlags;
    uint8_t pad1a[6];

};

struct LOADED_REF_DATA
{
    char pad00[0x20];
    uint8_t bFlag0 : 1;
    bool Flag0() const { return bFlag0; }
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088(uint32_t a, uint32_t b);
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual NiAVObject* Get3D() const;

    void DetachFromParentRef3D();
    void DetachAllChildRef3D();
    void AttachToParentRef3D();
    void AttachAllChildRef3D();
    void Enable(bool abResetInventory);
    BSPointerHandle<TESObjectREFR> GetEnableStateParent() const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    char pad30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    char padc0[0xe0 - 0xc0];
    TESForm* pObjectReference;
    char pade8[0xf0 - 0xe8];
    LOADED_REF_DATA* pLoadedData;
    char padf8[0x100 - 0xf8];
    ExtraDataList* pExtraList;

    bool LoadedFlag() const { return pLoadedData ? pLoadedData->Flag0() : false; }
};


class BGSDestructibleObjectForm
{
public:
    virtual ~BGSDestructibleObjectForm();

    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);
    static void UpdateDamageStageNodes(NiAVObject* apObject, unsigned int auiStage);
    static void ClearDestruction(TESObjectREFR* apRef);

    DestructibleObjectData* pData;
};


class TES
{
public:
    void AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, QueuedReference* apQueued, bool abFlag, NiAVObject* apObject);
};



template <class Alloc, class K, class V>
class NiTMapBase
{
public:
    bool RemoveAt(K aKey);
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
};

namespace Destructible
{
    NiTMap<BSPointerHandle<TESObjectREFR>, unsigned int>& QDestructibleObjects();
}

namespace TESObjectREFR_Events
{
    __declspec(nothrow) void SendDestructionStageChanged(const NiPointer<TESObjectREFR>& aspRef, unsigned int auiOldStage, unsigned int auiNewStage);
}

class CombatThreatMap
{
public:
    void RemoveThreat(TESForm* apForm);
};

inline BSPointerHandle<TESObjectREFR> GetHandleFor(TESObjectREFR* apRef)
{
    if ((apRef->uiRefCount & 0x3ff) == 0)
    {
        BSPointerHandle<TESObjectREFR> h;
        h.iHandle = BSUntypedPointerHandle_21_5_hNull;
        return h;
    }
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);

}

__forceinline bool GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arPointer)
{
    return ResolveHandle(HandleBits(arHandle), reinterpret_cast<SmartPtr&>(arPointer));
}

extern float real_bf800000;
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;
extern BGSSaveLoadGame* pSaveLoadGame;
extern TES* tes_2;
extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

void BGSDestructibleObjectForm::ClearDestruction(TESObjectREFR* apRef)
{
    if (!( TestBit32(apRef->iFormFlags, 24) ))
        return;
    BGSDestructibleObjectForm* pForm = GetDestructionForm(apRef->pObjectReference);
    if (apRef->pExtraList->GetObjectHealth() != real_bf800000)
    {
        RemoveObjectHealthExtraData(apRef->pExtraList);
        if (TestBit32(apRef->iFormFlags, 23))
            apRef->SetDestroyed(false);
        if (apRef->pExtraList->GetModelSwap())
        {
            RemoveModelSwapExtraData(apRef->pExtraList);
            if (apRef->Get3D())
            {
                bool bAllow = !(BGSSaveLoadGame_iThreadSpecificFlags & 1);
                BGSSaveLoadGame_iThreadSpecificFlags |= 1;
                if (TestBit32(apRef->cInGameFormFlags, 2))
                {
                    apRef->DetachFromParentRef3D();
                    apRef->DetachAllChildRef3D();
                }
                apRef->v088(0, 0);
                pSaveLoadGame->SetThreadAllowChanges(bAllow);
                tes_2->AttachModel(apRef, apRef->pParentCell, 0, false, 0);
                if (apRef->Get3D())
                {
                    NiAVObject* p3D = apRef->Get3D();
                    if (p3D)
                    {
                        NiAVObject* pNode = p3D->v004();
                        if (pNode && TestBit(pNode->uiFlags, 14))
                        {
                            NiAVObject* pGeom = pNode->IsFadeNode();
                            if (pGeom)
                            {
                                pGeom->f1b4 = 1.0f;
                                pGeom->f1a4 = 1.0f;
                                pGeom->f1a0 = 1.0f;
                                uint64_t* pu = &pGeom->uiFlags; *pu |= 0x2000000000ull;


                            }
                        }
                    }
                    if (!apRef->LoadedFlag())
                        apRef->v085();
                    if (TestBit32(apRef->cInGameFormFlags, 2))
                    {
                        apRef->AttachToParentRef3D();
                        apRef->AttachAllChildRef3D();
                    }
                }
            }
        }
        else if (apRef->Get3D())
        {
            UpdateDamageStageNodes(apRef->TESObjectREFR::Get3D(), 0);
        }
        if (!apRef->GetEnableStateParent().iHandle && TestBit32(apRef->iFormFlags, 11))
            apRef->Enable(true);
        BSPointerHandle<TESObjectREFR> href = GetHandleFor(apRef);
        Destructible::QDestructibleObjects().RemoveAt(href);
        BSTSingletonSDMBase_pinstanceS_CombatThreatMap->RemoveThreat(apRef);
        int cStage = pForm->pData ? pForm->pData->cNumStages : 0;

        const unsigned int* pHandle = HandleBits(apRef->GetHandle());
        NiPointer<TESObjectREFR> spRef;
        ResolveHandle(pHandle, reinterpret_cast<SmartPtr&>(spRef));

        TESObjectREFR_Events::SendDestructionStageChanged(spRef, (uint8_t)cStage, 0);
    }
}
}   // namespace ns_BGSDestructibleObjectForm_ClearDestruction

// @f4 0x14013e930  bsmain/BSUtilities.h:125
// src: rounds a fractional value up from its integer part.
float RoundUpToWholeFloat(float value)
{
    float whole = static_cast<float>(static_cast<int>(value));
    if (whole - value < 0.0f)
        whole += 1.0f;
    return whole;
}
