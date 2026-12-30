// Functions of shared/tesforms/objects/TESObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "shared/Collector.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/Point3.h"
#include "shared/PolymorphicObject.h"
#include "shared/VtableObject.h"
#include "NiPoint3A.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "OBJ_REFR.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "ENUM_FORM_ID.h"
#include "shared/Form.h"
#include "TESObjectREFR.h"
#include "types/TESObject.h"
#include "NiAVObject.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraDataList.h"
#include "AIProcess.h"
#include "Actor.h"
#include "types/BGSSoundTagComponent.h"
#include "enums/BSContainer.h"
#include "enums/COMMAND_REFUSAL_TYPE.h"

// @f4 0x1403234d0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESObject_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1403234f0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESObject_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESObject_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140323530  shared/tesforms/objects/TESObject.cpp:125
enum OBJECT_TYPE
{
    OBJECT_TYPE_NONE = 0
};

struct ObjectTypeInfo
{
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual const char* GetLabel() const = 0;
};

void* ObjectType_FindByType(int aeType);

namespace TESObjectUtil
{
// src: PC_PDB_2019 0x140323530
const char* GetObjectLabelByType(OBJECT_TYPE aeType)
{
    const char* label = "UNKNOWN";
    const ObjectTypeInfo* info = static_cast<const ObjectTypeInfo*>(ObjectType_FindByType(static_cast<int>(aeType)));
    if (info)
    {
        label = info->GetLabel();
    }
    return label;
}
}

// @f4 0x140323560  shared/tesforms/objects/TESObject.cpp:2117
namespace ns_TESObject_ctor {
extern char TESObject_vftable;

void TESForm_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESObject_ctor(VtableObject* object)
{
    TESForm_ctor(object);
    object->vtable = &TESObject_vftable;
    return object;
}
}   // namespace ns_TESObject_ctor

// @f4 0x140323590  shared/tesforms/objects/TESObject.cpp:2121
namespace ns_TESObject_dtor {
struct TESObject {
    void* m_value;
};

extern "C" char TESObject_vftable;
extern "C" void TESForm_dtor(TESObject*);
void TESObject_dtor(TESObject* self) { self->m_value = &TESObject_vftable; TESForm_dtor(self); }
}   // namespace ns_TESObject_dtor

// @f4 0x1403235b0  shared/tesforms/objects/TESObject.cpp:2204
// Reports that this object has no value to give: zero.
int TESObject_GetModelCount()
{
    return 0;
}

// @f4 0x1403235c0  shared/tesforms/objects/TESObject.cpp:2215
// Does nothing (an empty override or callback).
void TESObject_Clone3D()
{
}

// @f4 0x140323630  shared/tesforms/objects/TESObject.cpp:2239
struct Owner {
    uint8_t pad0[0xf0];
    void* child;
};

void BSModelDB_HandleListHead_Clear(void* child);

void TESObject_ClearRequesterHandle(void* unused, Owner* owner)
{
    if (owner != nullptr)
    {
        void* child = owner->child;
        if (child != nullptr)
        {
            BSModelDB_HandleListHead_Clear(child);
        }
    }
}

// @f4 0x140323650  shared/tesforms/objects/TESObject.cpp:2135
namespace ns_TESObject_IsMarker {
class TESForm
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual bool QIsLODLandObject();

    uint64_t SourceFiles_pArray;
    uint32_t flags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

class TESObject : public TESForm
{
public:
    virtual bool IsMarker();
};

class TESModel
{
public:
    // src: PC_PDB_2019 0x1401605e0
    static const char* GetModel(TESForm* form);
    // src: PC_PDB_2019 0x140160560
    static uint32_t GetModelLength(TESForm* form);
};

// src: PC_PDB_2019 0x140323650
bool TESObject::IsMarker()
{
    bool result = (flags >> 23) & 1;
    if (!result)
    {
        switch (formType)
        {
        case 36:
            if (QIsLODLandObject())
                return true;
            break;
        case 27:
            if (_stricmp(TESModel::GetModel(this), "EditorMarker.NIF") == 0)
                result = true;
            break;
        case 34:
            if (TESModel::GetModelLength(this) == 0)
                result = true;
            break;
        case 9:
        case 18:
        case 19:
        case 49:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace ns_TESObject_IsMarker

// @f4 0x140323720  shared/tesforms/objects/TESObject.cpp:2188
namespace ns_TESObject_IsOcclusionMarker {
// Tells whether the object is one of the three occlusion marker statics.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESObject;
extern TESObject* pRoomMarker;         // the occlusion marker statics
extern TESObject* pPlaneMarker;
extern TESObject* pPortalMarker;

// src: RTTI (TESObject)
class TESObject
{
public:
    bool IsOcclusionMarker() const;

    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

bool TESObject::IsOcclusionMarker() const
{
    return formType == 0x24 && (pRoomMarker == this || pPlaneMarker == this || pPortalMarker == this);
}
}   // namespace ns_TESObject_IsOcclusionMarker

// @f4 0x140323750  shared/tesforms/objects/TESObject.cpp:2488
namespace ns_TESObject_ReplaceModel {
// Runs a forwardable request with the memory context set to 100 for the duration.

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct Request {
    Request() : unk08(0), unk10(0), unk18(0), value(0.0f) {}
    float value;
    void* unk08;
    void* unk10;
    int32_t unk18;
};

void ProcessForwardableRequest(void* target, void* request);

class TESObject {
public:
    virtual void V00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V05();
    virtual void V06();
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
    virtual void V32();
    virtual void V33();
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
    virtual void Clone3D();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void ReplaceModel();
    virtual void IncRef();
    virtual void DecRef();
    virtual void* GetTarget(int flags);
    bool Run();
};

bool TESObject_ReplaceModel(TESObject* self)
{
    ContextSave save(100);
    void* target = self->GetTarget(0);
    Request UpdateData;
    ProcessForwardableRequest(target, &UpdateData);
    save.Restore();
    return true;
}
}   // namespace ns_TESObject_ReplaceModel

// @f4 0x1403237d0  shared/tesforms/objects/TESObject.cpp:2517
namespace ns_TESObject_FindGeometryByName {
class Node;
const char* BSFixedString_QString(void* fixedString) throw();

class NiAVObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual Node* GetAsNode();      // 0x20
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void* GetNameOwner();             // 0x40

    char pad08[8];
    char name[8];                             // 0x10 (BSFixedString)

};

class Node : public NiAVObject
{
public:
    char pad[0x128 - 0x18];
    NiAVObject** children;              // 0x128
    char pad2[2];
    uint16_t childCount;                      // 0x132
    NiAVObject* GetAt(uint32_t i) { return children[i]; }
};

NiAVObject* TESObject_FindGeometryByName(NiAVObject* obj, const char* findName);
NiAVObject* TESObject_FindGeometryByName(NiAVObject* pObject, const char* cpName)
{
    if (pObject)
    {
        Node* node = pObject->GetAsNode();
        if (node)
        {
            uint32_t i = node->childCount;
            while (i)
            {
                --i;
                NiAVObject* found = TESObject_FindGeometryByName(node->GetAt(i), cpName);
                if (found)
                    return found;
            }
        }
        else if (pObject->GetNameOwner())
        {
            const char* s = BSFixedString_QString(pObject->name);
            if (s && !_stricmp(cpName, s))
                return pObject;
        }
    }
    return 0;
}
}   // namespace ns_TESObject_FindGeometryByName

// @f4 0x140323890  shared/tesforms/objects/TESObject.cpp:2249
namespace ns_TESObject_GetModelFileName {
struct Arg1;

struct Arg1
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x425];
	unsigned int u440;
};

unsigned __int64 Actor_GetNPC(Arg1*);
unsigned __int64 TESNPC_GetModel(unsigned __int64, unsigned char);
unsigned __int64 TESObjectREFR_GetModel(Arg1*);
unsigned __int64 TESBipedModelForm_GetWorldModel(unsigned __int64, Arg1*);
void TESModel_GetModel_TESForm(unsigned __int64);

void TESObject_GetModelFileName(unsigned __int64 auiArg0, Arg1* apRef)
{
	if (apRef)
	{
	if ((apRef->u1a == 0x41 ? apRef : 0))
	{
	if (((unsigned char)(apRef->u440 >> 5) & 1))
	{
	unsigned __int64 nPC = Actor_GetNPC(apRef);
	unsigned __int64 model = TESNPC_GetModel(nPC, 1);
	if (model)
	{
	return;
	}
	}
	}
	unsigned __int64 model2 = TESObjectREFR_GetModel(apRef);
	if (model2)
	{
	return;
	}
	}
	unsigned __int64 worldModel = TESBipedModelForm_GetWorldModel(auiArg0, apRef);
	if (worldModel)
	{
	return;
	}
	TESModel_GetModel_TESForm(auiArg0);
}
}   // namespace ns_TESObject_GetModelFileName

// @f4 0x140323910  shared/tesforms/objects/TESObject.cpp:2279
namespace ns_TESObject_GetScaledModelFileName {
class TESObject;
class TESObjectREFR;
// The object the formatter names; only the two helpers below touch it.
// src: reasoned name
struct NamedSource;

// The reader's current record id.  src: traced callee
extern "C" const char* TESObject_GetModelFileName(void* self, void* arg);
// The numeric value that goes with the name.  src: traced callee
extern "C" float TESObjectREFR_GetScale(void* arg);

// The engine's printf-like formatter (variadic, own name).  src: traced callee
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds the "<name>.<value>" base string for the source and its argument.
// src: reasoned name (the "%s.%.2f" literal; the string is later completed with a path and extension)
int TESObject_GetScaledModelFileName(TESObject* self, TESObjectREFR* apRef, char* apScaledFileName)
{
    const char* name = TESObject_GetModelFileName(self, apRef);
    float value = TESObjectREFR_GetScale(apRef);
    return FormatTextBuffer(apScaledFileName, 0x104, "%s.%.2f", name, value);
}
}   // namespace ns_TESObject_GetScaledModelFileName

// @f4 0x140323970  shared/tesforms/objects/TESObject.cpp:2290


// src: PC_PDB_2019 0x140323970
void TESObject::GetLODFlatFileName(TESObjectREFR* apRef, char* pnewFileName)
{
    const char* model = GetModelFileName(apRef);
    strcpy_s(pnewFileName, 0x104, "Data\\Meshes\\");
    strcat_s(pnewFileName, 0x104, model);
    size_t len = strlen(pnewFileName);
    strcpy_s(pnewFileName + len - 4, 0x104 - strlen(pnewFileName), "_lod_flat.NIF");
}

// @f4 0x140323a00  shared/tesforms/objects/TESObject.cpp:2303


class TESObjectREFR;
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char*, size_t, const char*);
extern "C" __declspec(dllimport) int __stdcall strcat_s(char*, size_t, const char*);
extern "C" size_t strlen(const char*);

const char* TESObject_GetModelFileName(void*, void*);

void TESObject::GetDirectionalMaterialFilename(TESObjectREFR* b, char* buf, bool flag)
{
    const char* name = TESObject_GetModelFileName(this, b);
    strcpy_s(buf, 0x104, "Data\\Meshes\\");
    strcat_s(buf, 0x104, name);
    if (!flag)
        strcpy_s(&buf[strlen(buf)], 0x104 - strlen(buf), ".Dm");
    else
        strcpy_s(&buf[strlen(buf)], 0x104 - strlen(buf), ".Ds");
}


// @f4 0x140323ac0  shared/tesforms/objects/TESObject.cpp:2324
namespace ns_TESObject_GetScaledDirectionalMaterialFilename {

class TESObject {
public:
    const char* GetModelFileName(TESObjectREFR* apRef);
    void GetScaledDirectionalMaterialFilename(TESObjectREFR* apRef, char* apScaledDirMaterialFilename, bool abSinglePass);
};

int FormatTextBuffer(char* apBuffer, size_t aSize, const char* apFormat, ...);

extern const char str_Dm[];
extern const char str_Ds[];

// src: PC_PDB_2019 0x140323ac0
void TESObject::GetScaledDirectionalMaterialFilename(TESObjectREFR* apRef, char* apScaledDirMaterialFilename, bool abSinglePass)
{
    char pscaledFilename[260];
    const char* pFilename = GetModelFileName(apRef);
    float fScale = apRef->GetScale();
    FormatTextBuffer(pscaledFilename, sizeof(pscaledFilename), "%s.%.2f", pFilename, fScale);
    strcpy_s(apScaledDirMaterialFilename, 260, "Data\\Meshes\\");
    strcat_s(apScaledDirMaterialFilename, 260, pscaledFilename);
    if (!abSinglePass) {
        strcpy_s(apScaledDirMaterialFilename + strlen(apScaledDirMaterialFilename),
                 260 - strlen(apScaledDirMaterialFilename),
                 str_Dm);
    } else {
        strcpy_s(apScaledDirMaterialFilename + strlen(apScaledDirMaterialFilename),
                 260 - strlen(apScaledDirMaterialFilename),
                 str_Ds);
    }
}
}   // namespace ns_TESObject_GetScaledDirectionalMaterialFilename

// @f4 0x140324160  shared/tesforms/objects/TESObject.cpp:2601
namespace ns_TBO_InstanceData_dtor {
// Object whose vtable is installed here (src: RTTI TBO_InstanceData).
struct TBO_InstanceData {
    const void* const* vtable;
};

// vtable of TBO_InstanceData (src: RTTI .?AVTBO_InstanceData@@)
extern const void* const TBO_InstanceData_vftable[];

// src: RTTI (constructor of TBO_InstanceData with nothing to do but install its vtable)
void ConstructTBO_InstanceData(TBO_InstanceData* object)
{
    object->vtable = TBO_InstanceData_vftable;
}
}   // namespace ns_TBO_InstanceData_dtor

// @f4 0x140324180  shared/tesforms/objects/TESObject.cpp:2608
namespace ns_TBO_InstanceData_GetKeywordData {
class TBO_InstanceData;

int TBO_InstanceData_GetKeywordData(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace ns_TBO_InstanceData_GetKeywordData

// @f4 0x140324190  shared/tesforms/objects/TESObject.cpp:2610
// Does nothing (an empty override or callback).
void TBO_InstanceData_DeleteKeywordData()
{
}

// @f4 0x1403241a0  shared/tesforms/objects/TESObject.cpp:2609
// Does nothing (an empty override or callback).
void TBO_InstanceData_CreateKeywordData()
{
}

// @f4 0x1403241b0  shared/tesforms/objects/TESObject.cpp:2611
namespace ns_TBO_InstanceData_GetBlockBashData {
class TBO_InstanceData;

int TBO_InstanceData_GetBlockBashData(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace ns_TBO_InstanceData_GetBlockBashData

// @f4 0x1403241c0  shared/tesforms/objects/TESObject.cpp:2613
// Does nothing (an empty override or callback).
void TBO_InstanceData_DeleteBlockBashData()
{
}

// @f4 0x1403241d0  shared/tesforms/objects/TESObject.cpp:2612
// Does nothing (an empty override or callback).
void TBO_InstanceData_CreateBlockBashData()
{
}

// @f4 0x1403241e0  shared/tesforms/objects/TESObject.cpp:2614
namespace ns_TBO_InstanceData_GetEnchantmentArray {
class TBO_InstanceData;

int TBO_InstanceData_GetEnchantmentArray(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace ns_TBO_InstanceData_GetEnchantmentArray

// @f4 0x1403241f0  shared/tesforms/objects/TESObject.cpp:2616
// Does nothing (an empty override or callback).
void TBO_InstanceData_DeleteEnchantmentArray()
{
}

// @f4 0x140324200  shared/tesforms/objects/TESObject.cpp:2615
// Does nothing (an empty override or callback).
void TBO_InstanceData_CreateEnchantmentArray()
{
}

// @f4 0x140324210  shared/tesforms/objects/TESObject.cpp:2617
namespace ns_TBO_InstanceData_GetMaterialSwapArray {
class TBO_InstanceData;

int TBO_InstanceData_GetMaterialSwapArray(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace ns_TBO_InstanceData_GetMaterialSwapArray

// @f4 0x140324220  shared/tesforms/objects/TESObject.cpp:2619
// Does nothing (an empty override or callback).
void TBO_InstanceData_DeleteMaterialSwapArray()
{
}

// @f4 0x140324230  shared/tesforms/objects/TESObject.cpp:2618
// Does nothing (an empty override or callback).
void TBO_InstanceData_CreateMaterialSwapArray()
{
}

// @f4 0x140324240  shared/tesforms/objects/TESObject.cpp:2620
float TBO_InstanceData_GetWeight()
{
    return -1.0f;
}

// @f4 0x140324250  shared/tesforms/objects/TESObject.cpp:2621
// Returns -1 (all bits set).
int TBO_InstanceData_GetValue() { return -1; }

// @f4 0x140324260  shared/tesforms/objects/TESObject.cpp:2622
namespace ns_TBO_InstanceData_GetHealth {
class TBO_InstanceData;

int TBO_InstanceData_GetHealth(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace ns_TBO_InstanceData_GetHealth

// @f4 0x140324270  shared/tesforms/objects/TESObject.cpp:2623
float TBO_InstanceData_GetColorRemappingIndex()
{
    return 3.402823466e+38f;
}

// @f4 0x140324280  shared/tesforms/objects/TESObject.cpp:2629

// src: PC_PDB_2019
namespace BGSKeywordFunc {
void InterpretKeyword(NiAVObject* ap3D, const BGSKeyword* apKeyword);
}

// The keyword list component of a form.  src: PC_PDB_2019
class BGSKeywordForm {
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual BGSKeyword* GetDefaultKeyword() const;

    void* pUnk08;
    BGSKeyword** pKeywords;
    uint32_t uiNumKeywords;
};


// src: PC_PDB_2019 0x140324280
void TBO_InstanceData::PostAttach3D(NiAVObject* ap3D, TESObjectREFR* apRef) const
{
    BGSKeywordForm* pKeywordForm = GetKeywordData();
    if (pKeywordForm) {
        for (uint32_t i = 0; i < pKeywordForm->uiNumKeywords; ++i)
            BGSKeywordFunc::InterpretKeyword(ap3D, pKeywordForm->pKeywords[i]);
        BGSKeyword* pDefault = pKeywordForm->GetDefaultKeyword();
        if (pDefault)
            BGSKeywordFunc::InterpretKeyword(ap3D, pDefault);
    }
}

// @f4 0x140324300  shared/tesforms/objects/TESObject.cpp:2649
// Does nothing (an empty override or callback).
void TBO_InstanceData_PostApplyMods()
{
}

// @f4 0x140324400  shared/tesforms/objects/TESObject.cpp:790
namespace ns_TESBoundObject_dtor {
struct Items
{
	char data[0x20];
};

struct BGSSoundTagComponent
{
	char data[0x8];
};

struct TESBoundObject
{
	void** pVtable;
	char pad08[0x28];
	Items ObjectTemplate;
	void** pVtable50;
	char pad58[0x8];
	BGSSoundTagComponent SoundTagComponent;
};
extern void* TESBoundObject_vftable[];
void BGSSoundTagComponent_dtor(void* apThis);
extern void* BaseFormComponent_vftable[];
void BGSMod_Template_Items_dtor(void* apThis);
extern void* TESObject_vftable[];
void TESForm_dtor(TESBoundObject* apThis);

void TESBoundObject_dtor(TESBoundObject* apThis)
{
	apThis->pVtable = TESBoundObject_vftable;
	BGSSoundTagComponent_dtor(&apThis->SoundTagComponent);
	apThis->pVtable50 = BaseFormComponent_vftable;
	BGSMod_Template_Items_dtor(&apThis->ObjectTemplate);
	apThis->pVtable = TESObject_vftable;
	TESForm_dtor(apThis);
}
}   // namespace ns_TESBoundObject_dtor

// @f4 0x140324940  shared/tesforms/objects/TESObject.cpp:911
namespace ns_TESBoundObject_CopyBoundData {
struct BOUND_DATA
{
    uint16_t elements[6];
};

struct TESBoundObject
{
    char prefix[32];
    BOUND_DATA BoundData;
};

struct Source
{
    char prefix[32];
    BOUND_DATA value;
};

void TESBoundObject_CopyBoundData(TESBoundObject* destination, const Source* apCopy)
{
    destination->BoundData = apCopy->value;
}
}   // namespace ns_TESBoundObject_CopyBoundData

// @f4 0x140324960  shared/tesforms/objects/TESObject.cpp:929
struct SceneObject;
struct RotationMatrix;

struct BoundsProvider;

typedef void (*ReservedOperation)();

struct BoundsProviderOperations
{
    ReservedOperation reservedSlot0;
    ReservedOperation reservedSlot1;
    ReservedOperation reservedSlot2;
    ReservedOperation reservedSlot3;
    ReservedOperation reservedSlot4;
    ReservedOperation reservedSlot5;
    ReservedOperation reservedSlot6;
    ReservedOperation reservedSlot7;
    ReservedOperation reservedSlot8;
    ReservedOperation reservedSlot9;
    ReservedOperation reservedSlot10;
    ReservedOperation reservedSlot11;
    ReservedOperation reservedSlot12;
    ReservedOperation reservedSlot13;
    ReservedOperation reservedSlot14;
    ReservedOperation reservedSlot15;
    ReservedOperation reservedSlot16;
    ReservedOperation reservedSlot17;
    ReservedOperation reservedSlot18;
    ReservedOperation reservedSlot19;
    ReservedOperation reservedSlot20;
    ReservedOperation reservedSlot21;
    ReservedOperation reservedSlot22;
    ReservedOperation reservedSlot23;
    ReservedOperation reservedSlot24;
    ReservedOperation reservedSlot25;
    ReservedOperation reservedSlot26;
    ReservedOperation reservedSlot27;
    ReservedOperation reservedSlot28;
    ReservedOperation reservedSlot29;
    ReservedOperation reservedSlot30;
    ReservedOperation reservedSlot31;
    ReservedOperation reservedSlot32;
    ReservedOperation reservedSlot33;
    ReservedOperation reservedSlot34;
    ReservedOperation reservedSlot35;
    ReservedOperation reservedSlot36;
    ReservedOperation reservedSlot37;
    ReservedOperation reservedSlot38;
    ReservedOperation reservedSlot39;
    ReservedOperation reservedSlot40;
    ReservedOperation reservedSlot41;
    ReservedOperation reservedSlot42;
    ReservedOperation reservedSlot43;
    ReservedOperation reservedSlot44;
    ReservedOperation reservedSlot45;
    ReservedOperation reservedSlot46;
    ReservedOperation reservedSlot47;
    ReservedOperation reservedSlot48;
    ReservedOperation reservedSlot49;
    ReservedOperation reservedSlot50;
    ReservedOperation reservedSlot51;
    ReservedOperation reservedSlot52;
    ReservedOperation reservedSlot53;
    ReservedOperation reservedSlot54;
    ReservedOperation reservedSlot55;
    ReservedOperation reservedSlot56;
    ReservedOperation reservedSlot57;
    ReservedOperation reservedSlot58;
    ReservedOperation reservedSlot59;
    ReservedOperation reservedSlot60;
    ReservedOperation reservedSlot61;
    ReservedOperation reservedSlot62;
    ReservedOperation reservedSlot63;
    ReservedOperation reservedSlot64;
    ReservedOperation reservedSlot65;
    ReservedOperation reservedSlot66;
    ReservedOperation reservedSlot67;
    ReservedOperation reservedSlot68;
    ReservedOperation reservedSlot69;
    ReservedOperation reservedSlot70;
    ReservedOperation reservedSlot71;
    ReservedOperation reservedSlot72;
    ReservedOperation reservedSlot73;
    ReservedOperation reservedSlot74;
    ReservedOperation reservedSlot75;
    ReservedOperation reservedSlot76;
    ReservedOperation reservedSlot77;
    ReservedOperation reservedSlot78;
    ReservedOperation reservedSlot79;
    bool (*IncludeNamedGeometry)(BoundsProvider* provider);
    ReservedOperation reservedSlot81;
    ReservedOperation reservedSlot82;
    ReservedOperation reservedSlot83;
    ReservedOperation reservedSlot84;
    ReservedOperation reservedSlot85;
    ReservedOperation reservedSlot86;
    ReservedOperation reservedSlot87;
    bool (*CanToggleGeometry)(BoundsProvider* provider);
    void (*SetGeometryEnabled)(BoundsProvider* provider, SceneObject* root, bool enabled);
};

struct BoundsProvider
{
    BoundsProviderOperations* operations;
};

void TESBoundObject_CalcBoundingBoxRecursive(SceneObject* root, Point3& minimum, Point3& maximum, bool& foundGeometry,
                 bool& skippedGeometry, const Point3& translation, const RotationMatrix& rotation,
                 float scale, bool includeNamedGeometry);

bool TESBoundObject_CalcBoundingBox(BoundsProvider* provider, SceneObject* root, Point3& minimum, Point3& maximum,
                  const Point3& translation, const RotationMatrix& rotation, const float& scale)
{
    const bool toggleGeometry = provider->operations->CanToggleGeometry(provider);
    if (toggleGeometry)
        provider->operations->SetGeometryEnabled(provider, root, false);

    bool foundGeometry = false;
    bool skippedGeometry = false;
    const bool includeNamedGeometry = provider->operations->IncludeNamedGeometry(provider);
    TESBoundObject_CalcBoundingBoxRecursive(root, minimum, maximum, foundGeometry, skippedGeometry, translation, rotation, scale,
                 includeNamedGeometry);
    if (!foundGeometry && skippedGeometry)
    {
        if (!includeNamedGeometry)
            TESBoundObject_CalcBoundingBoxRecursive(root, minimum, maximum, foundGeometry, skippedGeometry, translation, rotation, scale, true);
        if (!foundGeometry && skippedGeometry)
        {
            minimum.x = -32768.0f;
            minimum.y = -32768.0f;
            minimum.z = -32768.0f;
            maximum.x = 32767.0f;
            maximum.y = 32767.0f;
            maximum.z = 32767.0f;
        }
    }

    if (toggleGeometry)
        provider->operations->SetGeometryEnabled(provider, root, true);

    return foundGeometry || skippedGeometry;
}

// @f4 0x1403250f0  shared/tesforms/objects/TESObject.cpp:1089
namespace ns_TESBoundObject_GetBoundMin {
struct Float3
{
    float x;
    float y;
    float z;
};

struct TESBoundObject
{
    uint8_t unknown000[0x20];
    int16_t BoundData_BoundMin_x;
    int16_t BoundData_BoundMin_y;
    int16_t BoundData_BoundMin_z;

    Float3 TESBoundObject_GetBoundMin() const;
};

Float3 TESBoundObject::TESBoundObject_GetBoundMin() const
{
    Float3 result;
    result.x = static_cast<float>(BoundData_BoundMin_x);
    result.y = static_cast<float>(BoundData_BoundMin_y);
    result.z = static_cast<float>(BoundData_BoundMin_z);
    return result;
}
}   // namespace ns_TESBoundObject_GetBoundMin

// @f4 0x140325130  shared/tesforms/objects/TESObject.cpp:1095
namespace ns_TESBoundObject_GetBoundMax {
struct Result
{
    float unknown000;
    float unknown004;
    float unknown008;
};

struct TESBoundObject
{
    uint8_t unknown000[0x26];
    int16_t BoundData_BoundMax_x;
    int16_t BoundData_BoundMax_y;
    int16_t BoundData_BoundMax_z;

    Result TESBoundObject_GetBoundMax();
};

Result TESBoundObject::TESBoundObject_GetBoundMax()
{
    Result result;
    result.unknown000 = static_cast<float>(BoundData_BoundMax_x);
    result.unknown004 = static_cast<float>(BoundData_BoundMax_y);
    result.unknown008 = static_cast<float>(BoundData_BoundMax_z);
    return result;
}
}   // namespace ns_TESBoundObject_GetBoundMax

// @f4 0x140325200  shared/tesforms/objects/TESObject.cpp:2784
namespace ns_TESBoundObject_GetAttachedMarkersVisible {
class AlchemyItem;

bool TESBoundObject_GetAttachedMarkersVisible(const AlchemyItem*)
{
    return false;
}
}   // namespace ns_TESBoundObject_GetAttachedMarkersVisible

// @f4 0x140325210  shared/tesforms/objects/TESObject.cpp:2790
// Does nothing (an empty override or callback).
void TESBoundObject_SetAttachedMarkersVisible()
{
}

// @f4 0x140325220  shared/tesforms/objects/TESObject.cpp:1130
uint64_t TESFile_GetTESChunk(uint64_t);
uint64_t TESFile_GetChunkData_uint(uint64_t, uint64_t, uint32_t);

void TESBoundObject_LoadObjectBound(uint64_t self, uint64_t apFile)
{
    if (!(apFile == 0)) {
        const uint64_t callResult241 = TESFile_GetTESChunk(apFile);
        if (!(static_cast<uint32_t>(callResult241) != 0x444e424f)) {
            TESFile_GetChunkData_uint(apFile, self + 0x20, 12);
        }
    }
}

// @f4 0x140325270  shared/tesforms/objects/TESObject.cpp:1146
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48;
    unsigned __int64 member;
};
extern void BGSPreviewTransform_Load(void* member, void* source);

// src: reasoned - forwards a nonnull source to the embedded member's loader.
void LoadMemberIfSourcePresent(Record* record, void* source)
{
    if (source)
        BGSPreviewTransform_Load(&record->member, source);
}

// @f4 0x140325290  shared/tesforms/objects/TESObject.cpp:2797
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
};

void* TESBoundObject_GetSoundTagComponent(UnkObject* self) {
    return &self->unk60;
}

// @f4 0x1403252a0  shared/tesforms/objects/TESObject.cpp:2805
namespace ns_TESBoundObject_GetSoundForTag {
struct TESBoundObject;

struct TESBoundObject
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

void BGSSoundTagComponent_LookupTag(void*);

void TESBoundObject_GetSoundForTag(TESBoundObject* apArg1)
{
    BGSSoundTagComponent_LookupTag(&apArg1->m60);
}
}   // namespace ns_TESBoundObject_GetSoundForTag

// @f4 0x140325540  shared/tesforms/objects/TESObject.cpp:1155
namespace ns_TESBoundObject_Clone3D_TESObject {
class TESObjectREFR;
struct AlchemyItem
{
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void v50();
    virtual void v51();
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
    virtual void* Slot78(void* a, void* b, uint32_t c);

    void* TESBoundObject_Clone3D_TESObject(TESObjectREFR* a, void* b);
};

void* AlchemyItem::TESBoundObject_Clone3D_TESObject(TESObjectREFR* apRequester, void* arsp3d)
{
    return Slot78(apRequester, arsp3d, 0);
}
}   // namespace ns_TESBoundObject_Clone3D_TESObject

// @f4 0x140325560  shared/tesforms/objects/TESObject.cpp:1706
namespace ns_TESBoundObject_Clone3D_bool {
class TESBoundObject;

class TESBoundObject
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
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
	virtual void V50();
	virtual void V51();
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
	virtual void Clone3D();
	virtual void UnClone3D();
	virtual void IsMarker();
	virtual void IsOcclusionMarker();
	virtual void ReplaceModel();
	virtual void IncRef();
	virtual void DecRef();
	virtual unsigned __int64 LoadGraphics();
};

extern __declspec(thread) unsigned int etMemContextS;
void TESBoundObject_CloneLoadedGraphics(TESBoundObject*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void TESBoundObject_Clone3D_bool(TESBoundObject* apThis, unsigned __int64 apRequester, unsigned __int64 arsp3d, bool aDeepCopy)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x64;
	unsigned __int64 r0 = apThis->LoadGraphics();
	TESBoundObject_CloneLoadedGraphics(apThis, apRequester, r0, arsp3d, (unsigned char)((unsigned char)aDeepCopy));
	etMemContextS = v0;
}
}   // namespace ns_TESBoundObject_Clone3D_bool

// @f4 0x1403255f0  shared/tesforms/objects/TESObject.cpp:1721
namespace ns_TESBoundObject_ReplaceModel_TESObject {
// TESBoundObject_ReplaceModel: AlchemyItem, virtual function slot 82 (src: RTTI owner tag).
// Calls TESModel_GetModel_TESForm on the item and forwards its result to the virtual
// function stored at vtable offset 0x2f8.

struct AlchemyItemVTable {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    void* (*slot2f8)(void* self, void* arg);
};

struct AlchemyItem { AlchemyItemVTable* vtable; };


extern "C" void* TESModel_GetModel_TESForm(AlchemyItem* self);

void* TESBoundObject_ReplaceModel(AlchemyItem* self) {
    AlchemyItemVTable* vt = self->vtable;
    void* arg = TESModel_GetModel_TESForm(self);
    return vt->slot2f8(self, arg);
}
}   // namespace ns_TESBoundObject_ReplaceModel_TESObject

// @f4 0x140325630  shared/tesforms/objects/TESObject.cpp:1730
namespace ns_TESBoundObject_ReplaceModel_char {
extern __declspec(thread) volatile int etMemContextS;
bool MagicItem_SyncThreadMemoryContext() { etMemContextS = etMemContextS; return true; }
}   // namespace ns_TESBoundObject_ReplaceModel_char

// @f4 0x140325660  shared/tesforms/objects/TESObject.cpp:1794
namespace ns_TESBoundObject_Activate {
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

class TESBoundObject;

class Actor : public TESObjectREFR {
public:
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown005();
    virtual void Unknown006();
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
    virtual void Unknown050();
    virtual void Unknown051();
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
    virtual void Unknown076();
    virtual void Unknown077();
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
    virtual void Unknown112();
    virtual void Unknown113();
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
    virtual void Unknown139();
    virtual void Unknown140();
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
    virtual void Unknown161();
    virtual void Unknown162();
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
    virtual void Unknown179();
    virtual void Unknown180();
    virtual void Unknown181();
    virtual void Unknown182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void EquipItem(TESBoundObject* item, uint32_t count, bool silent);
};

class AlchemyItem {
public:
    bool TESBoundObject_Activate(TESBoundObject* item, TESObjectREFR* target, TESBoundObject* unused, int count);
};

// Applies the item to the target when it is an actor, through the actor's equip slot; false otherwise.
bool AlchemyItem::TESBoundObject_Activate(TESBoundObject* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* unused, int aiCount)
{
    Actor* actor = dynamic_cast<Actor*>(apActionRef);
    if (actor && apItemActivated) {
        actor->EquipItem(apItemActivated, aiCount, true);
        return true;
    }
    return false;
}
}   // namespace ns_TESBoundObject_Activate

// @f4 0x1403256d0  shared/tesforms/objects/TESObject.cpp:1811
namespace ns_TESBoundObject_GetActivateText {
class TESBoundObject;


class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};


class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;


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
    bool IsCrimeToActivate();
    const char* GetDisplayFullName();

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
};

class TESObject : public TESForm
{
};


template <class T, int N, class Policy>
class BSStringT
{
public:
    int SPrintF(const char* format, ...);
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID type);
};

class TESBoundObject : public TESObject
{
public:
    virtual bool GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString);
};

extern SettingT<GameSettingCollection> sTake;
extern SettingT<GameSettingCollection> sSteal;

// src: PC_PDB_2019 0x1403256d0
bool TESBoundObject::GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString)
{
    bool canTake = TESContainer::ContainerCanHoldType(static_cast<ENUM_FORM_ID>(cFormType));
    if (canTake && apItemActivated)
    {
        int count = apItemActivated->spExtraList.pPtr->GetCount();
        bool crime = apItemActivated->IsCrimeToActivate();
        if (count > 1)
            arstrResultString.SPrintF("%s\n%s (%i)", apItemActivated->GetDisplayFullName(),
                                      crime ? sSteal.uValue.str : sTake.uValue.str, count);
        else
            arstrResultString.SPrintF("%s\n%s", apItemActivated->GetDisplayFullName(),
                                      crime ? sSteal.uValue.str : sTake.uValue.str);
    }
    return canTake;
}
}   // namespace ns_TESBoundObject_GetActivateText

// @f4 0x1403257b0  shared/tesforms/objects/TESObject.cpp:1840
namespace ns_TESBoundObject_CalculateDoFavor {
class TESBoundObject;

extern float real_40000000;
extern void* pPlayer_2;

void AIProcess_ProcessGreet_DIALOGUE_TYPE(void* object, void* source, uint32_t count, uint32_t flags, void* data, void* context, uint8_t first, uint8_t second, uint8_t third, uint8_t fourth);

uint32_t TESBoundObject_CalculateDoFavor(const TESBoundObject* object, Actor* apActor, bool abOwned, uint32_t mode, float afMoralityMult)
{
    if (abOwned != 0)
    {
        if (afMoralityMult > real_40000000)
        {
            AIProcess_ProcessGreet_DIALOGUE_TYPE(apActor->pCurrentProcess, apActor, 4, 0x16, pPlayer_2, nullptr, 0, 0, 1, 0);
            return COMMAND_REFUSAL_MORAL;
        }
    }
    return COMMAND_REFUSAL_NONE;
}
}   // namespace ns_TESBoundObject_CalculateDoFavor

// @f4 0x140325830  shared/tesforms/objects/TESObject.cpp:1897
namespace ns_TESBoundObject_GetLODObjectExists {
class TESForm;
struct Mesh;

const char* TESModel_GetModel_TESForm(TESForm* form);
Mesh* TESModelDB_ExistsIn(const char* path);

Mesh* TESBoundObject_GetLODObjectExists(TESForm* form)
{
    const char* modelPath = TESModel_GetModel_TESForm(form);
    char pnewFileName[260];
    strcpy_s(pnewFileName, sizeof(pnewFileName), "Data\\Meshes\\");
    strcat_s(pnewFileName, sizeof(pnewFileName), modelPath);

    const size_t pathLength = strlen(pnewFileName);
    strcpy_s(pnewFileName + pathLength - 4, sizeof(pnewFileName) - pathLength, "_lod.NIF");
    return TESModelDB_ExistsIn(pnewFileName);
}
}   // namespace ns_TESBoundObject_GetLODObjectExists

// @f4 0x140326c70  shared/tesforms/objects/TESObject.cpp:2078
extern char TESBoundAnimObject_vftable;

void TESBoundObject_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESBoundAnimObject_ctor(VtableObject* object)
{
    TESBoundObject_ctor(object);
    object->vtable = &TESBoundAnimObject_vftable;
    return object;
}

// @f4 0x140326ca0  shared/tesforms/objects/TESObject.cpp:2085
namespace ns_TESBoundAnimObject_dtor {
struct Items
{
	char data[0x20];
};


struct TESBoundAnimObject
{
	void** pVtable;
	char pad08[0x28];
	Items ObjectTemplate;
	void** pVtable50;
	char pad58[0x8];
	BGSSoundTagComponent SoundTagComponent;
};
extern void* TESBoundObject_vftable[];
void BGSSoundTagComponent_dtor(void* apThis);
extern void* BaseFormComponent_vftable[];
void BGSMod_Template_Items_dtor(void* apThis);
extern void* TESObject_vftable[];
void TESForm_dtor(TESBoundAnimObject* apThis);

void TESBoundAnimObject_dtor(TESBoundAnimObject* apThis)
{
	apThis->pVtable = TESBoundObject_vftable;
	BGSSoundTagComponent_dtor(&apThis->SoundTagComponent);
	apThis->pVtable50 = BaseFormComponent_vftable;
	BGSMod_Template_Items_dtor(&apThis->ObjectTemplate);
	apThis->pVtable = TESObject_vftable;
	TESForm_dtor(apThis);
}
}   // namespace ns_TESBoundAnimObject_dtor

// @f4 0x140326cf0  shared/tesforms/objects/TESObject.cpp:2094
namespace ns_TESBoundAnimObject_ReplaceModel {
extern __declspec(thread) volatile int etMemContextS;
bool TESBoundAnimObject_SyncThreadMemoryContext() { etMemContextS = etMemContextS; return true; }
}   // namespace ns_TESBoundAnimObject_ReplaceModel

// @f4 0x140326d20  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESObject_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140326d30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObject_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObject_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObject_lambda_3917b636_operator_call

// @f4 0x140326d80  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObject_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140326e10  game/ai/AIProcess.h:1380
namespace ns_TESObject_lambda_dd34fcf3_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObject_lambda_dd34fcf3_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESObject_lambda_dd34fcf3_operator_call

// @f4 0x140326e40  game/ai/AIProcess.h:1395
namespace ns_TESObject_lambda_430ec14a_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObject_lambda_430ec14a_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESObject_lambda_430ec14a_operator_call

// @f4 0x140326e70  shared/tesforms/objects/TESObject.cpp:2638
namespace ns_TESObject_lambda_1f6c621a_operator_call {
void BGSKeywordFunc_InterpretKeyword(void* apArg1);

int TESObject_lambda_1f6c621a_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BGSKeywordFunc_InterpretKeyword(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESObject_lambda_1f6c621a_operator_call

// @f4 0x140326ea0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObject_lambda_1a958e87_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObject_lambda_1a958e87_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObject_lambda_1a958e87_operator_call

// @f4 0x140326f20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObject_lambda_4a1659e0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObject_lambda_4a1659e0_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObject_lambda_4a1659e0_operator_call

// @f4 0x140326fb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObject_lambda_35999505_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObject_lambda_35999505_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObject_lambda_35999505_operator_call

// @f4 0x140326fd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObject_lambda_35999505_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESObject_lambda_35999505_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObject_lambda_35999505_helper_func_cdecl

// @f4 0x140327020  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObject_lambda_5f0ec73d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObject_lambda_5f0ec73d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESObject_lambda_5f0ec73d_operator_call

// @f4 0x140327070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObject_lambda_5f0ec73d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObject_lambda_5f0ec73d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESObject_lambda_5f0ec73d_helper_func_cdecl

// @f4 0x140327150  game/ai/AIProcess.h:1441
namespace ns_TESObject_lambda_5f82410d_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObject_lambda_5f82410d_operator_call

// @f4 0x140327190  game/ai/AIProcess.h:1453
namespace ns_TESObject_lambda_422b75b6_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESObject_lambda_422b75b6_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESObject_lambda_422b75b6_operator_call

// @f4 0x1403271d0  game/ai/AIProcess.h:1441
namespace ns_TESObject_lambda_75457fb2_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t TESObject_lambda_75457fb2_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_TESObject_lambda_75457fb2_operator_call

// @f4 0x140327200  shared/formcomponents/BGSKeywordForm.h:81
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_1f6c621a {
extern void BGSKeywordFunc_InterpretKeyword(void* collector, void* child);
// src: reasoned name; adds stored children and an optional virtual child to a collector.
void CollectObjectChildren(void* object, void*** arFunc)
{
    char* state = static_cast<char*>(object);
    for (unsigned int index = 0; index < *reinterpret_cast<unsigned int*>(state + 0x18); ++index) {
        void** children = *reinterpret_cast<void***>(state + 0x10);
        BGSKeywordFunc_InterpretKeyword(**arFunc, children[index]);
    }
    typedef void* (*GetAdditionalChild)(void*);
    void** vtable = *static_cast<void***>(object);
    void* child = ((GetAdditionalChild)vtable[7])(object);
    if (child)
        BGSKeywordFunc_InterpretKeyword(**arFunc, child);
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_1f6c621a

// @f4 0x140327270  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_ctor

// @f4 0x1403272a0  shared/formcomponents/BGSMod_Template.h:337
namespace ns_BGSMod_Template_Items_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BGSMod {
namespace Template {
// The items of a mod template.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Items {
public:
    Items();
    virtual ~Items();

    BSTArray items;
};

// src: modding community (Buffout 4 PDB)
Items::Items()
{
}
}
}
}   // namespace ns_BGSMod_Template_Items_ctor

// @f4 0x1403273a0
namespace ns_TBO_InstanceData_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TBO_InstanceData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TBO_InstanceData_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TBO_InstanceData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_TBO_InstanceData_scalar_deleting_dtor

// @f4 0x1403273f0
namespace ns_TESBoundAnimObject_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Items
{
	char data[0x20];
};


struct TESBoundAnimObject
{
	void** pVtable;
	char pad08[0x28];
	Items ObjectTemplate;
	void** pVtable50;
	char pad58[0x8];
	BGSSoundTagComponent SoundTagComponent;
};
extern void* TESBoundObject_vftable[];
void BGSSoundTagComponent_dtor(void* apThis);
extern void* BaseFormComponent_vftable[];
void BGSMod_Template_Items_dtor(void* apThis);
extern void* TESObject_vftable[];
void TESForm_dtor(TESBoundAnimObject* apThis);

TESBoundAnimObject* TESBoundAnimObject_scalar_deleting_dtor(TESBoundAnimObject* apThis, unsigned int auiFlags)
{
	apThis->pVtable = TESBoundObject_vftable;
	BGSSoundTagComponent_dtor(&apThis->SoundTagComponent);
	apThis->pVtable50 = BaseFormComponent_vftable;
	BGSMod_Template_Items_dtor(&apThis->ObjectTemplate);
	apThis->pVtable = TESObject_vftable;
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_TESBoundAnimObject_scalar_deleting_dtor

// @f4 0x140327480
namespace ns_TESBoundObject_scalar_deleting_dtor {
// Vtables installed while this TESBoundObject subobject is initialized (src: RTTI).
extern "C" char TESBoundObject_vftable[];   // TESBoundObject vftable
extern "C" char BaseFormComponent_vftable[];   // BaseFormComponent vftable
extern "C" char TESObject_vftable[];   // TESObject vftable

extern "C" void BGSSoundTagComponent_dtor(void* component);
extern "C" void BGSMod_Template_Items_dtor(void* component);
extern "C" void TESForm_dtor(void* object);
extern "C" void MemoryManager_UpdateInitState(void* registry, void* flag);
extern "C" void MemoryManager_Deallocate(void* registry, void* object, void* unused);

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

// TESBoundObject layout used here: the vptr at 0, a component at 0x30 with its
// own vptr at 0x50, and a further subobject at 0x60 (src: RTTI, vtable slots).
struct TESBoundObject {
    void* vtable;                    // 0x00
    char reserved0[0x30 - 0x08];     // 0x08
    char component[0x50 - 0x30];     // 0x30
    void* componentVtable;           // 0x50
    char reserved1[0x60 - 0x58];     // 0x58
    char subobject[0x40];            // 0x60
};

// TESBoundObject virtual function slot 0 (src: RTTI).
TESBoundObject* TESBoundObject_scalar_deleting_dtor(TESBoundObject* self, int flags)
{
    self->vtable = TESBoundObject_vftable;
    BGSSoundTagComponent_dtor(&self->subobject);
    self->componentVtable = BaseFormComponent_vftable;
    BGSMod_Template_Items_dtor(&self->component);
    self->vtable = TESObject_vftable;
    TESForm_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, nullptr);
    }
    return self;
}
}   // namespace ns_TESBoundObject_scalar_deleting_dtor

// @f4 0x140327510
namespace ns_TESObject_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (TESObject, vtable slot 0 is its scalar deleting destructor)
class TESObject
{
public:
	virtual ~TESObject() { TESForm_dtor(this); }

	void* TESObject_scalar_deleting_dtor(unsigned int flags);
};

void* TESObject::TESObject_scalar_deleting_dtor(unsigned int flags)
{
	this->TESObject::~TESObject();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_TESObject_scalar_deleting_dtor

// @f4 0x140327660  shared/tesforms/objects/TESObject.h:222
namespace ns_TESBoundObject_GetPropertyBridge_TESObject {
// The form's vtable: the handler is at slot 7.  src: reasoned name
struct FormVtbl {
    void* m_pad00[7];
    void (*handle)(void* self);   // +0x38
};

// A form looked up by its type byte.  src: reasoned name
struct IFormFactory {
    FormVtbl* m_pVtable;   // +0x00
};

// The object whose type byte is looked up.  src: reasoned name
struct TESBoundObject {
    uint8_t m_pad00[0x1a];
    uint8_t cFormType;   // +0x1a
    void GetPropertyBridge();
};

// Looks the form up by type.  src: traced callee
extern "C" IFormFactory* IFormFactory_GetFormFactory(uint8_t ucType);

// Runs the form's handler.  src: reasoned name
void TESBoundObject::GetPropertyBridge()
{
    IFormFactory* pForm = IFormFactory_GetFormFactory(cFormType);
    if (pForm != NULL)
        pForm->m_pVtable->handle(pForm);
}
}   // namespace ns_TESBoundObject_GetPropertyBridge_TESObject

// @f4 0x1429c4960  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObject {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObject();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObject() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObject);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObject

// @f4 0x1429c4990  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObject(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429c49a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObject {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObject;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObject(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObject);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObject

// @f4 0x1429c49b0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObject;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObject(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObject);
}

// @f4 0x1429c49c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObject {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObject;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObject(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObject);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObject

// @f4 0x1429c49d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObject {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObject;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObject(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObject);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObject

// @f4 0x1429c49e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObject {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObject;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObject(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObject);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObject

// @f4 0x1429c49f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObject {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObject;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObject(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObject);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObject

// @f4 0x1429c4a00  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESObject {
extern float DEG_1_TESObject;
extern float real_41700000;
extern float DEG_15_TESObject;

void init_DEG_15_TESObject()
{
	DEG_15_TESObject = real_41700000 * DEG_1_TESObject;
}
}   // namespace ns_init_DEG_15_TESObject

// @f4 0x1429c4a20  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESObject {
extern float DEG_TO_RAD_TESObject;
extern float DEG_1_TESObject;

void init_DEG_1_TESObject()
{
    DEG_1_TESObject = DEG_TO_RAD_TESObject;
}
}   // namespace ns_init_DEG_1_TESObject

// @f4 0x1429c4a40  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObject[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObject()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObject, 0);
}

// @f4 0x1429c4a50  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObject {
extern float fHk2BSScaleSC_TESObject;
extern float fBS2HkScaleSC_TESObject;

float init_bhkConvert_fBS2HkScaleSC_TESObject()
{
    fBS2HkScaleSC_TESObject = 1.0f / fHk2BSScaleSC_TESObject;
    return 1.0f / fHk2BSScaleSC_TESObject;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObject

// @f4 0x1429c4a70  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObject {
extern float DEG_15_TESObject;
extern float fMaxAngleToConsiderForwardC_TESObject;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObject()
{
    fMaxAngleToConsiderForwardC_TESObject = DEG_15_TESObject;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObject

// @f4 0x1429c4a90  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObject {
extern float DEG_15_TESObject;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObject;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObject()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObject = DEG_15_TESObject;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObject

// @f4 0x1429c4ab0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESObject {
extern float DEG_1_TESObject;
extern float fSmallAngleS_TESObject;

void init_Movement_Constants_fSmallAngleS_TESObject()
{
    fSmallAngleS_TESObject = DEG_1_TESObject;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObject

// @f4 0x1429c4ad0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObject {
extern float DEG_1_TESObject;
extern float fSmallAngleSpeedS_TESObject;

void init_Movement_Constants_fSmallAngleSpeedS_TESObject()
{
    fSmallAngleSpeedS_TESObject = DEG_1_TESObject;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObject

// @f4 0x1429c4af0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObject {
extern "C" float fBS2HkScaleSC_TESObject;
extern "C" float vBS2HkScaleSC_TESObject;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObject;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObject;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObject()
{
    float v = fBS2HkScaleSC_TESObject;
    vBS2HkScaleSC_TESObject = v;
    vBS2HkScaleSC_m128_f32_1_TESObject = v;
    vBS2HkScaleSC_m128_f32_2_TESObject = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObject

// @f4 0x1429c4b20  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObject {
extern "C" float fHk2BSScaleSC_TESObject;
extern "C" float vHk2BSScaleSC_TESObject;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObject;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObject;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObject()
{
    float v = fHk2BSScaleSC_TESObject;
    vHk2BSScaleSC_TESObject = v;
    vHk2BSScaleSC_m128_f32_1_TESObject = v;
    vHk2BSScaleSC_m128_f32_2_TESObject = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObject

// @f4 0x142b646e0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b64740
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObject()
{
}

// @f4 0x142b64750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObject {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObject()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObject

// @f4 0x142b64760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObject {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObject()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObject

// @f4 0x142b64770
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObject {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObject()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObject

// @f4 0x142b64780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObject {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObject()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObject

// @f4 0x142b64790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObject {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObject()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObject
