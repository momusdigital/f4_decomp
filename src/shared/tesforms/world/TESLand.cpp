// Functions of shared/tesforms/world/TESLand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "NiPoint2.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <float.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <cstdint>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "shared/ArrayCount.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/NiColorA.h"
#include "shared/PolymorphicObject.h"
#include "shared/TESChildCell.h"
#include "shared/QueuedFile.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "NiPointer.h"
#include "shared/BSStringT.h"
#include "shared/CFilter.h"
#include "shared/NiColor.h"
#include "hknpCollisionTypes.h"
#include "shared/IFormFactory.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/TargetStruct.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "fields/TESObjectLAND.h"
#include "types/tagRECT.h"
#include "types/BSGeometry.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/NiRTTI.h"
#include "types/hknpBSMaterialProperties.h"
#include "types/NiNode.h"
#include "types/TESLandTexture.h"
#include "types/BSTriShape.h"
#include "types/CHAR_NORM.h"
#include "types/TESObjectCELL.h"
#include "types/ScrapHeap.h"
#include "types/hkbEventPayload.h"
#include "types/hknpBSMaterial.h"
#include "types/OBJ_LAND.h"
#include "types/TESWaterForm.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TBO_InstanceData.h"
#include "types/FORM.h"
#include "types/FORM_GROUP.h"
#include "types/TESModel.h"
#include "types/COORD_DATA.h"
#include "types/ExtraDataList.h"
#include "types/INTERIOR_DATA.h"
#include "types/NavMeshArray.h"

// @f4 0x14039c3b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLand_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLand_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLand_lambda_3917b636_operator_call

// @f4 0x14039c400  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLand_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESLand_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESLand_lambda_4b841932_operator_call

// @f4 0x14039c450  shared/tesforms/world/TESLand.cpp:566
namespace ns_TESObjectLAND_ctor {
// src: PC_PDB_2019 0x14039c450
// Shared/Forms/TESObjectLAND.cpp

class TESFile;

template <class T>
class NiPointer_14039c450
{
public:
    NiPointer_14039c450() : m_pObject(0) {}

    T* m_pObject;
};

// TESForm, only what this constructor touches.  src: modding community (layout)
class TESForm
{
public:
    TESForm() throw();
    virtual ~TESForm();

    TESFile** pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};


extern bool TESObjectLAND_bStaticsDefined;          // the LoadedLandData pool is initialised
extern unsigned int TESObjectLAND_iLANDsinuse;  // the number of TESObjectLAND objects built

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData
    {
        static void InitSDM() throw();
    };

    TESObjectLAND() throw();
    virtual ~TESObjectLAND();

    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    NiPointer_14039c450<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

TESObjectLAND::TESObjectLAND() throw()
{
    if (!TESObjectLAND_bStaticsDefined)
    {
        LoadedLandData::InitSDM();
        TESObjectLAND_bStaticsDefined = true;
    }
    Data = OBJ_LAND();
    pParentCell = 0;
    pLoadedData = 0;
    unsigned char& type = cFormType;
    type = 0x4b;  // FORM_TYPE LAND
    ++TESObjectLAND_iLANDsinuse;
}
}   // namespace ns_TESObjectLAND_ctor

// @f4 0x14039c4c0  shared/tesforms/world/TESLand.cpp:589
namespace ns_TESObjectLAND_dtor {
struct TESObjectLAND;
struct QueuedFile;

struct TESObjectLAND
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x10];
    QueuedFile* m38; // +0x38
};

struct QueuedFile
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};


extern __declspec(thread) int etMemContextS;
extern int TESObjectLAND_iLANDsinuse;
extern unsigned char TESChildCell_vftable[];
extern unsigned char TESObjectLAND_vftable_TESForm[];
extern unsigned char TESObjectLAND_vftable_TESChildCell[];
void TESForm_dtor(void*);
void TESForm_ClearData(void*);
void TESObjectLAND_UnLoadVertices(void*);

void TESObjectLAND_dtor(TESObjectLAND* apArg1)
{
    apArg1->m0 = TESObjectLAND_vftable_TESForm;
    apArg1->m20 = TESObjectLAND_vftable_TESChildCell;
    int value = etMemContextS;
    etMemContextS = 0x69;
    TESObjectLAND_UnLoadVertices(apArg1);
    --TESObjectLAND_iLANDsinuse;
    TESForm_ClearData(apArg1);
    TESObjectLAND_UnLoadVertices(apArg1);
    etMemContextS = value;
    if (apArg1->m38 != 0)
    {
        QueuedFile* value5 = apArg1->m38;
        long count0 = _InterlockedDecrement((long*)&apArg1->m38->iRefCount);
        if (count0 == 0)
        {
            value5->vf0(1);
        }
    }
    apArg1->m20 = TESChildCell_vftable;
    TESForm_dtor(apArg1);
}
}   // namespace ns_TESObjectLAND_dtor

// @f4 0x14039c570  shared/tesforms/world/TESLand.cpp:880
namespace ns_TESObjectLAND_CreateDuplicateForm {
// Duplicates the land as any form does (never with an editor ID) and returns the copy as land.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

template <class Key, class Value> class BSTHashMap;

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    TESForm* TESForm_CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // TESForm's CreateDuplicateForm (src: CommonLibF4 TESForms.h, slot 0C)
};

// src: RTTI (TESObjectLAND)
class TESObjectLAND : public TESForm
{
public:
    TESForm* TESObjectLAND_CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // CreateDuplicateForm
};

TESForm* TESObjectLAND::TESObjectLAND_CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*>* apCopyMap)
{
    return dynamic_cast<TESObjectLAND*>(TESForm::TESForm_CreateDuplicateForm(false, apCopyMap));
}
}   // namespace ns_TESObjectLAND_CreateDuplicateForm

// @f4 0x14039cf00  shared/tesforms/world/TESLand.cpp:2810
namespace ns_TESObjectLAND_SetFormID {
// src: PC_PDB_2019 0x14039cf00

class NiNode;
class TESObjectCELL;

// The visibility callback the pre-culled object map keeps for a form.
void UpdateGrassVisibility(void* data, bool visible);

// A fixed-capacity object array of the scene graph: 16-bit capacity and count.
struct NiObjectArray {
public:
    NiAVObject** data;      // 0x00
    uint16_t capacity;      // 0x08
    uint16_t size;          // 0x0A

    NiAVObject* GetAt(uint16_t index) const
    {
        if (index >= size)
            return nullptr;
        return data[index];
    }
};

// The scene-graph node a cell's 3D is built on.
class NiNode {
public:
    uint8_t unk00[0x128];
    NiObjectArray children;  // 0x128
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace BSPreCulledObjects {
    void UpdateIDto3DMap(uint32_t aiID, NiAVObject* apObject);
    void AddVisibilityCallBackForID(uint32_t aiID, const BSTTuple<void (*)(void*, bool), void*>& callback);
}

// The land record's own data block.
struct OBJ_LAND {
    uint32_t flags;    // 0x00
    uint32_t unk04;    // 0x04
};

class TESForm {
public:
    virtual void SetFormID(uint32_t aiID, bool abUpdateFile);
    bool IsCreated() const;

    uint32_t unk08;    // 0x08
    uint32_t unk0c;    // 0x0C
    uint32_t iFormFlags;    // 0x10
    uint32_t formID;   // 0x14
    uint32_t unk18;    // 0x18
    uint32_t unk1c;    // 0x1C
};

class TESObjectCELL {
public:
    NiNode* Get3D() const;

    uint8_t unk00[0x30];
};

class TESObjectLAND : public TESForm, public TESChildCell {
public:
    virtual void SetFormID(uint32_t aiID, bool abUpdateFile);

    OBJ_LAND Data;               // 0x28
    TESObjectCELL* pParentCell;  // 0x30
    QueuedFile* spQueuedTextures;      // 0x38
    void* pLoadedData;           // 0x40
};

void TESObjectLAND::SetFormID(uint32_t aiID, bool abUpdateFile)
{
    const bool loading = (Data.flags & 0x400) != 0;
    if (pLoadedData && !loading && !IsCreated()) {
        BSPreCulledObjects::UpdateIDto3DMap(formID, nullptr);

        NiNode* pNode = pParentCell->Get3D();
        NiAVObject* pObject = pNode ? pNode->children.GetAt(2) : nullptr;
        BSPreCulledObjects::UpdateIDto3DMap(aiID, pObject);

        if (pParentCell) {
            BSTTuple<void (*)(void*, bool), void*> callback;
            callback.first = &UpdateGrassVisibility;
            callback.second = pParentCell;
            BSPreCulledObjects::AddVisibilityCallBackForID(formID, callback);
        }
    }
    TESForm::SetFormID(aiID, abUpdateFile);
}
}   // namespace ns_TESObjectLAND_SetFormID

// @f4 0x14039cfc0  shared/tesforms/world/TESLand.cpp:890
namespace ns_TESObjectLAND_ClearData {
class TESObjectLAND;
void TESForm_ClearData(void*);
void TESObjectLAND_UnLoadVertices(void*);

void TESObjectLAND_ClearData(TESObjectLAND* apArg1)
{
    TESForm_ClearData(apArg1);
    TESObjectLAND_UnLoadVertices(apArg1);
}
}   // namespace ns_TESObjectLAND_ClearData

// @f4 0x14039cff0  shared/tesforms/world/TESLand.cpp:3203
namespace ns_TESObjectLAND_SetAltered {
// Marks the land altered or not as any form does; when altered, its parent cell is marked altered too.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.
class TESFile;
class TESForm;
class TESBoundObject;
class BGSVoiceType;
template <class Key, class Value> class BSTHashMap;

namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}


// src: RTTI (TESForm); slots and members after CommonLibF4 TESForms.h.
class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    void TESForm_SetAltered(bool altered);   // TESForm's SetAltered (slot 29)

    virtual void InitializeData();                                                         // 07
    virtual void ClearData();                                                              // 08
    virtual bool Load(TESFile* file);                                                      // 09
    virtual bool LoadPartial(TESFile* file);                                               // 0A
    virtual bool LoadEdit(TESFile* file);                                                  // 0B
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // 0C
    virtual bool AddChange(uint32_t changeFlags);                                          // 0D
    virtual void RemoveChange(uint32_t changeFlags);                                       // 0E
    virtual bool FindInFileFast(TESFile* file);                                            // 0F
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buffer) const;                           // 10
    virtual void SaveGame(BGSSaveFormBuffer* buffer);                                      // 11
    virtual void LoadGame(BGSLoadFormBuffer* buffer);                                      // 12
    virtual void InitLoadGame(BGSLoadFormBuffer* buffer);                                  // 13
    virtual void FinishLoadGame(BGSLoadFormBuffer* buffer);                                // 14
    virtual void Revert(BGSLoadFormBuffer* buffer);                                        // 15
    virtual void InitItemImpl();                                                           // 16
    virtual TESFile* GetRevertFile() const;                                                // 17
    virtual TESFile* GetDescriptionOwnerFile() const;                                      // 18
    virtual uint8_t GetSavedFormType() const;                                              // 19 (ENUM_FORM_ID)
    virtual void GetFormDetailedString(char* buffer, uint32_t size) const;                 // 1A
    virtual bool GetKnown() const;                                                         // 1B
    virtual bool GetRandomAnim() const;                                                    // 1C
    virtual bool GetPlayable(const TBO_InstanceData* data) const;                          // 1D
    virtual bool IsHeadingMarker() const;                                                  // 1E
    virtual bool IsHeadtrackMarker() const;                                                // 1F
    virtual bool GetDangerous() const;                                                     // 20
    virtual bool QHasCurrents() const;                                                     // 21
    virtual bool GetObstacle() const;                                                      // 22
    virtual bool QIsLODLandObject() const;                                                 // 23
    virtual bool GetOnLocalMap() const;                                                    // 24
    virtual bool GetMustUpdate() const;                                                    // 25
    virtual void SetOnLocalMap(bool value);                                                // 26
    virtual bool GetIgnoredBySandbox() const;                                              // 27
    virtual void SetDelete(bool deleted);                                                  // 28
    virtual void SetAltered(bool altered);                                                 // 29
    virtual void SaveObjectBound();                                                        // 2A
    virtual void LoadObjectBound(TESFile* file);                                           // 2B
    virtual void SavePreviewTransform(uint32_t chunkID);                                   // 2C (CHUNK_ID)
    virtual void LoadPreviewTransform(TESFile* file);                                      // 2D
    virtual bool IsBoundObject() const;                                                    // 2E
    virtual bool IsObject() const;                                                         // 2F
    virtual bool IsMagicItem() const;                                                      // 30
    virtual bool IsWater() const;                                                          // 31
    virtual TESObjectREFR* IsReference();                                                  // 33
    virtual const TESObjectREFR* IsReference() const;                                      // 32
    virtual uint32_t GetRefCount() const;                                                  // 34
    virtual const char* GetTextForParsedSubTag(const BSFixedString& subTag) const;         // 35
    virtual void Copy(TESForm* copy);                                                      // 36
    virtual bool BelongsInGroup(FORM* groupFORM, bool allowParentGroups, bool currentOnly);   // 37
    virtual void CreateGroupData(FORM* outGroupFORM, FORM_GROUP* parentGroup);             // 38
    virtual uint32_t GetFormEditorIDLength() const;                                        // 39
    virtual const char* GetFormEditorID() const;                                           // 3A
    virtual bool SetFormEditorID(const char* editorID);                                    // 3B
    virtual bool IsParentForm();                                                           // 3C
    virtual bool IsParentFormTree();                                                       // 3D
    virtual bool IsFormTypeChild(uint8_t type);                                            // 3E
    virtual bool LoopingActivate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef);  // 3F
    virtual bool Activate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef, TESBoundObject* objectToGet,
                          int32_t count);                                                  // 40
    virtual void SetFormID(uint32_t id, bool updateFile);                                  // 41
    virtual const char* GetObjectTypeName() const;                                         // 42
    virtual bool QAvailableInGame() const;                                                 // 43
    virtual BGSMod::Template::Items* GetObjectTemplate();                                  // 44
    virtual BGSPreviewTransform* GetPreviewTransform();                                    // 45
    virtual BGSSoundTagComponent* GetSoundTagComponent();                                  // 46
    virtual uint32_t GetFilledSlots() const;                                               // 47
    virtual uint32_t GetFilledSlotsImpl() const;                                           // 48
    virtual float GetDesirability(TBO_InstanceData* instanceData, const TESForm* user) const;   // 49

    TESFileArray* sourceFiles;          // 08 (TESFileContainer)
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A (ENUM_FORM_ID)
    unsigned char unknown01B[0x5];
};


// src: RTTI (TESObjectLAND; TESChildCell at +0x20); parentCell after CommonLibF4 TESForms.h
class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    void TESObjectLAND_SetAltered(bool altered);   // TESObjectLAND's SetAltered (slot 29)

    unsigned char unknown028[0x8];   // data
    TESObjectCELL* parentCell;       // 030
};

void TESObjectLAND::TESObjectLAND_SetAltered(bool abVal)
{
    TESForm::TESForm_SetAltered(abVal);
    if (abVal && parentCell)
        parentCell->SetAltered(true);
}
}   // namespace ns_TESObjectLAND_SetAltered

// @f4 0x14039d030  shared/tesforms/world/TESLand.cpp:3221
namespace ns_TESObjectLAND_BelongsInGroup {
extern uint32_t formEnumString_2_iFormString;


struct TESForm {
    void** vtable;
};

struct TESObjectLAND {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    TESForm* handler;
};

bool TESForm_FormIDMatchesWithoutIndex(TESForm* handler, uint32_t id);

bool TESObjectLAND_BelongsInGroup(TESObjectLAND* self, FORM* apGroupFORM, bool abAllowParentGroups)
{
    if (apGroupFORM && apGroupFORM->form == formEnumString_2_iFormString) {
        uint32_t kind = apGroupFORM->iFormID;
        TESForm* handler = self->handler;
        switch (kind) {
        case 6:
            if (!abAllowParentGroups)
                return false;
        case 8:
        case 9:
            if (TESForm_FormIDMatchesWithoutIndex(handler, apGroupFORM->flags))
                return (bool)(apGroupFORM->iFormID != 8);
            return false;
        default:
            if (!abAllowParentGroups)
                return false;
            return ((bool (*)(TESForm*, FORM*, bool))handler->vtable[0x1b8 / 8])(handler, apGroupFORM, abAllowParentGroups);
        }
    }
    return false;
}
}   // namespace ns_TESObjectLAND_BelongsInGroup

// @f4 0x14039d0a0  shared/tesforms/world/TESLand.cpp:3283
namespace ns_TESObjectLAND_CreateGroupData {

class TESObjectLAND : public TESForm, public TESChildCell {
public:
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    unsigned Data;
    TESObjectCELL* pParentCell;
};

extern const unsigned formEnumString_2_iFormString;
enum GroupType { InteriorSubBlock = 3, ExteriorSubBlock = 5, CellChildren = 6, TemporaryChildren = 9 };

// src: PC_PDB_2019 0x14039d0a0
void TESObjectLAND::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (!apOutGroupFORM)
        return;
    apOutGroupFORM->form = 0;
    if (!apParentGroup)
        return;

    // Q14: The separate cell and ID reads and the group field store order affect code generation.
    TESObjectCELL* cell = pParentCell;
    const unsigned cellID = pParentCell->iFormID;
    switch (apParentGroup->GroupData.iFormID) {
    case InteriorSubBlock:
    case ExteriorSubBlock:
        if (apParentGroup->GroupData.flags == cell->GetGroupSubBlockKey()) {
            apOutGroupFORM->form = formEnumString_2_iFormString;
            apOutGroupFORM->iFormID = CellChildren;
            apOutGroupFORM->iVersionControl = 0;
            apOutGroupFORM->flags = cellID;
            apOutGroupFORM->length = 0;
        }
        break;
    case CellChildren:
        if (apParentGroup->GroupData.flags == cellID) {
            apOutGroupFORM->form = formEnumString_2_iFormString;
            apOutGroupFORM->iFormID = TemporaryChildren;
            apOutGroupFORM->flags = pParentCell->iFormID;
            apOutGroupFORM->iVersionControl = 0;
            apOutGroupFORM->length = 0;
        }
        break;
    }
}
}   // namespace ns_TESObjectLAND_CreateGroupData

// @f4 0x14039d150  shared/tesforms/world/TESLand.cpp:4845
namespace ns_TESObjectLAND_FillLands8 {
class TESDataHandler;
class TESWorldSpace;
class TESObjectLAND;

struct LandLoadedData {
    unsigned char pad[0x6560];
    int cellX;
    int cellY;
};

class TESObjectCELL {
public:
    unsigned char pad0[0x40];
    unsigned char cellFlags;
    unsigned char pad1[0x87];
    TESWorldSpace *pWorld;
    void GetDataXandY(int &arX, int &arY) const;
    TESObjectLAND *GetLand();
};

class TESObjectLAND {
public:
    unsigned char pad0[0x30];
    TESObjectCELL *pParentCell;
    unsigned char pad1[0x8];
    LandLoadedData *pLoadedData;

    bool LoadVertices(bool abLoad3D, bool abCreateHavokData);
    void FillLands8(TESObjectLAND **pL8, bool abForceLoad, bool *apLoaded);
};

class TESDataHandler {
public:
    TESObjectCELL *GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace *apWorldSpace, bool abCreateCell);
};

extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: PC_PDB_2019 0x14039d150
void TESObjectLAND::FillLands8(TESObjectLAND **pL8, bool abForceLoad, bool *apLoaded)
{
    if (!pL8)
        return;

    int iy, ix;
    (void)iy;
    if (pLoadedData) {
        ix = pLoadedData->cellX;
        iy = pLoadedData->cellY;
    } else if (pParentCell) {
        pParentCell->GetDataXandY(ix, iy);
    } else {
        ix = 0;
        iy = 0;
    }

    TESObjectCELL *pCell;
    {
        TESDataHandler *pDH = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix - 1), (short)(iy + 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[0] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[0] = pCell->GetLand();
            pL8[0]->LoadVertices(false, true);
            apLoaded[0] = true;
        } else {
            pL8[0] = 0;
        }
    }
    {
        TESDataHandler *pDH = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix), (short)(iy + 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[1] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[1] = pCell->GetLand();
            pL8[1]->LoadVertices(false, true);
            apLoaded[1] = true;
        } else {
            pL8[1] = 0;
        }
    }
    {
        TESDataHandler *pDH = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix + 1), (short)(iy + 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[2] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[2] = pCell->GetLand();
            pL8[2]->LoadVertices(false, true);
            apLoaded[2] = true;
        } else {
            pL8[2] = 0;
        }
    }
    {
        TESDataHandler *pDH = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix - 1), (short)(iy), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[3] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[3] = pCell->GetLand();
            pL8[3]->LoadVertices(false, true);
            apLoaded[3] = true;
        } else {
            pL8[3] = 0;
        }
    }
    {
        TESDataHandler *pDH = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix + 1), (short)(iy), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[4] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[4] = pCell->GetLand();
            pL8[4]->LoadVertices(false, true);
            apLoaded[4] = true;
        } else {
            pL8[4] = 0;
        }
    }
    {
        TESDataHandler *pDH = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix - 1), (short)(iy - 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[5] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[5] = pCell->GetLand();
            pL8[5]->LoadVertices(false, true);
            apLoaded[5] = true;
        } else {
            pL8[5] = 0;
        }
    }
    {
        TESDataHandler *pDH = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix), (short)(iy - 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[6] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[6] = pCell->GetLand();
            pL8[6]->LoadVertices(false, true);
            apLoaded[6] = true;
        } else {
            pL8[6] = 0;
        }
    }
    {
        TESDataHandler *pDH = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix + 1), (short)(iy - 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[7] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[7] = pCell->GetLand();
            pL8[7]->LoadVertices(false, true);
            apLoaded[7] = true;
        } else {
            pL8[7] = 0;
        }
    }
}
}   // namespace ns_TESObjectLAND_FillLands8

// @f4 0x14039d6c0  shared/tesforms/world/TESLand.cpp:3454
namespace ns_TESObjectLAND_AssignTexture {
// Reads the record into the local buffer.  src: reasoned name
extern "C" bool TESObjectLAND_GetCoordData(void* aSelf, void* aOut, void* a2, int aSize);

// The object being updated.  src: reasoned name
struct TESObjectLAND
{
    char pad000[0x28];
    unsigned int m_uFlags28;  // 0x28
    void AssignTexture(void* aCoord);
};

// The record buffer.  src: reasoned name
struct Record
{
    char m_auData[0x50];
};

// Reads the record and marks the object as updated.
// src: reasoned name
void TESObjectLAND::AssignTexture(void* aCoord)
{
    Record coordData;
    if (TESObjectLAND_GetCoordData(this, &coordData, aCoord, 8))
        m_uFlags28 |= 4;
}
}   // namespace ns_TESObjectLAND_AssignTexture

// @f4 0x14039d760  shared/tesforms/world/TESLand.cpp:3511
namespace ns_TESObjectLAND_GetMainTexture_NiPoint3 {
extern "C" bool TESObjectLAND_GetCoordData(void* self, void* out, void* arg, int count);
#ifdef __clang__
extern "C" void* TESObjectLAND_GetMainTexture_uchar(void* self, unsigned char b, unsigned short w);
#else
extern "C" int TESObjectLAND_GetMainTexture_uchar(void* self, unsigned char b, unsigned short w);
#endif

struct Local {
    void* a; void* b; void* c;
    char d;
    int e; int f; int g; int h; int i; int j; int k; int l;
    unsigned short n;
    long long tail1; long long tail2;
};

struct TESObjectLAND { void* unused; };

#ifdef __clang__
void* TESObjectLAND_GetMainTexture_NiPoint3(TESObjectLAND* self, void* arg)
    __asm__("?TESObjectLAND_GetMainTexture_NiPoint3@ns_TESObjectLAND_GetMainTexture_NiPoint3@@YAHPEAUTESObjectLAND@1@PEAX@Z");
void* TESObjectLAND_GetMainTexture_NiPoint3(TESObjectLAND* self, void* aCoord)
#else
int TESObjectLAND_GetMainTexture_NiPoint3(TESObjectLAND* self, void* aCoord)
#endif
{
    Local cdata;
    if (TESObjectLAND_GetCoordData(self, &cdata, aCoord, 6))
        return TESObjectLAND_GetMainTexture_uchar(self, (unsigned char)cdata.d, (unsigned short)cdata.n);
    return 0;
}
}   // namespace ns_TESObjectLAND_GetMainTexture_NiPoint3

// @f4 0x14039d7b0  shared/tesforms/world/TESLand.cpp:3525
namespace ns_TESObjectLAND_GetMainTexture_uchar {
// Per-slot data: weights for 4 groups x 289 entries x 12 choices, then the chosen objects.
struct LoadedLandData
{
    char pad0[0x1230];
    uint8_t weights[4][0x121][12];   // 0x1230
    char pad4860[0x63c0 - 0x4860];
    void* fallback[4];               // 0x63c0
    void* choices[4][12];            // 0x63e0
};

class TESObjectLAND
{
public:
    float Weight(uint8_t group, uint16_t entry, uint16_t choice) const
    {
        float weight = 0.0f;
        if (choice < 12 && data)
            weight = data->weights[group][entry][choice] * (1.0f / 255.0f);
        return weight;
    }

    void* Choice(uint8_t group, uint16_t choice) const
    {
        void* result = 0;
        if (choice < 12 && data)
            result = data->choices[group][choice];
        return result;
    }

    void* Fallback(uint8_t group) const
    {
        void* result = 0;
        if (data)
            result = data->fallback[group];
        return result;
    }

    void* TESObjectLAND_GetMainTexture_uchar(uint8_t group, uint16_t entry);

    char pad0[0x40];
    LoadedLandData* data;   // 0x40
};

// Picks the heaviest of the 12 choices for an entry; when it does not outweigh the rest, the group's fallback.
void* TESObjectLAND::TESObjectLAND_GetMainTexture_uchar(uint8_t acBlock, uint16_t asVertIndex)
{
    void* result = 0;
    if (acBlock < 4 && asVertIndex < 0x121)
    {
        float best = -FLT_MAX;
        uint16_t bestChoice = 0;
        float total = 0.0f;
        for (uint16_t i = 0; i < 12; ++i)
        {
            float weight = Weight(acBlock, asVertIndex, i);
            if (weight > best)
            {
                best = weight;
                bestChoice = i;
            }
            total += weight;
        }
        if (best > 1.0f - total)
            result = Choice(acBlock, bestChoice);
        else
            result = Fallback(acBlock);
    }
    return result;
}
}   // namespace ns_TESObjectLAND_GetMainTexture_uchar

// @f4 0x14039d910  shared/tesforms/world/TESLand.cpp:3594
uint32_t TESObjectLAND_GetTextureIndex(int64_t self,uint8_t acBlock,int64_t apTexture)

{

  uint32_t index;

  int64_t *destination2;

  if (((apTexture != 0) && (acBlock < 4)) && (*(int64_t *)&((fields::TESObjectLAND *)self)->pLoadedData != 0)) {

    index = 0;

    destination2 = (int64_t *)(*(int64_t *)&((fields::TESObjectLAND *)self)->pLoadedData + 0x63e0 + (uint64_t)acBlock * 0x60);

    do {

      if (*destination2 == apTexture) {

        return index;

      }

      index = index + 1;

      destination2 = destination2 + 1;

    } while (index < 0xc);

  }

  return 0xffffffff;

}

// @f4 0x14039d960  shared/tesforms/world/TESLand.cpp:3618
namespace ns_TESObjectLAND_GetFirstFreeIndex {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void BSScrapArrayAllocator_Deallocate();

    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSScrapArray of pointers.
struct Unknown_Array {
    Unknown_Array()
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    void Clear()
    {
        if (allocator.data) {
            allocator.BSScrapArrayAllocator_Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void** Data() const { return static_cast<void**>(allocator.data); }

    uint32_t Add(void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (Data() + index) void*(value);
        return index;
    }

    void Push(void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (Data() + index) void*(value);
        }
    }

    uint32_t GetItemIndex(void* value) const
    {
        uint32_t result = 0xffffffff;
        for (uint32_t i = 0; i < base.size && result == 0xffffffff; ++i) {
            if (Data()[i] == value) {
                result = i;
            }
        }
        return result;
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// An entry whose identity is the pointer at +0x20.
class BGSTextureSet;

extern TESLandTexture* pDefText;

struct Unknown_Block100 {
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
};

struct Unknown_Block1000 {
    Unknown_Block100 unk000;
    Unknown_Block100 unk100;
    Unknown_Block100 unk200;
    Unknown_Block100 unk300;
    Unknown_Block100 unk400;
    Unknown_Block100 unk500;
    Unknown_Block100 unk600;
    Unknown_Block100 unk700;
    Unknown_Block100 unk800;
    Unknown_Block100 unk900;
    Unknown_Block100 unka00;
    Unknown_Block100 unkb00;
    Unknown_Block100 unkc00;
    Unknown_Block100 unkd00;
    Unknown_Block100 unke00;
    Unknown_Block100 unkf00;
};

// The object holding four main entries and four rows of twelve entries.
struct LoadedLandData {
    Unknown_Block1000 unk00000;
    Unknown_Block1000 unk01000;
    Unknown_Block1000 unk02000;
    Unknown_Block1000 unk03000;
    Unknown_Block1000 unk04000;
    Unknown_Block1000 unk05000;
    Unknown_Block100 unk06000;
    Unknown_Block100 unk06100;
    Unknown_Block100 unk06200;
    uint64_t unk06300;
    uint64_t unk06308;
    uint64_t unk06310;
    uint64_t unk06318;
    uint64_t unk06320;
    uint64_t unk06328;
    uint64_t unk06330;
    uint64_t unk06338;
    uint64_t unk06340;
    uint64_t unk06348;
    uint64_t unk06350;
    uint64_t unk06358;
    uint64_t unk06360;
    uint64_t unk06368;
    uint64_t unk06370;
    uint64_t unk06378;
    uint64_t unk06380;
    uint64_t unk06388;
    uint64_t unk06390;
    uint64_t unk06398;
    uint64_t unk063a0;
    uint64_t unk063a8;
    uint64_t unk063b0;
    uint64_t unk063b8;
    TESLandTexture* unk063c0[4];
    TESLandTexture* unk063e0[4][12];
};

class TESObjectLAND {
public:
    int32_t TESObjectLAND_GetFirstFreeIndex(uint8_t row, const TESLandTexture& entry);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    LoadedLandData* unk40;
};

// Collects the distinct entries of a row (its main entry first) and returns the first empty column of the row; -1
// when the row is full, out of range, or when more than three distinct entries are found and entry is not among them.
int32_t TESObjectLAND::TESObjectLAND_GetFirstFreeIndex(uint8_t acBlock, const TESLandTexture& arTexture)
{
    int32_t result = -1;
    if (acBlock < 4 && unk40) {
        Unknown_Array uniquetextures;
        TESLandTexture* main = unk40->unk063c0[acBlock];
        if (!main) {
            main = pDefText;
        }
        uniquetextures.Add(main->pTextureSet);
        for (uint32_t i = 0; i < 12; ++i) {
            TESLandTexture* column = unk40->unk063e0[acBlock][i];
            if (!column) {
                if (result == -1) {
                    result = i;
                }
            } else {
                void* value = column->pTextureSet;
                if (uniquetextures.GetItemIndex(value) == 0xffffffff) {
                    uniquetextures.Push(value);
                }
            }
        }
        if (result != -1 && uniquetextures.base.size > 3) {
            void* value = arTexture.pTextureSet;
            if (uniquetextures.GetItemIndex(value) == 0xffffffff) {
                result = -1;
            }
        }
        uniquetextures.Clear();
    }
    return result;
}
}   // namespace ns_TESObjectLAND_GetFirstFreeIndex

// @f4 0x14039dbd0  shared/tesforms/world/TESLand.cpp:3681
struct TerrainWeights
{
    char terrainData[0x1230];
    uint8_t weights[4 * 289 * 12];
};

struct Terrain
{
    char terrainState[0x40];
    TerrainWeights* layerWeights;

    float TESObjectLAND_GetDefaultTexturePercent(int32_t quadrant, int32_t vertex) const;
};

float Terrain::TESObjectLAND_GetDefaultTexturePercent(int32_t quadrant, int32_t vertex) const
{
    float total = 0.0f;
    if (quadrant < 4 && vertex < 289 && layerWeights)
    {
        const uint8_t* rows = layerWeights->weights + 2;
        const ptrdiff_t index = static_cast<ptrdiff_t>(quadrant) * 289 + vertex;
        // Each vertex stores twelve layer weights in two groups of six.
        const uint8_t* group = rows + index * 12;
        for (size_t remaining = 2; remaining; --remaining, group += 6)
        {
            total += group[-2] * (1.0f / 255.0f);
            total += group[-1] * (1.0f / 255.0f);
            total += group[0] * (1.0f / 255.0f);
            total += group[1] * (1.0f / 255.0f);
            total += group[2] * (1.0f / 255.0f);
            total += group[3] * (1.0f / 255.0f);
        }
        return 1.0f - total;
    }
    return total;
}

// @f4 0x14039dcd0  shared/tesforms/world/TESLand.cpp:3703
namespace ns_TESObjectLAND_GetTexturePercent {
// addr: 0x14039dcd0
// src: reasoned

struct LoadedLandData {
    uint8_t unk00[0x1230];
    uint8_t alpha[4][0x121][12];
};

struct TESObjectLAND {
    float TESObjectLAND_GetTexturePercent(uint8_t quadrant, uint16_t vertex, uint16_t layer);

    uint8_t unk00[0x40];
    LoadedLandData* data;
};

float TESObjectLAND::TESObjectLAND_GetTexturePercent(uint8_t acBlock, uint16_t asVertIndex, uint16_t asTexIndex) {
    float result = 0.0f;
    if (acBlock < 4 && asVertIndex < 0x121 && asTexIndex < 12 && data) {
        result = static_cast<float>(data->alpha[acBlock][asVertIndex][asTexIndex]) * (1.0f / 255.0f);
    }
    return result;
}
}   // namespace ns_TESObjectLAND_GetTexturePercent

// @f4 0x14039dd40  shared/tesforms/world/TESLand.cpp:3720
namespace ns_TESObjectLAND_SetTexturePercent {
// addr: 0x14039dd40
// src: reasoned

struct LoadedLandData {
    uint8_t unk0000[0x1230];
    uint8_t weights[4][0x121][12];
};

struct TESObjectLAND {
    void TESObjectLAND_SetTexturePercent(uint8_t group, uint16_t index, uint16_t slot, float weight);

    uint8_t unk00[0x40];
    LoadedLandData* table;
};

// Stores a scaled weight byte into the weight table when indices and pointer are valid.
void TESObjectLAND::TESObjectLAND_SetTexturePercent(uint8_t acBlock, uint16_t asVertIndex, uint16_t asTexIndex, float afPercent) {
    if (acBlock < 4 && asVertIndex < 0x121 && asTexIndex < 0xc && table) {
        if (afPercent > 0.0f) {
            table->weights[acBlock][asVertIndex][asTexIndex] = static_cast<uint8_t>(afPercent * 255.0f);
        } else {
            table->weights[acBlock][asVertIndex][asTexIndex] = 0;
        }
    }
}
}   // namespace ns_TESObjectLAND_SetTexturePercent

// @f4 0x14039e3c0  shared/tesforms/world/TESLand.cpp:3898
namespace ns_TESObjectLAND_AddTexturePercent {

class TESObjectLAND
{
public:
    struct LoadedLandData {
        uint8_t pad0[0x63c0];
        TESLandTexture *defQuadTextures[4];
        TESLandTexture *quadTextures[4][12];
    };

    int GetTextureIndex(uint8_t quad, TESLandTexture *texture);
    int GetFirstFreeIndex(uint8_t quad, const TESLandTexture &texture);
    float GetDefaultTexturePercent(int quad, int pos) const;
    float GetTexturePercent(uint8_t quad, uint16_t pos, uint16_t layer);
    void SetTexturePercent(uint8_t quad, uint16_t pos, uint16_t layer, float percent);
    bool FreeLowUseTextures(uint8_t quad, float threshold);
    bool LoadVertices(bool a, bool b);
    void AddTexturePercent(uint8_t quad, uint16_t pos, TESLandTexture *texture, float percent);

    uint8_t pad0[0x28];
    uint8_t formFlags;
    uint8_t pad29[0x40 - 0x29];
    LoadedLandData *loadedData;
};

inline float ClampPercent(float value)
{
    if (value > 1.0f) {
        return 1.0f;
    }
    if (!(0.001f <= value)) {
        return 0.0f;
    }
    return value;
}

void TESObjectLAND::AddTexturePercent(uint8_t acBlock, uint16_t asVertIndex, TESLandTexture *apTexture, float afPercent)
{
    if ((formFlags & 8) == 0) {
        LoadVertices(false, true);
    }
    if (0.0f < afPercent && acBlock < 4 && asVertIndex < 0x121 && apTexture != 0 && loadedData != 0) {
        if (1.0f < afPercent) {
            afPercent = 1.0f;
        }
        int layer = -1;
        float current;
        if (apTexture != loadedData->defQuadTextures[acBlock]) {
            layer = GetTextureIndex(acBlock, apTexture);
            if (layer == -1) {
                layer = GetFirstFreeIndex(acBlock, *apTexture);
                if (layer == -1) {
                    if (!FreeLowUseTextures(acBlock, 1.0f)) {
                        return;
                    }
                    layer = GetFirstFreeIndex(acBlock, *apTexture);
                    if (layer == -1) {
                        return;
                    }
                }
                loadedData->quadTextures[acBlock][layer] = apTexture;
            }
            current = GetTexturePercent(acBlock, asVertIndex, (uint16_t)layer);
        }
        else {
            current = GetDefaultTexturePercent(acBlock, asVertIndex);
        }
        float scale = ((1.0f - current) - afPercent) / (1.0f - current);
        if (!(0.0f <= scale)) {
            scale = 0.0f;
        }
        uint16_t i = 0;
        do {
            float value = GetTexturePercent(acBlock, asVertIndex, i);
            if (i == layer) {
                value = value + afPercent;
            }
            else {
                value = value * scale;
            }
            SetTexturePercent(acBlock, asVertIndex, i, ClampPercent(value));
            i = i + 1;
        } while (i < 0xc);
    }
}
}   // namespace ns_TESObjectLAND_AddTexturePercent

// @f4 0x14039e600  shared/tesforms/world/TESLand.cpp:3982
namespace ns_TESObjectLAND_AddTexturePercentAll {
class TESLandTexture;
class TESObjectLAND;
class TESWorldSpace;

struct LoadedLandData {
    unsigned char pad[0x6560];
    int cellX;
    int cellY;
};

class TESObjectCELL {
public:
    unsigned char pad0[0x40];
    unsigned char cellFlags;
    unsigned char pad1[0x87];
    TESWorldSpace *pWorld;
    int GetDataX() const;
    int GetDataY() const;
    TESObjectLAND *GetLand();
};

class TESWorldSpace {
public:
    TESObjectCELL *GetCellFromKey(unsigned int auiKey) const;
};

class TESObjectLAND {
public:
    unsigned char pad0[0x30];
    TESObjectCELL *pParentCell;
    unsigned char pad1[0x8];
    LoadedLandData *pLoadedData;

    void AddTexturePercent(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture *apTexture, float afPercent);
    void AddTexturePercentAll(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture *apTexture, float afPercent);
};

// src: PC_PDB_2019 0x14039e600
void TESObjectLAND::AddTexturePercentAll(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture *apTexture, float afPercent)
{
    AddTexturePercent(acBlock, asVertIndex, apTexture, afPercent);
    unsigned short vi = asVertIndex;

    bool bLeft = false;
    bool bRight = false, bTop = false, bBottom = false;
    bool bWest = false, bEast = false, bNorthBlock = false, bSouthBlock = false;
    TESObjectCELL *pN = 0, *pS = 0;
    TESObjectCELL *pW = 0, *pE = 0, *pNW = 0, *pNE = 0, *pSW = 0, *pSE = 0;

    int cellX, cellY;
    if (pLoadedData) {
        cellX = pLoadedData->cellX;
    } else if (pParentCell) {
        cellX = pParentCell->GetDataX();
    } else {
        cellX = 0;
    }
    if (pLoadedData) {
        cellY = pLoadedData->cellY;
    } else if (pParentCell) {
        cellY = pParentCell->GetDataY();
    } else {
        cellY = 0;
    }

    TESWorldSpace *pWorld = (pParentCell->cellFlags & 1) ? 0 : pParentCell->pWorld;

    int y = vi / 17;
    int x = vi % 17;

    if (x == 0) {
        bLeft = true;
        if (acBlock % 2 == 0) {
            bWest = true;
            pW = pWorld->GetCellFromKey(((short)(cellX - 1) << 16) | (unsigned short)cellY);
        }
    } else if ((vi + 1) % 17 == 0) {
        bRight = true;
        if ((acBlock + 1) % 2 == 0) {
            bEast = true;
            pE = pWorld->GetCellFromKey(((short)(cellX + 1) << 16) | (unsigned short)cellY);
        }
    }

    if (y == 0) {
        bBottom = true;
        if ((acBlock & 0xfe) == 0) {
            bSouthBlock = true;
            unsigned short sy = cellY - 1;
            pS = pWorld->GetCellFromKey(((short)cellX << 16) | sy);
            if (bWest) {
                pSW = pWorld->GetCellFromKey(((short)(cellX - 1) << 16) | sy);
            } else if (bEast) {
                pSE = pWorld->GetCellFromKey(((short)(cellX + 1) << 16) | sy);
            }
        }
    } else if (y == 16) {
        bTop = true;
        if ((acBlock & 0xfe) == 2) {
            bNorthBlock = true;
            unsigned short ny = cellY + 1;
            pN = pWorld->GetCellFromKey(((short)cellX << 16) | ny);
            if (bWest) {
                pNW = pWorld->GetCellFromKey(((short)(cellX - 1) << 16) | ny);
            } else if (bEast) {
                pNE = pWorld->GetCellFromKey(((short)(cellX + 1) << 16) | ny);
            }
        }
    }

    if (bLeft) {
        unsigned short i = vi + 16;
        if (bWest) {
            if (pW)
                pW->GetLand()->AddTexturePercent(acBlock + 1, i, apTexture, afPercent);
        } else {
            AddTexturePercent(acBlock - 1, i, apTexture, afPercent);
        }
    } else if (bRight) {
        unsigned short i = vi - 16;
        if (bEast) {
            if (pE)
                pE->GetLand()->AddTexturePercent(acBlock - 1, i, apTexture, afPercent);
        } else {
            AddTexturePercent(acBlock + 1, i, apTexture, afPercent);
        }
    }

    if (bTop) {
        if (bNorthBlock) {
            if (pN)
                pN->GetLand()->AddTexturePercent(acBlock % 2, x, apTexture, afPercent);
            if (bLeft) {
                if (bWest) {
                    if (pNW) pNW->GetLand()->AddTexturePercent(1, 16, apTexture, afPercent);
                } else {
                    if (pN) pN->GetLand()->AddTexturePercent(acBlock % 2 - 1, 16, apTexture, afPercent);
                }
            } else if (bRight) {
                if (bEast) {
                    if (pNE) pNE->GetLand()->AddTexturePercent(0, 0, apTexture, afPercent);
                } else {
                    if (pN) pN->GetLand()->AddTexturePercent(acBlock % 2 + 1, 0, apTexture, afPercent);
                }
            }
        } else {
            AddTexturePercent(acBlock + 2, x, apTexture, afPercent);
            if (bLeft) {
                if (bWest) {
                    if (pW) pW->GetLand()->AddTexturePercent(acBlock + 3, 16, apTexture, afPercent);
                } else {
                    AddTexturePercent(acBlock + 1, 16, apTexture, afPercent);
                }
            } else if (bRight) {
                if (bEast) {
                    if (pE) pE->GetLand()->AddTexturePercent(acBlock + 1, 0, apTexture, afPercent);
                } else {
                    AddTexturePercent(acBlock + 3, 0, apTexture, afPercent);
                }
            }
        }
    } else if (bBottom) {
        vi += 272;
        if (bSouthBlock) {
            if (pS)
                pS->GetLand()->AddTexturePercent(acBlock + 2, vi, apTexture, afPercent);
            if (bLeft) {
                if (bWest) {
                    if (pSW) pSW->GetLand()->AddTexturePercent(3, 288, apTexture, afPercent);
                } else {
                    if (pS) pS->GetLand()->AddTexturePercent(acBlock + 1, 288, apTexture, afPercent);
                }
            } else if (bRight) {
                if (bEast) {
                    if (pSE) pSE->GetLand()->AddTexturePercent(2, 272, apTexture, afPercent);
                } else {
                    if (pS) pS->GetLand()->AddTexturePercent(acBlock + 3, 272, apTexture, afPercent);
                }
            }
        } else {
            AddTexturePercent(acBlock - 2, vi, apTexture, afPercent);
            if (bLeft) {
                if (bWest) {
                    if (pW) pW->GetLand()->AddTexturePercent(acBlock - 1, 288, apTexture, afPercent);
                } else {
                    AddTexturePercent(acBlock - 3, 288, apTexture, afPercent);
                }
            } else if (bRight) {
                if (bEast) {
                    if (pE) pE->GetLand()->AddTexturePercent(acBlock - 3, 272, apTexture, afPercent);
                } else {
                    AddTexturePercent(acBlock - 1, 272, apTexture, afPercent);
                }
            }
        }
    }
}
}   // namespace ns_TESObjectLAND_AddTexturePercentAll

// @f4 0x14039ed80  shared/tesforms/world/TESLand.cpp:4261
namespace ns_TESObjectLAND_FreeLowUseTextures {
// src: PC_PDB_2019 0x14039ed80
// Reciprocal of 255, used to normalise an 8-bit usage sample.
extern float real_3b808081;

class TESObjectLAND {
public:
    struct LoadedLandData {
        uint8_t usage[0x63e0];
        void* textures[48];
    };

    static void RemoveTextureFromArrays(unsigned char, uint16_t, LoadedLandData*, bool);

    bool FreeLowUseTextures(unsigned char acBlock, float afMinUsage);

private:
    char reserved[64];
    LoadedLandData* pLoadedData;
};

bool TESObjectLAND::FreeLowUseTextures(unsigned char acBlock, float afMinUsage)
{
    bool removed = false;
    if (acBlock < 4) {
        const float inv255 = real_3b808081;
        uint16_t sampleCount = 289;
        for (uint16_t texture = 0; texture < 12; ++texture) {
            float totalUsage = 0.0f;
            if (texture < 12 && pLoadedData && pLoadedData->textures[acBlock * 12 + texture]) {
                for (uint16_t sample = 0; sample < sampleCount; ++sample) {
                    float sampleUsage = 0.0f;
                    if (sample < sampleCount)
                        sampleUsage = float(pLoadedData->usage[(acBlock * 289 + 388 + sample) * 12 + texture]) * inv255;
                    totalUsage += sampleUsage;
                }
            }
            if (!(totalUsage >= afMinUsage)) {
                RemoveTextureFromArrays(acBlock, texture, pLoadedData, true);
                removed = true;
            }
        }
    }
    return removed;
}
}   // namespace ns_TESObjectLAND_FreeLowUseTextures

// @f4 0x1403a06b0  shared/tesforms/world/TESLand.cpp:694
namespace ns_TESObjectLAND_GetWorldCellXY {
extern "C" void TESObjectCELL_GetDataXandY(void* a, void* b, void* c);

struct TESObjectLAND {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[8];
    void* unk40;
};

extern "C" void TESObjectLAND_GetWorldCellXY(const TESObjectLAND* self, float* outX, float* arY)
{
    void* r9 = self->unk40;
    int eax;
    int ecx;
    int local30;
    int local38;
    if (r9 != nullptr) {
        eax = *reinterpret_cast<int*>(static_cast<uint8_t*>(r9) + 0x6560);
        local30 = eax;
        ecx = *reinterpret_cast<int*>(static_cast<uint8_t*>(r9) + 0x6564);
    } else {
        void* rcx = self->unk30;
        if (rcx != nullptr) {
            TESObjectCELL_GetDataXandY(rcx, &local30, &local38);
            ecx = local38;
            eax = local30;
        } else {
            eax = 0;
            ecx = eax;
        }
    }
    *outX = static_cast<float>(eax << 12);
    *arY = static_cast<float>(ecx << 12);
}
}   // namespace ns_TESObjectLAND_GetWorldCellXY

// @f4 0x1403a0730  shared/tesforms/world/TESLand.cpp:703
namespace ns_TESObjectLAND_GetWorldCellX {
extern "C" uint32_t TESObjectCELL_GetDataX(void* self);

struct TESObjectLAND {
    uint8_t unk00[0x30];
    void* ptr30;
    uint8_t unk38[0x8];
    void* ptr40;
};

extern "C" float TESObjectLAND_GetWorldCellX(const TESObjectLAND* self)
{
    uint32_t value;
    if (self->ptr40 != nullptr) {
        value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self->ptr40) + 0x6560);
    } else if (self->ptr30 != nullptr) {
        value = TESObjectCELL_GetDataX(self->ptr30);
    } else {
        value = 0;
    }
    value <<= 12;
    __m128i iv = _mm_cvtsi32_si128(static_cast<int>(value));
    __m128 fv = _mm_cvtepi32_ps(iv);
    return _mm_cvtss_f32(fv);
}
}   // namespace ns_TESObjectLAND_GetWorldCellX

// @f4 0x1403a0790  shared/tesforms/world/TESLand.cpp:712
namespace ns_TESObjectLAND_GetWorldCellY {
extern "C" int TESObjectCELL_GetDataY(void* self);

struct TESObjectLAND {
    uint8_t unk00[0x30];
    void* field30;
    uint8_t unk38[8];
    void* field40;
};

extern "C" float TESObjectLAND_GetWorldCellY(const TESObjectLAND* self)
{
    void* p = self->field40;
    if (p != nullptr) {
        int v = *reinterpret_cast<int*>(static_cast<uint8_t*>(p) + 0x6564);
        v <<= 12;
        __m128i iv = _mm_cvtsi32_si128(v);
        return _mm_cvtepi32_ps(iv).m128_f32[0];
    }
    void* q = self->field30;
    int v;
    if (q != nullptr) {
        v = TESObjectCELL_GetDataY(q);
    } else {
        v = 0;
    }
    v <<= 12;
    __m128i iv = _mm_cvtsi32_si128(v);
    return _mm_cvtepi32_ps(iv).m128_f32[0];
}
}   // namespace ns_TESObjectLAND_GetWorldCellY

// @f4 0x1403a0810  shared/tesforms/world/TESLand.cpp:728
namespace ns_TESObjectLAND_SetCell {
extern void TESObjectCELL_GetDataXandY(uint64_t, uint64_t, uint64_t);
extern uint64_t TESWorldSpace_GetParentWorld(uint64_t, uint64_t);

void TESObjectLAND_SetCell(int64_t self,int64_t apCell)
{
  int64_t value1;

  *(int64_t *)&((fields::TESObjectLAND *)self)->pParentCell = apCell;
  if (apCell == 0) {
    return;
  }
  if ((((*(uint8_t *)(apCell + 0x40) & 1) == 0) && (*(int64_t *)(apCell + 200) != 0)) &&
     (value1 = TESWorldSpace_GetParentWorld((uint64_t)(*(int64_t *)(apCell + 200)), (uint64_t)(0)), value1 != 0)) {
    ((fields::TESObjectLAND *)self)->Data_iFlags = ((fields::TESObjectLAND *)self)->Data_iFlags | 0x400;
  }
  else {
    ((fields::TESObjectLAND *)self)->Data_iFlags = ((fields::TESObjectLAND *)self)->Data_iFlags & 0xfffffbff;
  }
  value1 = *(int64_t *)&((fields::TESObjectLAND *)self)->pLoadedData;
  if (value1 == 0) {
    return;
  }
  TESObjectCELL_GetDataXandY((uint64_t)(*(uint64_t *)&((fields::TESObjectLAND *)self)->pParentCell), (uint64_t)(value1 + 0x6560), (uint64_t)(value1 + 0x6564));
  return;
}
}   // namespace ns_TESObjectLAND_SetCell

// @f4 0x1403a1880  shared/tesforms/world/TESLand.cpp:1790
namespace ns_TESObjectLAND_UnLoadVertices {
struct TESObjectLAND;

struct TESObjectLAND
{
	char pad00[0x28];
	unsigned int u28;
	char pad2c[0x14];
	unsigned __int64 u40;
    unsigned char UnLoadVertices();
};

extern __declspec(thread) unsigned int etMemContextS;
void TESObjectLAND_Detach3D(TESObjectLAND*);
void TESObjectLAND_LoadedLandData_Release(unsigned __int64);

unsigned char TESObjectLAND::UnLoadVertices()
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x69;
	u28 = u28 & 0xfffffff7;
	TESObjectLAND_Detach3D(this);
	TESObjectLAND_LoadedLandData_Release(u40);
	u40 = 0;
	etMemContextS = v0;
	return 1;
}
}   // namespace ns_TESObjectLAND_UnLoadVertices

// @f4 0x1403a2230  shared/tesforms/world/TESLand.cpp:3108
namespace ns_TESObjectLAND_ShouldQuadBeCulled {
// Bit 2 of this global setting asks for land quads to be culled.
extern const uint32_t TESObjectCELL_iNodeCullFlags;

class TESObjectCELL
{
public:
    enum QUAD_HIDE_STATE
    {
        QUAD_HIDE_NONE = 0,
        QUAD_HIDE_HIDDEN = 1,
        QUAD_HIDE_ALL_POSITIONS = 2
    };

    QUAD_HIDE_STATE GetHideLand(uint32_t auiQuad) const;

    char Reserved00[0x44];
    uint8_t ucCellState;     // 0x44
    char Reserved45[0x3b];
    uint32_t uiCellFlags;    // 0x80
};

// The land object's own data, OBJ_LAND.
struct OBJ_LAND
{
    uint32_t uiLowFlags : 10;   // bits 0 to 9
    uint32_t bBlocked : 1;      // bit 10
    uint32_t uiRest : 21;
    uint32_t uiFormType;        // 0x04
};

class TESObjectLAND
{
public:
    char Reserved00[0x28];        // TESForm and TESChildCell
    OBJ_LAND Data;                // 0x28
    TESObjectCELL* pParentCell;   // 0x30

    bool ShouldQuadBeCulled(uint32_t auiQuad, bool abAllowAttaching) const;
};

bool TESObjectLAND::ShouldQuadBeCulled(uint32_t auiQuad, bool abAllowAttaching) const   // src: PC_PDB_2019 0x1403a2230
{
    bool bCulled = (TESObjectCELL_iNodeCullFlags >> 2) & 1;

    if (pParentCell)
    {
        uint8_t ucState = pParentCell->ucCellState;

        bCulled |= !(ucState == 8 || (abAllowAttaching && ucState == 7)) ||
                   pParentCell->GetHideLand(auiQuad) >= TESObjectCELL::QUAD_HIDE_HIDDEN;

        bool bBlocked = Data.bBlocked;
        bCulled |= bBlocked && pParentCell->uiCellFlags == 0;
    }

    return bCulled;
}
}   // namespace ns_TESObjectLAND_ShouldQuadBeCulled

// @f4 0x1403a22c0  shared/tesforms/world/TESLand.cpp:3126
namespace ns_TESObjectLAND_UpdateCullState {
extern uint32_t TESObjectCELL_iNodeCullFlags;      // land/terrain settings flags

class TESObjectCELL {
public:
    enum QUAD_HIDE_STATE { kNone = 0 };
    QUAD_HIDE_STATE GetHideLand(unsigned int auiQuad) const;

    char pad00[0x44];
    unsigned char cCellState;           // 0x44
    char pad45[0x80 - 0x45];
    int iHideLandCount;                 // 0x80
};

class NiAVObject {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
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
    virtual void SetCulled(bool abCull);
};

class TESObjectLAND {
public:
    struct LoadedLandData {
        NiAVObject* pNodes[4];
    };

    void UpdateCullState();
    bool IsNoHide() const { return (Data >> 10) & 1; }

    char pad00[0x28];
    uint32_t Data;                      // 0x28
    char pad2c[0x30 - 0x2c];
    TESObjectCELL* pParentCell;         // 0x30
    char pad38[0x40 - 0x38];
    LoadedLandData* pLoadedData;        // 0x40
};

// src: PC_PDB_2019 0x1403a22c0
void TESObjectLAND::UpdateCullState()
{
    if (pLoadedData) {
        for (unsigned int i = 0; i < 4; ++i) {
            NiAVObject* node = pLoadedData->pNodes[i];
            if (node) {
                bool bCull = (TESObjectCELL_iNodeCullFlags >> 2) & 1;
                TESObjectCELL* cell = pParentCell;
                if (cell) {
                    bCull |= (cell->cCellState != 8 || cell->GetHideLand(i) >= 1);
                    bCull |= (IsNoHide() && pParentCell->iHideLandCount == 0);
                }
                node->SetCulled(bCull);
            }
        }
    }
}
}   // namespace ns_TESObjectLAND_UpdateCullState

// @f4 0x1403a28e0  shared/tesforms/world/TESLand.cpp:4480
namespace ns_TESObjectLAND_GetCoordData_int {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float x, y, z;
};

struct COORD_DATA {
    float cellX, cellY;
    float quadrantX, quadrantY;
    int quadrantColumn, quadrantRow;
    int quadrant;
    float squareX, squareY;
    int squareColumn, squareRow;
    int vertexQuadrant;
    NiPoint3 vertexLocation;
    int vertexIndex;
};


struct LAND_LOADED_DATA {
    char geometryData[0x6560];
    int cellX, cellY;
};

class TESObjectLAND {
    char formData[0x30];
    TESObjectCELL* parentCell;
    QueuedFile* landData;
    LAND_LOADED_DATA* loadedData;

    void GetCellCoordinates(int& x, int& y) const {
        if (loadedData) {
            x = loadedData->cellX;
            y = loadedData->cellY;
        } else if (parentCell) {
            parentCell->GetDataXandY(x, y);
        } else {
            y = 0;
            x = 0;
        }
    }

public:
    void GetVertexLocation(unsigned int quadrant, unsigned int vertex, int* cellX, int* cellY,
                           NiPoint3& location) const;
    bool GetCoordData(COORD_DATA* coords, int quadrant, int vertex, int* cellX, int* cellY) const;
};

// src: PC_PDB_2019 0x1403a28e0
bool TESObjectLAND::GetCoordData(COORD_DATA* cdata, int quadrant, int vertex, int* apCellX, int* apCellY) const {
    const float cellSize = 4096.0f;
    const int quadrantSize = 2048;

    NiPoint3 vertLocation;
    GetVertexLocation(quadrant, vertex, apCellX, apCellY, vertLocation);

    int x, y;
    GetCellCoordinates(x, y);

    const float originX = static_cast<float>(apCellX ? *apCellX : x) * cellSize;
    const float originY = static_cast<float>(apCellY ? *apCellY : y) * cellSize;

    cdata->quadrant = quadrant;
    cdata->vertexIndex = vertex;
    cdata->vertexQuadrant = quadrant;
    cdata->vertexLocation = vertLocation;

    const float landX = vertLocation.x - originX;
    const float landY = vertLocation.y - originY;
    cdata->cellX = landX;
    cdata->cellY = landY;

    cdata->quadrantColumn = static_cast<int>(landX / static_cast<float>(quadrantSize));
    const int localX = static_cast<int>(landX);
    if (localX % quadrantSize == 0 && localX != 0) {
        --cdata->quadrantColumn;
    }

    cdata->quadrantRow = static_cast<int>(landY / static_cast<float>(quadrantSize));
    const int localY = static_cast<int>(landY);
    if (localY % quadrantSize == 0 && localY != 0) {
        --cdata->quadrantRow;
    }

    const int row = cdata->quadrantRow;
    const int column = cdata->quadrantColumn;
    const float quadrantOriginX = static_cast<float>(column * quadrantSize) + originX;
    const float quadrantOriginY = static_cast<float>(row * quadrantSize) + originY;
    cdata->quadrant = column + 2 * row;
    cdata->quadrantX = vertLocation.x - quadrantOriginX;
    cdata->quadrantY = vertLocation.y - quadrantOriginY;
    return true;
}
}   // namespace ns_TESObjectLAND_GetCoordData_int

// @f4 0x1403a2ac0  shared/tesforms/world/TESLand.cpp:4304
namespace ns_TESObjectLAND_GetVertexLocation {
// src: PC_PDB_2019 0x1403a2ac0


struct LoadedLandData {
    uint64_t f00[0x6560 / 8];
    int iX; // +0x6560
    int iY; // +0x6564
};

class TESObjectLAND {
public:
    uint64_t f00[0x30 / 8];
    TESObjectCELL* pParentCell; // +0x30
    uint64_t spQueuedTextures_m_pObject;
    LoadedLandData* pLoadedData; // +0x40

    void GetVertexLocation(
        int iQuadrant,
        unsigned int uiVertex,
        const int* apiX,
        const int* apiY,
        NiPoint3* apOut) const;
};

// src: PC_PDB_2019 0x1403a2ac0
void TESObjectLAND::GetVertexLocation(
    int aiBlock,
    unsigned int aiVertIndex,
    const int* apCellX,
    const int* apCellY,
    NiPoint3* arReturn) const
{
    int iX = apCellX ? *apCellX : (pLoadedData ? pLoadedData->iX : (pParentCell ? pParentCell->GetDataX() : 0));
    arReturn->x = static_cast<float>(iX << 12);

    int iY = apCellY ? *apCellY : (pLoadedData ? pLoadedData->iY : (pParentCell ? pParentCell->GetDataY() : 0));

    arReturn->z = 0.0f;
    unsigned int uiRow = aiVertIndex / 17;
    unsigned int uiCol = aiVertIndex % 17;
    arReturn->x = static_cast<float>(uiCol << 7) +
        (static_cast<float>((aiBlock & 1) << 11) + arReturn->x);
    arReturn->y = static_cast<float>((aiBlock & 2) << 10) +
        static_cast<float>(iY << 12) +
        static_cast<float>(uiRow << 7);
}
}   // namespace ns_TESObjectLAND_GetVertexLocation

// @f4 0x1403a2f70  shared/tesforms/world/TESLand.cpp:4589
#pragma push_macro("FORM_SLOTS")
namespace ns_TESObjectLAND_GetGrassParameters {
extern SettingT<INISettingCollection> fTexturePctThreshold;
extern SettingT<INISettingCollection> iMaxGrassTypesPerTexture;
extern float TESGrass_fWaveOffsetRange_uValue_str;  // TESGrass::fWaveOffsetRange.uValue.f


class TESGrass {
public:
#define FORM_SLOTS(prefix) virtual void FormSlot##prefix##0(); virtual void FormSlot##prefix##1(); virtual void FormSlot##prefix##2(); virtual void FormSlot##prefix##3(); virtual void FormSlot##prefix##4(); virtual void FormSlot##prefix##5(); virtual void FormSlot##prefix##6(); virtual void FormSlot##prefix##7();
    FORM_SLOTS(0) FORM_SLOTS(1) FORM_SLOTS(2) FORM_SLOTS(3)
    FORM_SLOTS(4) FORM_SLOTS(5) FORM_SLOTS(6) FORM_SLOTS(7)
    FORM_SLOTS(8) FORM_SLOTS(9) FORM_SLOTS(A) FORM_SLOTS(B)
#undef FORM_SLOTS
    virtual void FormSlotC0();
    virtual void FormSlotC1();
    virtual void FormSlotC2();
    virtual void FormSlotC3();
    virtual void FormSlotC4();
    virtual void FormSlotC5();
    virtual void FormSlotC6();
    virtual unsigned char GetDensity() const;
    virtual void SetDensity(unsigned char);
    virtual void GrassSlot105();
    virtual void GrassSlot106();
    virtual void GrassSlot107();
    virtual void GrassSlot108();
    virtual void GrassSlot109();
    virtual void GrassSlot110();
    virtual void GrassSlot111();
    virtual void GrassSlot112();
    virtual void GrassSlot113();
    virtual void GrassSlot114();
    virtual float GetPositionRange() const;
    virtual void SetPositionRange(float);
    virtual float GetHeightRange() const;
    virtual void SetHeightRange(float);
    virtual float GetColorRange() const;
    virtual void SetColorRange(float);
    virtual float GetWavePeriod() const;
    virtual void SetWavePeriod(float);
    virtual bool UsesVertexLighting() const;
    virtual void SetVertexLighting(bool);
    virtual bool UsesUniformScaling() const;
    virtual void SetUniformScaling(bool);
    virtual bool FitsToSlope() const;

    unsigned char formState[0xc];
    unsigned int formID;
    unsigned char boundObjectState[0x50];
    TESModel model;
};

class TESGrassAreaParam {
public:
    const char* modelPath;
    unsigned int formID;
    float positionRange;
    float heightRange;
    float colorRange;
    float waveOffsetRange;
    float wavePeriod;
    bool vertexLighting;
    bool uniformScaling;
    bool fitToSlope;
    unsigned int reserved;
    float density[9];

    static float AverageDensity(const TESGrassAreaParam* parameters, unsigned int index)
    {
        float total = 0.0f;
        for (unsigned int sample = 0; sample < SampleCount; ++sample) {
            const float sampleDensity = parameters[index].density[sample];
            total = sample == 0 ? sampleDensity : total + sampleDensity;
        }
        return total * (1.0f / 9.0f);
    }

    void ClearDensity()
    {
        for (int sample = 0; sample < SampleCount; ++sample) {
            density[sample] = 0.0f;
        }
    }

    enum { SampleCount = 9 };
};
static_assert(sizeof(TESGrassAreaParam) == 0x50, "Grass parameter stride");

class TESLandTexture {
public:
    BSSimpleList<TESGrass*>* GetGrassList();
};

class TESObjectLAND {
public:
    int GetGrassParameters(int quadrant, int vertex, TESGrassAreaParam* parameters, unsigned int capacity) const;
    float GetDefaultTexturePercent(int quadrant, int vertex) const;

private:
    enum { VerticesPerSide = 17, VerticesPerQuadrant = 289, TextureLayerCount = 12 };
    struct LoadedLand {
        unsigned char vertexData[0x1230];
        unsigned char textureAlpha[4][VerticesPerQuadrant][TextureLayerCount];
        unsigned char geometryData[0x1b60];
        TESLandTexture* defaultTexture[4];
        TESLandTexture* textures[4][TextureLayerCount];
    };
    static_assert(offsetof(LoadedLand, defaultTexture) == 0x63c0, "Land texture offset");

    static unsigned char BlendAlpha(const LoadedLand* land, int64_t quadrant, int64_t vertex,
                                    unsigned int layer)
    {
        // One byte per layer, with one row for each vertex.
        static_assert(offsetof(LoadedLand, textureAlpha) % TextureLayerCount == 0,
                      "Land alpha rows start on a row boundary");
        const int64_t row = vertex + offsetof(LoadedLand, textureAlpha) / TextureLayerCount
            + quadrant * VerticesPerQuadrant;
        return (reinterpret_cast<const unsigned char*>(land) + row * TextureLayerCount)[layer];
    }

    unsigned char formState[0x40];
    LoadedLand* loadedLand;
};

// src: PC_PDB_2019 0x1403a2f70
int TESObjectLAND::GetGrassParameters(int aiBlock, int aiVertIndex, TESGrassAreaParam* apParam,
                                     unsigned int auiSize) const
{
    float threshold = fTexturePctThreshold.uValue.f;
    if (!(threshold >= 0.0f)) {
        threshold = 0.0f;
    } else if (threshold > 1.0f) {
        threshold = 0.9f;
    }
    const int maxGrassTypes = iMaxGrassTypesPerTexture.uValue.i;
    unsigned int count = 0;

    // A quadrant's base texture gets the coverage left over by the blend textures.
    if (loadedLand->defaultTexture[aiBlock]) {
        BSSimpleList<TESGrass*>* node = loadedLand->defaultTexture[aiBlock]->GetGrassList();
        int grassTypes = 0;
        for (; node; node = node->m_pkNext) {
            if (count >= auiSize || grassTypes > maxGrassTypes) {
                break;
            }
            TESGrass* grass = node->m_item;
            if (grass) {
                ++grassTypes;
                TESGrassAreaParam& area = apParam[count];
                memset(&area, 0, sizeof(area));
                area.modelPath = grass->model.GetModel();
                area.formID = grass->formID;
                area.waveOffsetRange = TESGrass_fWaveOffsetRange_uValue_str;
                area.wavePeriod = grass->GetWavePeriod();
                area.colorRange = grass->GetColorRange();
                area.positionRange = grass->GetPositionRange();
                area.heightRange = grass->GetHeightRange();
                area.vertexLighting = grass->UsesVertexLighting();
                area.fitToSlope = grass->FitsToSlope();
                area.uniformScaling = grass->UsesUniformScaling();
                const float density = grass->GetDensity() * 0.01f;
                area.density[0] = GetDefaultTexturePercent(aiBlock, aiVertIndex - VerticesPerSide - 1) > threshold ? density : 0.0f;
                area.density[1] = GetDefaultTexturePercent(aiBlock, aiVertIndex - VerticesPerSide) > threshold ? density : 0.0f;
                area.density[2] = GetDefaultTexturePercent(aiBlock, aiVertIndex - VerticesPerSide + 1) > threshold ? density : 0.0f;
                area.density[3] = GetDefaultTexturePercent(aiBlock, aiVertIndex - 1) > threshold ? density : 0.0f;
                area.density[4] = GetDefaultTexturePercent(aiBlock, aiVertIndex) > threshold ? density : 0.0f;
                area.density[5] = GetDefaultTexturePercent(aiBlock, aiVertIndex + 1) > threshold ? density : 0.0f;
                area.density[6] = GetDefaultTexturePercent(aiBlock, aiVertIndex + VerticesPerSide - 1) > threshold ? density : 0.0f;
                area.density[7] = GetDefaultTexturePercent(aiBlock, aiVertIndex + VerticesPerSide) > threshold ? density : 0.0f;
                area.density[8] = GetDefaultTexturePercent(aiBlock, aiVertIndex + VerticesPerSide + 1) > threshold ? density : 0.0f;
                if (!(TESGrassAreaParam::AverageDensity(apParam, count) >= threshold)) {
                    area.ClearDensity();
                }
                ++count;
            }
        }
    }

    // A blend texture must cover at least one vertex of the 3-by-3 neighborhood.
    ptrdiff_t textureSlot = 0;
    for (unsigned short layer = 0; layer < TextureLayerCount; ++layer, ++textureSlot) {
        const unsigned int layerIndex = layer;
        if (loadedLand->textures[aiBlock][textureSlot] &&
            (BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) - VerticesPerSide - 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) - VerticesPerSide, layerIndex) > 25 ||
             BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) - VerticesPerSide + 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) - 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, aiBlock, aiVertIndex, layerIndex) > 25 ||
             BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) + 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) + VerticesPerSide - 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) + VerticesPerSide, layerIndex) > 25 ||
             BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) + VerticesPerSide + 1, layerIndex) > 25)) {
            int grassTypes = 0;
            BSSimpleList<TESGrass*>* node = loadedLand->textures[aiBlock][textureSlot]->GetGrassList();
            for (; node; node = node->m_pkNext) {
                if (count >= auiSize || grassTypes > maxGrassTypes) {
                    break;
                }
                TESGrass* grass = node->m_item;
                if (grass) {
                    ++grassTypes;
                    TESGrassAreaParam& area = apParam[count];
                    memset(&area, 0, sizeof(area));
                    area.modelPath = grass->model.GetModel();
                    area.formID = grass->formID;
                    area.waveOffsetRange = TESGrass_fWaveOffsetRange_uValue_str;
                    area.wavePeriod = grass->GetWavePeriod();
                    area.colorRange = grass->GetColorRange();
                    area.positionRange = grass->GetPositionRange();
                    area.heightRange = grass->GetHeightRange();
                    area.vertexLighting = grass->UsesVertexLighting();
                    area.fitToSlope = grass->FitsToSlope();
                    area.uniformScaling = grass->UsesUniformScaling();
                    const float density = grass->GetDensity() * 0.01f;
                    const unsigned int alphaThreshold = static_cast<unsigned int>(threshold * 255.0f);
                    area.density[2] =
                        BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) - VerticesPerSide + 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[1] =
                        BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) - VerticesPerSide, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[0] =
                        BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) - VerticesPerSide - 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[5] =
                        BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) + 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[4] =
                        BlendAlpha(loadedLand, aiBlock, aiVertIndex, layerIndex) > alphaThreshold ? density : 0.0f;
                    area.density[3] =
                        BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) - 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[8] =
                        BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) + VerticesPerSide + 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[7] =
                        BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) + VerticesPerSide, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[6] =
                        BlendAlpha(loadedLand, aiBlock, static_cast<int64_t>(aiVertIndex) + VerticesPerSide - 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    if (!(TESGrassAreaParam::AverageDensity(apParam, count) >= threshold)) {
                        area.ClearDensity();
                    }
                    ++count;
                }
            }
        }
    }
    return count;
}
}   // namespace ns_TESObjectLAND_GetGrassParameters
#pragma pop_macro("FORM_SLOTS")

// @f4 0x1403a37e0  shared/tesforms/world/TESLand.cpp:5159
namespace ns_TESObjectLAND_GetLandHeight_COORD_DATA {

struct COORD_DATA
{
    float cellX, cellY;
    unsigned char cellCoordinates[0x8];
    int quadrantX, quadrantY, quadrant;
    float x, y;
    unsigned char gridCoordinates[0x1c];
    int corner, edgeStart, edgeEnd;
    bool oppositeDiagonal, secondTriangle;
};

class TESObjectLAND
{
public:
    bool GetLandHeight(const COORD_DATA& coords, float& height);

private:
    struct LoadedLandData
    {
        NiNode* blocks[4];
        float heights[4 * 17 * 17];
        unsigned char surfaceData[0x5330];
        int cellX, cellY;
        float baseHeight;
    };

    unsigned char formState[0x28];
    unsigned int flags;
    TESObjectCELL* pParentCell;
    QueuedFile* pQueuedTextures;
    LoadedLandData* pLoadedData;
};

extern "C" const float fTILESIZEREC;
extern "C" const float real_43000000;

// src: PC_PDB_2019 0x1403a37e0
bool TESObjectLAND::GetLandHeight(const COORD_DATA& cdata, float& height)
{
    const ptrdiff_t tile = static_cast<ptrdiff_t>(cdata.quadrant) * (17 * 17);
    const float base = pLoadedData->baseHeight;
    const float corner = base + pLoadedData->heights[tile + cdata.corner];
    const float edgeStart = base + pLoadedData->heights[tile + cdata.edgeStart];
    const float edgeEnd = base + pLoadedData->heights[tile + cdata.edgeEnd];

    if (!cdata.oppositeDiagonal) {
        const float adjacentSlope = (corner - edgeStart) * fTILESIZEREC;
        const float oppositeSlope = (edgeEnd - corner) * fTILESIZEREC;
        if (!cdata.secondTriangle)
            height = adjacentSlope * cdata.x + edgeStart + oppositeSlope * cdata.y;
        else
            height = adjacentSlope * cdata.y + edgeStart + oppositeSlope * cdata.x;
    } else if (cdata.secondTriangle) {
        const float x = real_43000000 - cdata.x;
        const float y = real_43000000 - cdata.y;
        const float xSlope = (corner - edgeEnd) * fTILESIZEREC;
        const float ySlope = (corner - edgeStart) * fTILESIZEREC;
        height = corner - (x * xSlope + y * ySlope);
    } else {
        const float xSlope = (edgeStart - corner) * fTILESIZEREC;
        const float ySlope = (edgeEnd - corner) * fTILESIZEREC;
        height = xSlope * cdata.x + corner + ySlope * cdata.y;
    }
    return true;
}
}   // namespace ns_TESObjectLAND_GetLandHeight_COORD_DATA

// @f4 0x1403a3930  shared/tesforms/world/TESLand.cpp:5142
namespace ns_TESObjectLAND_GetLandHeight_NiPoint3 {
extern float real_c5000000;


class TESFileArray;
struct TESObjectCELL {
    void* field00;
    TESFileArray* SourceFiles;
    void* field10;
    void* field18;
    void* field20;
    void* strFullName;
    void* GrassCreateLock;
    void* GrassTaskLock;
    uint32_t flags;
    uint32_t field44;
    ExtraDataList* spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    void* field60;
    NavMeshArray* pNavMeshes;
    void* ReferencesA_pBuffer;
    void* field78;
    void* field80;
    void* spAutoWater;
    void* field90;
    void* field98;
    void* fieldA0;
    void* WaterSet_pTerminator;
    void* fieldB0;
    void* WaterSet_pTable;
    void* kSpinLock;
    void* pWorldSpace;
};

struct TESObjectLAND {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    TESObjectCELL* target;
    bool GetLandHeight(void* arg, float* out);
};

bool TESObjectLAND_GetCoordData(TESObjectLAND* self, COORD_DATA* state, void* arg, int32_t mode);
bool TESObjectLAND_GetLandHeight_COORD_DATA(TESObjectLAND* self, COORD_DATA* state, float* out);
float TESWorldSpace_GetDefaultLandHeight(void* detail);

// TESObjectLAND_GetLandHeight_NiPoint3: evaluates the query and, when it fails, writes the default value for the target.
bool TESObjectLAND::GetLandHeight(void* coord, float* height)
{
    COORD_DATA cdata;
    if (!TESObjectLAND_GetCoordData(this, &cdata, coord, 0)) {
        float value = real_c5000000;
        TESObjectCELL* target = this->target;
        if (target && !(target->flags & 1)) {
            void* detail = target->pWorldSpace;
            if (detail)
                value = TESWorldSpace_GetDefaultLandHeight(detail);
        }
        *height = value;
        return false;
    }
    return TESObjectLAND_GetLandHeight_COORD_DATA(this, &cdata, height);
}
}   // namespace ns_TESObjectLAND_GetLandHeight_NiPoint3

// @f4 0x1403a39c0  shared/tesforms/world/TESLand.cpp:5200
struct TESObjectLAND_GetLandHeight_int_Result
{
    uint64_t unk00;
    float    value; // 0x08
    uint32_t unk0c;
};

void TESObjectLAND_GetVertex(void* a, void* b, void* c, TESObjectLAND_GetLandHeight_int_Result* result);

// Reasoned: condition-style getter: the value of the computed result.
bool TESObjectLAND_GetLandHeight_int(void* a, void* b, void* c, float* value)
{
    TESObjectLAND_GetLandHeight_int_Result result;
    TESObjectLAND_GetVertex(a, b, c, &result);
    *value = result.value;
    return true;
}

// @f4 0x1403a39f0  shared/tesforms/world/TESLand.cpp:5215
namespace ns_TESObjectLAND_GetMinBlockHeight {
extern "C" float real_7f7fffff;
extern "C" float real_c5000000;
extern "C" float TESWorldSpace_GetDefaultLandHeight(void* worldSpace);

struct Cell
{
    char gap[0x40];
    unsigned char flags;
    char gap2[0x87];
    void* worldSpace;
};

struct LoadedLandData
{
    char gap[0x20];
    float heights[1];
    char gap2[0x6544];
    float offset;
};

struct TESObjectLAND
{
    char gap[0x30];
    Cell* parentCell;
    char gap2[8];
    LoadedLandData* loadedData;
    float GetMinBlockHeight(int iblock);
};

// src: PC_PDB_2019 0x1403a39f0
float TESObjectLAND::GetMinBlockHeight(int iblock)
{
    __int64 block = iblock;
    if ((int)block > 15)
        return real_7f7fffff;
    float minimum = real_7f7fffff;
    for (int i = 0; i < 0x121; ++i)
    {
        float height;
        LoadedLandData* data = loadedData;
        if (!data)
        {
            height = real_c5000000;
            Cell* cell = parentCell;
            if (cell && !(cell->flags & 1) && cell->worldSpace)
                height = TESWorldSpace_GetDefaultLandHeight(cell->worldSpace);
        }
        else
        {
            height = data->heights[block * 0x121 + i] + data->offset;
        }
        if (!(height >= minimum))
            minimum = height;
    }
    return minimum;
}
}   // namespace ns_TESObjectLAND_GetMinBlockHeight

// @f4 0x1403a3ce0  shared/tesforms/world/TESLand.cpp:5351
struct Target;
struct Arg;


void TESObjectLAND_GetColorA(Target* target, uint32_t first, uint32_t second, Arg* arg);

// Passes the source's two values on; always succeeds.
bool TESObjectLAND_GetLandColor_COORD_DATA(Target* target, const COORD_DATA& source, Arg* arg)
{
    TESObjectLAND_GetColorA(target, source.iBlock, source.iVertidx, arg);
    return true;
}

// @f4 0x1403a3d00  shared/tesforms/world/TESLand.cpp:5297
namespace ns_TESObjectLAND_GetLandColor_NiPoint3 {
extern "C" float fmodf(float dividend, float divisor);

class NiColorA {
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}

    NiColorA& operator*=(float scale)
    {
        r *= scale;
        g *= scale;
        b *= scale;
        a *= scale;
        return *this;
    }

    NiColorA& operator+=(const NiColorA& color)
    {
        r += color.r;
        g += color.g;
        b += color.b;
        a += color.a;
        return *this;
    }

    NiColorA operator*(float scale) const
    {
        return NiColorA(*this) *= scale;
    }

    NiColorA operator+(const NiColorA& color) const
    {
        return NiColorA(*this) += color;
    }

    float r, g, b, a;
};

struct COORD_DATA {
    float cellX, cellY;
    float quadrantOffsetX, quadrantOffsetY;
    int quadrantX, quadrantY, quadrant;
    float x, y;
    int quadX, quadY, vertexQuadrant;
    NiPoint3 nearestVertexPosition;
    int nearestVertex;
    int corner, edgeStart, edgeEnd;
    bool oppositeDiagonal, secondTriangle;
};

class TESObjectLAND {
public:
    bool GetLandColor(const NiPoint3& point, NiColorA& color);
    bool GetCoordData(COORD_DATA* coords, const NiPoint3& point, unsigned int flags) const;
    void GetColorA(int quadrant, int vertex, NiColorA& color) const;
};

// src: PC_PDB_2019 0x1403a3d00
bool TESObjectLAND::GetLandColor(const NiPoint3& aCoord, NiColorA& aColor)
{
    COORD_DATA cdata;
    if (!GetCoordData(&cdata, aCoord, 5))
        return false;

    NiColorA c0, c1, c2;
    const float x = fmodf(aCoord.x, 128.0f) * (1.0f / 128.0f);
    const float y = fmodf(aCoord.y, 128.0f) * (1.0f / 128.0f);
    const int quadrant = cdata.quadrant;
    GetColorA(quadrant, cdata.corner, c0);
    GetColorA(quadrant, cdata.edgeStart, c1);
    GetColorA(quadrant, cdata.edgeEnd, c2);

    if (!cdata.oppositeDiagonal && !cdata.secondTriangle)
        aColor = (c1 * (1.0f - x) + c0 * x) * (1.0f - y) + c2 * y;
    if (!cdata.oppositeDiagonal && cdata.secondTriangle)
        aColor = (c0 * (1.0f - x) + c2 * x) * y + c1 * (1.0f - y);
    if (cdata.oppositeDiagonal && !cdata.secondTriangle)
        aColor = (c0 * (1.0f - x) + c1 * x) * (1.0f - y) + c2 * y;
    if (cdata.oppositeDiagonal && cdata.secondTriangle)
        aColor = (c2 * (1.0f - x) + c0 * x) * y + c1 * (1.0f - y);
    return true;
}
}   // namespace ns_TESObjectLAND_GetLandColor_NiPoint3

// @f4 0x1403a4560  shared/tesforms/world/TESLand.cpp:855
namespace ns_TESObjectLAND_GetColorA {

extern NiColorA NiColorA_WHITE;

struct RGB {
    uint8_t r, g, b;
};

struct LoadedLandData {
    uint8_t pad00[0x4860];
    RGB colors[289][289];
};

struct TESObjectLAND {
    uint8_t pad00[0x40];
    LoadedLandData* grid;
    void GetColorA(int32_t y, int32_t x, NiColorA* out) const;
};

void TESObjectLAND::GetColorA(int32_t iblock, int32_t index, NiColorA* color) const {
    if (!grid) {
        *color = NiColorA_WHITE;
        return;
    }
    const float inv255 = 1.0f / 255.0f;
    color->r = static_cast<float>(grid->colors[iblock][index].r) * inv255;
    color->g = static_cast<float>(grid->colors[iblock][index].g) * inv255;
    color->b = static_cast<float>(grid->colors[iblock][index].b) * inv255;
    color->a = 1.0f;
}
}   // namespace ns_TESObjectLAND_GetColorA

// @f4 0x1403a4620  shared/tesforms/world/TESLand.cpp:869
// src: PC_PDB_2019 (TESObjectLAND, reduced)
class TESObjectLAND
{
public:
    enum
    {
        QUAD_COUNT = 4,
        QUAD_VERTEX_COUNT = 289     // 17 x 17 vertices per quadrant
    };

    struct LoadedLandData
    {
        char cUnknown0000[0x4860];
        unsigned char ucVertexColors[QUAD_COUNT][QUAD_VERTEX_COUNT][3];    // 4860 rgb per vertex
    };

    void SetColorA(int aiBlock, int index, const NiColorA& arColor);

private:
    char cUnknown00[0x40];
    LoadedLandData* pLoadedData;    // 40
};

// src: PC_PDB_2019 0x1403a4620
// Stores a vertex colour of one quadrant as bytes (alpha is not kept).
void TESObjectLAND::SetColorA(int aiBlock, int index, const NiColorA& arColor)
{
    pLoadedData->ucVertexColors[aiBlock][index][0] = (unsigned char)(arColor.r * 255.0f);
    pLoadedData->ucVertexColors[aiBlock][index][1] = (unsigned char)(arColor.g * 255.0f);
    pLoadedData->ucVertexColors[aiBlock][index][2] = (unsigned char)(arColor.b * 255.0f);
}

// @f4 0x1403a46b0  shared/tesforms/world/TESLand.cpp:4984
namespace ns_TESObjectLAND_GetGeometry_NiPoint3 {
extern "C" bool TESObjectLAND_GetCoordData(void* self, void* out, void* a3, uint32_t a4);

struct TESObjectLAND {
    uint8_t unk00[0x40];
    void** pLoadedData;
};

struct Cls_sub {
    uint8_t unk00[0x128];
    void** ptr128;
    uint8_t unk130[2];
    uint16_t count132;
};

extern "C" void* TESObjectLAND_GetGeometry_NiPoint3(TESObjectLAND* self, void* arPoint)
{
    uint8_t cdata[0x50];
    if (TESObjectLAND_GetCoordData(self, cdata, arPoint, 8)) {
        void** table = self->pLoadedData;
        if (table != nullptr) {
            uint32_t idx = *reinterpret_cast<uint32_t*>(cdata + 0x18);
            Cls_sub* sub = static_cast<Cls_sub*>(table[idx]);
            if (sub != nullptr) {
                if (sub->count132 > 0) {
                    return *sub->ptr128;
                }
            }
        }
    }
    return nullptr;
}
}   // namespace ns_TESObjectLAND_GetGeometry_NiPoint3

// @f4 0x1403a4710  shared/tesforms/world/TESLand.cpp:4996
uint64_t TESObjectLAND_GetGeometry_uint(uint64_t self, uint64_t auiBlock)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x40);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(auiBlock)) * 8));
        if (!(value2 == 0)) {
            const uint16_t value3 = *reinterpret_cast<const uint16_t*>(value2 + 0x132);
            if (!(value3 <= 0)) {
                const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x128);
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
                return value5;
            }
            return static_cast<uint64_t>(0);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x1403a5350  shared/tesforms/world/TESLand.cpp:4831
namespace ns_TESObjectLAND_GetLandNormal_TESLand {
// Reads a record of kind 5 from the source into a stack record (TESObjectLAND_GetCoordData) and, when that works, applies it with
// the two extra arguments (TESObjectLAND_GetLandNormal_COORD_DATA). Real names unknown.

struct Record
{
    char data[0x50];
};

struct TESObjectLAND
{
    bool TESObjectLAND_GetCoordData(Record* record, void* source, uint32_t kind);
    bool TESObjectLAND_GetLandNormal_COORD_DATA(Record* record, void* a, void* b);
    bool TESObjectLAND_GetLandNormal_TESLand(void* source, void* a, void* b);
};

bool TESObjectLAND::TESObjectLAND_GetLandNormal_TESLand(void* aCoord, void* aNormal, void* aFaceNormal)
{
    Record cdata;
    if (!TESObjectLAND_GetCoordData(&cdata, aCoord, 5))
        return false;
    return TESObjectLAND_GetLandNormal_COORD_DATA(&cdata, aNormal, aFaceNormal);
}
}   // namespace ns_TESObjectLAND_GetLandNormal_TESLand

// @f4 0x1403a5e10  shared/tesforms/world/TESLand.cpp:4952
namespace ns_TESObjectLAND_VertexInRect {
// addr: 0x1403a5e10
// src: reasoned, PC_PDB_2019 0x1403a5e10
// TESObjectLAND VertexInRect, tests a cell relative vertex against a world rectangle



class TESObjectCELL {
public:
    int TESObjectCELL_GetDataX() const;   // GetDataX
    int TESObjectCELL_GetDataY() const;   // GetDataY
};

class LoadedLandData {
public:
    char pad[0x6560];
    int iX;
    int iY;
};

class TESObjectLAND {
public:
    bool TESObjectLAND_VertexInRect(tagRECT* apRect, const NiPoint3& aPoint);
    char pad0[0x30];
    TESObjectCELL* pParentCell;
    QueuedFile* spQueuedTextures;
    LoadedLandData* pLoadedData;
};

bool TESObjectLAND::TESObjectLAND_VertexInRect(tagRECT* apRect, const NiPoint3& aPoint)
{
    if (apRect) {
        int cellX, cellY;
        if (pLoadedData) cellY = pLoadedData->iY;
        else if (pParentCell) cellY = pParentCell->TESObjectCELL_GetDataY();
        else cellY = 0;
        cellX = 0;
        if (pLoadedData) cellX = pLoadedData->iX;
        else if (pParentCell) cellX = pParentCell->TESObjectCELL_GetDataX();
        float fX = (float)(cellX << 12) + 2048.0f + aPoint.x;
        float fY = (float)(cellY << 12) + 2048.0f + aPoint.y;
        if (fX > (float)apRect->right || fY > (float)apRect->top || !(fX >= (float)apRect->left) || !(fY >= (float)apRect->bottom)) return false;
    }
    return true;
}
}   // namespace ns_TESObjectLAND_VertexInRect

// @f4 0x1403a5f20  shared/tesforms/world/TESLand.cpp:3354
// src: REASONED tests whether any selected bits of the field are set.
bool ByteAt28HasMaskBitsWith27(const uint8_t* fields) {
    return (fields[40] & 0x27) != 0;
}

// @f4 0x1403a5f30  shared/tesforms/world/TESLand.cpp:3362
struct Flags
{
	char pad00[0x28];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool TESObjectLAND_IsLoaded(const Flags* apThis)
{
	return apThis->ucField;
}

// @f4 0x1403a5f40  shared/tesforms/world/TESLand.cpp:3373
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt28Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[10] |= 0x8;
    } else {
        fields[10] &= ~0x8;
    }
}

// @f4 0x1403a5f60  shared/tesforms/world/TESLand.cpp:605
namespace ns_TESObjectLAND_GetDefaultTexture {
class TESLandTexture;
extern void* pDefText;

void* TESObjectLAND_GetDefaultTexture()
{
    return pDefText;
}
}   // namespace ns_TESObjectLAND_GetDefaultTexture

// @f4 0x1403a5f70  shared/tesforms/world/TESLand.cpp:611
namespace ns_TESObjectLAND_GetDefTriListBLOCK {
extern void* pDefTriListBLOCK;

void* TESObjectLAND_GetDefTriListBLOCK()
{
    return pDefTriListBLOCK;
}
}   // namespace ns_TESObjectLAND_GetDefTriListBLOCK

// @f4 0x1403a5f80  shared/tesforms/world/TESLand.cpp:5546
namespace ns_TESObjectLAND_RunGeometryEnum_NiPoint3 {
struct TESObjectLAND;
struct Localm18;

struct TESObjectLAND
{
	char pad00[0x28];
	unsigned char u28;
    void RunGeometryEnum(const NiPoint3& apArg1, float afArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4);
};


struct Localm18
{
	float f0;
	float f4;
	float f8;
	float fc;
};

void TESObjectLAND_RunGeometryEnum_NiBound(float, void*, unsigned __int64, unsigned __int64);

void TESObjectLAND::RunGeometryEnum(const NiPoint3& epicenter, float affectradius, unsigned __int64 EnumFunc, unsigned __int64 param)
{
	Localm18 affectbound;
	if ((u28 & 8))
	{
	float v0 = epicenter.y;
	affectbound.f0 = epicenter.x;
	float v1 = epicenter.z;
	affectbound.f4 = v0;
	affectbound.f8 = v1;
	affectbound.fc = affectradius;
	TESObjectLAND_RunGeometryEnum_NiBound(v1, &affectbound, EnumFunc, param);
	}
}
}   // namespace ns_TESObjectLAND_RunGeometryEnum_NiPoint3

// @f4 0x1403a5fd0  shared/tesforms/world/TESLand.cpp:5561
namespace ns_TESObjectLAND_RunGeometryEnum_NiBound {
extern float NiPoint3_ZERO;

struct NiBound
{
    NiPoint3 center;
    union
    {
        volatile float radius;
        volatile uint32_t radiusBits;
    };
};

struct GeometryBound
{
    float x;
    float y;
    float z;
    union
    {
        float radius;
        volatile uint32_t radiusBits;
    };
};

struct LoadedLandData
{
    void* blockGeometry[4];
};


typedef void (__cdecl *GeometryEnumFunc)(BSGeometry*, void*);

bool NiBound_TestIntersect(float, const NiBound&, const NiPoint3&, const NiBound&, const NiPoint3&);
void TESObjectLAND_RunGeometryEnumBlock(void*, int, const NiBound&, GeometryEnumFunc, void*);

class TESObjectLAND
{
public:
    void RunGeometryEnum(const NiBound& affectbound, GeometryEnumFunc EnumFunc, void* param);
};

void TESObjectLAND::RunGeometryEnum(const NiBound& affectbound, GeometryEnumFunc EnumFunc, void* param)
{
    if ((*(uint8_t*)(this + 0x28) & 8) != 0)
    {
        int blockIndex = 0;
        do
        {
            LoadedLandData* pLoadedData = *(LoadedLandData**)(this + 0x40);
            void* geometry = pLoadedData->blockGeometry[blockIndex];
            GeometryBound* geometryBound = (GeometryBound*)((uint8_t*)geometry + 0xb0);

            NiBound blockbound;
            blockbound.center.x = geometryBound->x;
            blockbound.center.y = geometryBound->y;
            blockbound.center.z = geometryBound->z;
            blockbound.radius = geometryBound->radius;
            blockbound.radiusBits = geometryBound->radiusBits;

            const NiPoint3& offset = *(const NiPoint3*)&NiPoint3_ZERO;
            if (NiBound_TestIntersect(0.0f, affectbound, offset, blockbound, offset))
            {
                TESObjectLAND_RunGeometryEnumBlock(this, blockIndex, affectbound, EnumFunc, param);
            }

            ++blockIndex;
        } while (blockIndex < 4);
    }
}
}   // namespace ns_TESObjectLAND_RunGeometryEnum_NiBound

// @f4 0x1403a60e0  shared/tesforms/world/TESLand.cpp:1307
namespace ns_TESObjectLAND_GetWorldOffsetForBlock {
extern "C" int TESObjectCELL_GetDataX(void* self);
extern "C" int TESObjectCELL_GetDataY(void* self);
extern "C" float real_45000000;

class TESObjectCELL;
struct TESObjectLAND {
    uint8_t unk00[0x30];
    TESObjectCELL* pParentCell;
    uint8_t unk38[8];
    void* pLoadedData;
};

extern "C" float* TESObjectLAND_GetWorldOffsetForBlock(TESObjectLAND* self, float* out)
{
    int x;
    void* p = self->pLoadedData;
    if (p != nullptr) {
        x = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p) + 0x6560);
    } else {
        void* q = self->pParentCell;
        if (q != nullptr) {
            x = TESObjectCELL_GetDataX(q);
        } else {
            x = 0;
        }
    }
    out[0] = static_cast<float>(x << 12) + real_45000000;

    void* p2 = self->pLoadedData;
    int y;
    if (p2 != nullptr) {
        y = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p2) + 0x6564);
    } else {
        void* q2 = self->pParentCell;
        if (q2 != nullptr) {
            y = TESObjectCELL_GetDataY(q2);
        } else {
            y = 0;
        }
    }
    out[1] = static_cast<float>(y << 12) + real_45000000;

    void* p3 = self->pLoadedData;
    float z;
    if (p3 != nullptr) {
        z = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p3) + 0x6568);
    } else {
        z = 0.0f;
    }
    out[2] = z;
    return out;
}
}   // namespace ns_TESObjectLAND_GetWorldOffsetForBlock

// @f4 0x1403a61a0  shared/tesforms/world/TESLand.cpp:623
namespace ns_TESObjectLAND_InitializeStatics {
extern unsigned char TESObjectLAND_bStaticsDefined;
void TESObjectLAND_LoadedLandData_InitSDM();

void TESObjectLAND_InitializeStatics()
{
    TESObjectLAND_LoadedLandData_InitSDM();
    TESObjectLAND_bStaticsDefined = 1;
}
}   // namespace ns_TESObjectLAND_InitializeStatics

// @f4 0x1403a61c0  shared/tesforms/world/TESLand.cpp:634
namespace ns_TESObjectLAND_KillStatics {
extern unsigned char TESObjectLAND_bStaticsDefined;
void TESObjectLAND_LoadedLandData_KillSDM();

void TESObjectLAND_KillStatics()
{
    if (TESObjectLAND_bStaticsDefined != 0)
    {
        TESObjectLAND_LoadedLandData_KillSDM();
    }
    TESObjectLAND_bStaticsDefined = 0;
}
}   // namespace ns_TESObjectLAND_KillStatics

// @f4 0x1403a67a0  shared/tesforms/world/TESLand.cpp:1856
namespace ns_TESObjectLAND_MergeMatchingTextures {
struct TextureSet;

struct LandTexture {
  void *formData[4];
  TextureSet *textureSet;
  TextureSet *getSet() const { return textureSet; }
};

enum { layerCount = 12, verticesPerLayer = 17 * 17 };
typedef unsigned char LandWeights[verticesPerLayer];

// src: reasoned from merging terrain textures by set and assigning the base weight
void MergeLandTextureLayers(const LandTexture *apDefText, LandTexture **apTextA, LandWeights *apTexWeightA) {
  TextureSet *baseSet = apDefText ? apDefText->getSet() : 0;
  for (short layer = 0; layer < layerCount; ++layer) {
    TextureSet *set = apTextA[layer] ? apTextA[layer]->getSet() : 0;
    if (!set)
      continue;
    for (short other = layer + 1; other < layerCount; ++other) {
      TextureSet *otherSet = apTextA[other] ? apTextA[other]->getSet() : 0;
      if (otherSet && set == otherSet) {
        for (int vertex = 0; vertex < verticesPerLayer; ++vertex) {
          apTexWeightA[layer][vertex] += apTexWeightA[other][vertex];
          for (unsigned src = other + 1; src < layerCount; ++src)
            apTexWeightA[src - 1][vertex] = apTexWeightA[src][vertex];
          apTexWeightA[layerCount - 1][vertex] = 0;
        }
        for (unsigned src = other + 1; src < layerCount; ++src)
          apTextA[src - 1] = apTextA[src];
        apTextA[layerCount - 1] = 0;
        --other;
      }
    }
    if (baseSet && set == baseSet) {
      for (int vertex = 0; vertex < verticesPerLayer; ++vertex) {
        for (unsigned src = layer + 1; src < layerCount; ++src)
          apTexWeightA[src - 1][vertex] = apTexWeightA[src][vertex];
        apTexWeightA[layerCount - 1][vertex] = 0;
      }
      for (unsigned src = layer + 1; src < layerCount; ++src)
        apTextA[src - 1] = apTextA[src];
      apTextA[layerCount - 1] = 0;
      --layer;
    }
  }

  for (int vertex = 0; vertex < verticesPerLayer; ++vertex) {
    int sum = 0;
    for (unsigned layer = layerCount; layer > 0; --layer) {
      sum += apTexWeightA[layer - 1][vertex];
      apTexWeightA[layer][vertex] = apTexWeightA[layer - 1][vertex];
    }
    int remainder = 255 - sum;
    remainder = remainder < 0 ? 0 : remainder;
    apTexWeightA[0][vertex] = static_cast<unsigned char>(remainder > 255 ? 255 : remainder);
  }
}
}   // namespace ns_TESObjectLAND_MergeMatchingTextures

// @f4 0x1403a6a60  shared/tesforms/world/TESLand.cpp:3002
namespace ns_TESObjectLAND_CreateCellHfCollision {
class NiNode;
class NiNode {
public:
    char sceneObject[0x128];
    NiAVObject** m_ppkData;
    unsigned short m_usMaxSize, m_usSize;
};
class CellHfCollision {
public:
    struct CreateData {
        NiPoint3 Scale, Translation;
        NiPoint2 Width;
        const float* pfHeightData;
        const unsigned short* pShapeTagData;
        BSGeometry** ppGeometry;
        unsigned iGeometryCount;
        float fOffset;
        int iBlockSize;
        float fFriction;
        CFilter CollisionFilter;
    };
    void Kill();
    bool Create(const CreateData&, hknpBSMaterialProperties*);
};
class ExtraDataList { public: CellHfCollision* GetCellHfCollision() const; };
class TESObjectCELL {
public:
    char cellComponents[0x48];
    ExtraDataList* spExtraList;
    void GetDataXandY(int&, int&) const;
};
struct ShapeArray : BSTArrayHeapAllocator, BSTArrayBase {};
extern void CellHfCollision_AddCollisionObjForShape(CellHfCollision*, ShapeArray&, const CellHfCollision::CreateData&);
extern void BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear(ShapeArray*, bool);
extern int TESObjectCELL_GetHideLand_uint(const TESObjectCELL*, unsigned);
namespace HeightField { unsigned QHighResEdgeSize(); }
extern float fLandFriction_uValue_str;
extern const float real_45000000, real_3f800000;
extern NiPoint2 width_TESLand;
extern unsigned S19_TESLand;
class TESObjectLAND : public TESForm, public TESChildCell {
public:
    struct LoadedLandData {
        NiNode* ppMesh[4];
        float pfHeights[1156];
        unsigned char pPercentArrays[13872];
        unsigned char pColors[3468];
        unsigned char pNormals[3468];
        ShapeArray SaveLoadHfDataA;
        char texturesAndBounds[0x6568 - 0x6390];
        float fBaseHeight;
    };
    struct { unsigned iFlags; } Data;
    TESObjectCELL* pParentCell;
    QueuedFile* spQueuedTextures;
    LoadedLandData* pLoadedData;
    void CreateCellHfCollision(float*, unsigned short*, hknpBSMaterialProperties*, unsigned, bool);
};
// src: PC_PDB_2019 0x1403a6a60
void TESObjectLAND::CreateCellHfCollision(float* apHeights, unsigned short* apShapeTags, hknpBSMaterialProperties* apMaterialProperties, unsigned auiSize, bool abForce)
{
    if (!pParentCell) return;
    CellHfCollision* collision = pParentCell->spExtraList->GetCellHfCollision();
    if (!collision || !pLoadedData) return;
    if (!apHeights) apHeights = pLoadedData->pfHeights;
    collision->Kill();
    BSGeometry* pquadstrips[4];
    for (unsigned char quad = 0; quad < 4; ++quad) {
        pquadstrips[quad] = 0;
        NiNode* node = pLoadedData->ppMesh[quad];
        if (node && (TESObjectCELL_GetHideLand_uint(pParentCell, quad) != 2 || abForce)) {
            pquadstrips[quad] = node->m_usSize > 0 && node->m_ppkData[0] ? node->m_ppkData[0]->IsGeometry() : 0;
        }
    }
    CellHfCollision::CreateData cdata;
    cdata.pfHeightData = apHeights;
    cdata.pShapeTagData = apShapeTags;
    cdata.ppGeometry = pquadstrips;
    cdata.iGeometryCount = 4;
    cdata.fFriction = fLandFriction_uValue_str;
    cdata.CollisionFilter.uiFilter = 0x10011;
    cdata.fOffset = pLoadedData->fBaseHeight;
    unsigned edge = (Data.iFlags & 0x20) ? HeightField::QHighResEdgeSize() : 17;
    float scale = real_45000000 / float(edge - 1);
    cdata.Scale.x = scale;
    cdata.Scale.y = real_3f800000;
    cdata.Scale.z = scale;
    cdata.iBlockSize = edge;
    int ix, iy;
    pParentCell->GetDataXandY(ix, iy);
    if (!(S19_TESLand & 1)) {
        S19_TESLand |= 1;
        width_TESLand.x = real_45000000;
        width_TESLand.y = real_45000000;
    }
    const NiPoint2& halfCell = width_TESLand;
    const NiPoint2 center = {float(ix * 4096) + halfCell.x, float(iy * 4096) + halfCell.y};
    cdata.Translation.x = center.x;
    cdata.Translation.y = center.y;
    cdata.Translation.z = 0.0f;
    cdata.Width = halfCell;
    if (!pLoadedData->SaveLoadHfDataA.size)
        collision->Create(cdata, apMaterialProperties);
    else
        CellHfCollision_AddCollisionObjForShape(collision, pLoadedData->SaveLoadHfDataA, cdata);
    BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear(&pLoadedData->SaveLoadHfDataA, true);
}
}   // namespace ns_TESObjectLAND_CreateCellHfCollision

// @f4 0x1403a6d30  shared/tesforms/world/TESLand.cpp:3102
namespace ns_TESObjectLAND_IsLandMarkedHiRes {
struct TESObjectLAND
{
    uint32_t TESObjectLAND_IsLandMarkedHiRes() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 5; // 0x28
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t TESObjectLAND::TESObjectLAND_IsLandMarkedHiRes() const
{
    return flag;
}
}   // namespace ns_TESObjectLAND_IsLandMarkedHiRes

// @f4 0x1403a6e40  shared/tesforms/world/TESLand.cpp:798
namespace ns_TESObjectLAND_GetVertex {
extern float real_c5000000;
extern float lambda_1472f570_operator_call_helper[];

extern "C" float TESWorldSpace_GetDefaultLandHeight(void* p);

struct TESObjectCELL
{
    char pad00[0x40];
    uint8_t flags40;
    char pad41[0xc8 - 0x41];
    void* pWorldSpace;
};

struct LoadedLandData
{
    char pad00[0x20];
    float heights[1];
};

class TESObjectLAND
{
public:
    char pad00[0x30];
    TESObjectCELL* parentCell;
    char pad38[8];
    LoadedLandData* loadedData;

    // src: PC_PDB_2019 0x1403a6e40
    void GetVertex(int aiblock, int index, NiPoint3& vert) const;
};

void TESObjectLAND::GetVertex(int aiblock, int index, NiPoint3& vert) const
{
    if (!loadedData)
    {
        TESObjectCELL* cell = parentCell;
        float height = real_c5000000;
        if (cell && !(cell->flags40 & 1) && cell->pWorldSpace)
            height = TESWorldSpace_GetDefaultLandHeight(cell->pWorldSpace);
        vert.z = height;
        vert.x = 0.0f;
        vert.y = 0.0f;
        return;
    }
    int row = index / 17;
    int col = index - row * 17;
    vert.x = (float)(col * 128) + lambda_1472f570_operator_call_helper[aiblock + 0x59d6b38 / 4];
    vert.y = (float)(row * 128) + lambda_1472f570_operator_call_helper[aiblock + 0x59d6b48 / 4];
    float z = loadedData->heights[aiblock * 0x121 + index];
    vert.z = z;
    vert.z = vert.z + *(float*)((char*)loadedData + 0x6568);
}
}   // namespace ns_TESObjectLAND_GetVertex

// @f4 0x1403a6f20  shared/tesforms/world/TESLand.cpp:821
namespace ns_TESObjectLAND_GetNormal {

struct CHAR_NORM {
    int8_t x, y, z;
};

struct LoadedLandData {
    uint8_t pad00[0x55EC];
    CHAR_NORM normals[289][289];
};

struct TESObjectLAND {
    uint8_t pad00[0x40];
    LoadedLandData* data;
    void GetNormal(int32_t row, int32_t col, NiPoint3* out) const;
};

void TESObjectLAND::GetNormal(int32_t iblock, int32_t index, NiPoint3* norm) const {
    if (!data) {
        norm->x = 0.0f;
        norm->y = 0.0f;
        norm->z = 1.0f;
        return;
    }
    norm->x = static_cast<float>(data->normals[iblock][index].x) * (1.0f / 127.0f);
    norm->y = static_cast<float>(data->normals[iblock][index].y) * (1.0f / 127.0f);
    norm->z = static_cast<float>(data->normals[iblock][index].z) * (1.0f / 127.0f);
    norm->Unitize();
}
}   // namespace ns_TESObjectLAND_GetNormal

// @f4 0x1403a6fc0  shared/tesforms/world/TESLand.cpp:813
extern "C" void TESObjectLAND_SetVertex(void* self, int32_t x, int32_t y, void* r9)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint8_t* field = *reinterpret_cast<uint8_t**>(base + 0x40);
    if (field != nullptr) {
        float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(r9) + 8);
        value -= *reinterpret_cast<float*>(field + 0x6568);
        int64_t ix = static_cast<int64_t>(x);
        int64_t iy = static_cast<int64_t>(y);
        int64_t index = ix * 0x121 + iy;
        *reinterpret_cast<float*>(field + index * 4 + 0x20) = value;
    }
}

// @f4 0x1403a7000  shared/tesforms/world/TESLand.cpp:835
void TESObjectLAND_SetNormal_CHAR_NORM(uint64_t self, uint64_t aiBlock, uint64_t index, uint64_t arNorm)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x40);
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arNorm);
        *reinterpret_cast<uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(index)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aiBlock)))) * 0x121)) + value1 + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(index)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aiBlock)))) * 0x121)) * 2) + 0x55ec) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x40);
        const uint8_t value5 = *reinterpret_cast<const uint8_t*>(arNorm + 0x1);
        *reinterpret_cast<uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(index)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aiBlock)))) * 0x121)) + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(index)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aiBlock)))) * 0x121)) * 2) + value4 + 0x55ed) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x40);
        const uint8_t value8 = *reinterpret_cast<const uint8_t*>(arNorm + 0x2);
        *reinterpret_cast<uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(index)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aiBlock)))) * 0x121)) + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(index)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aiBlock)))) * 0x121)) * 2) + value7 + 0x55ee) = static_cast<uint8_t>(static_cast<uint32_t>(value8));
    }
}

// @f4 0x1403a7060  shared/tesforms/world/TESLand.cpp:845
namespace ns_TESObjectLAND_SetNormal_NiPoint3 {
// addr: 0x1403a7060
// src: reasoned


struct LoadedLandData {
    uint8_t unk00[0x55ec];
    int8_t normals[0x121][0x121][3];
};

struct TESObjectLAND {
    void TESObjectLAND_SetNormal_NiPoint3(int32_t row, int32_t column, const NiColor& normal);

    uint8_t unk00[0x40];
    LoadedLandData* data;
};

// Stores a terrain vertex normal as signed bytes scaled by 127.
void TESObjectLAND::TESObjectLAND_SetNormal_NiPoint3(int32_t aiBlock, int32_t index, const NiColor& arNorm) {
    if (data) {
        data->normals[aiBlock][index][0] = static_cast<int8_t>(static_cast<int32_t>(arNorm.r * 127.0f));
        data->normals[aiBlock][index][1] = static_cast<int8_t>(static_cast<int32_t>(arNorm.g * 127.0f));
        data->normals[aiBlock][index][2] = static_cast<int8_t>(static_cast<int32_t>(arNorm.b * 127.0f));
    }
}
}   // namespace ns_TESObjectLAND_SetNormal_NiPoint3

// @f4 0x1403a70e0  shared/tesforms/world/TESLand.cpp:5581
namespace ns_TESObjectLAND_RunGeometryEnumBlock {
class NiBound {
public:
    NiBound(const NiBound& bound) : m_kCenter(bound.m_kCenter), m_fRadius(bound.m_fRadius) {}

    void CopyRadius(const NiBound& bound) { memcpy(&m_fRadius, &bound.m_fRadius, sizeof(m_fRadius)); }

    static bool TestIntersect(float time, const NiBound& first, const NiPoint3& firstVelocity,
                              const NiBound& second, const NiPoint3& secondVelocity);

private:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject {
public:
    const NiBound& GetWorldBound() const { return m_kWorldBound; }

private:
    unsigned char m_objectAndTransformState[0xb0];
    NiBound m_kWorldBound;
    unsigned char m_previousTransformAndCollisionState[0x60];
};

class BSGeometry : public NiAVObject {};

class NiNode : public NiAVObject {
public:
    BSGeometry* GetLandGeometry() const { return static_cast<BSGeometry*>(m_kChildren.data[0]); }

private:
    struct ChildArray {
        void* dispatch;
        NiAVObject** data;
        unsigned short capacity, size, count, growBy;
    } m_kChildren;
};

class TESObjectLAND {
protected:
    void RunGeometryEnumBlock(int block, const NiBound& bound, void (*visit)(BSGeometry*, void*), void* context);

private:
    enum { kGeometryLoaded = 8 };
    unsigned char m_formState[0x28];
    unsigned int m_landFlags;
    unsigned char m_textureAndCellState[0x14];
    NiNode** m_landBlocks;
};

extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x1403a70e0
void TESObjectLAND::RunGeometryEnumBlock(int iblock, const NiBound& affectbound,
                                        void (*EnumFunc)(BSGeometry*, void*), void* param) {
    if (m_landFlags & kGeometryLoaded) {
        BSGeometry* geometry = m_landBlocks[iblock]->GetLandGeometry();
        const NiBound& worldBound = geometry->GetWorldBound();
        NiBound tribound(worldBound);
        tribound.CopyRadius(worldBound);
        if (NiBound::TestIntersect(0.0f, affectbound, NiPoint3_ZERO, tribound, NiPoint3_ZERO))
            EnumFunc(geometry, param);
    }
}
}   // namespace ns_TESObjectLAND_RunGeometryEnumBlock

// @f4 0x1403a7850  shared/tesforms/world/TESLand.cpp:5949
namespace ns_TESObjectLAND_LoadedLandData_KillSDM {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryManager {
  void MemoryManager_UpdateInitState(unsigned *state);
  void MemoryManager_Deallocate(void *memory, bool aligned);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
static inline void freeMemory(void *memory) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(memory, false);
}
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
struct GrassPage {
  char pageData[0x6570];
  GrassPage *next;
  void TESObjectLAND_LoadedLandData_dtor();
  ~GrassPage() { TESObjectLAND_LoadedLandData_dtor(); }
  static void operator delete(void *p) { freeMemory(p); }
};
struct GrassResource {
  virtual ~GrassResource();
};
extern GrassPage *pLoadedLandDataFreeHead;
extern unsigned uiCurrentOutstanding, uiCurrentCacheSize;
extern GrassResource *pDefText, *pDefTextTexSet;
extern void *pDefTriListBLOCK, *pDefColorBLOCK, *pDefNormalBLOCK, *pDefTextureBLOCK,
    *pDefNormalSetBLOCK;
extern void *ppDefVertexBLOCK[4];

void TESObjectLAND_LoadedLandData_KillSDM() {
  MemoryContext context(105);
  GrassPage *page = pLoadedLandDataFreeHead;
  while (page) {
    GrassPage *old = page;
    page = page->next;
    delete old;
  }
  uiCurrentOutstanding = 0;
  uiCurrentCacheSize = 0;
  pLoadedLandDataFreeHead = 0;
  delete pDefText;
  pDefText = 0;
  delete pDefTextTexSet;
  pDefTextTexSet = 0;
  freeMemory(pDefTriListBLOCK);
  freeMemory(pDefColorBLOCK);
  freeMemory(pDefNormalBLOCK);
  freeMemory(pDefTextureBLOCK);
  freeMemory(pDefNormalSetBLOCK);
  pDefTriListBLOCK = 0;
  pDefColorBLOCK = 0;
  pDefNormalBLOCK = 0;
  pDefTextureBLOCK = 0;
  pDefNormalSetBLOCK = 0;
  for (int i = 0; i < 4; ++i) {
    freeMemory(ppDefVertexBLOCK[i]);
    ppDefVertexBLOCK[i] = 0;
  }
  context.restore();
}
}   // namespace ns_TESObjectLAND_LoadedLandData_KillSDM

// @f4 0x1403a7be0  shared/tesforms/world/TESLand.cpp:6030
namespace ns_TESObjectLAND_LoadedLandData_Release {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern __declspec(thread) unsigned etMemContextS;
struct AutoMemContext {
  unsigned previous;
  AutoMemContext(unsigned context) throw() : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~AutoMemContext() throw() { etMemContextS = previous; }
};
static inline MemoryManager *GetMemoryManager() throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

struct NiPoint2 {
  float x, y;
  NiPoint2() {}
  NiPoint2(float a, float b) : x(a), y(b) {}
};
struct SaveLoadArray {
  void *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  unsigned pad2;
};

extern TESLandTexture *pDefText;
extern BSSpinLock LoadedLandDataCacheLock;
extern unsigned uiCurrentCacheSize;
extern unsigned uiCurrentOutstanding;

class TESObjectLAND {
public:
  struct LoadedLandData {
    NiNode *ppMesh[4];
    float pfHeights[1156];
    unsigned char pPercentArrays[4][289][12];
    unsigned char pColors[4][289][3];
    CHAR_NORM pNormals[4][289];
    SaveLoadArray SaveLoadHfDataA;
    NiPointer<BSTriShape> spGeom[4];
    NiPointer<BSTriShape> spBorder;
    NiPoint2 HeightExtents;
    TESLandTexture *pDefQuadTexture[4];
    TESLandTexture *pQuadTextureArray[4][12];
    int iCellX;
    int iCellY;
    float fBaseHeight;
    LoadedLandData *pNext;

    static void Release(LoadedLandData *apLoadedLandData) throw();
    static void operator delete(void *p) throw() {
      MemoryManager_Deallocate(GetMemoryManager(), p, false);
    }

  private:
    ~LoadedLandData() throw();
  };
};
extern TESObjectLAND::LoadedLandData *pLoadedLandDataFreeHead;

// src: PC_PDB_2019 0x1403a7be0
void TESObjectLAND::LoadedLandData::Release(LoadedLandData *apLoadedLandData) throw() {
  AutoMemContext context(0x69);
  if (apLoadedLandData) {
    LoadedLandDataCacheLock.Lock();
    if (uiCurrentCacheSize + uiCurrentOutstanding < 37) {
      ++uiCurrentCacheSize;
      for (int i = 0; i < 4; ++i)
        apLoadedLandData->pDefQuadTexture[i] = pDefText;
      apLoadedLandData->HeightExtents = NiPoint2(FLT_MAX, -FLT_MAX);
      apLoadedLandData->spBorder = 0;
      apLoadedLandData->fBaseHeight = 0.0f;
      apLoadedLandData->pNext = pLoadedLandDataFreeHead;
      pLoadedLandDataFreeHead = apLoadedLandData;
    } else {
      delete apLoadedLandData;
    }
    --uiCurrentOutstanding;
    LoadedLandDataCacheLock.Unlock();
  }
}
}   // namespace ns_TESObjectLAND_LoadedLandData_Release

// @f4 0x1403a7d70  shared/tesforms/world/TESLand.cpp:6066
namespace ns_TESObjectLAND_LoadedLandData_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern uint64_t pDefText;

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Ptr
{
    NiRefObject* ptr;

    Ptr() : ptr(0) {}

    void Reset()
    {
        NiRefObject* old = ptr;
        if (old) {
            ptr = 0;
            long count0 = _InterlockedDecrement(&old->refCount);
            if (count0 == 0)
                old->DeleteThis();
        }
    }
};

struct Member6378
{
    void* unk0;
    void* unk8;
    Member6378() { BSTArrayHeapAllocator_ctor(this); }
};

struct Member6388
{
    void* unk0;
    Member6388() { BSTArrayBase_ctor(this); }
};

struct Range
{
    void* unk0;
    float unk8;
    float unkc;
    Range()
    {
        unk8 = 3.402823466e+38f;
        unkc = -3.402823466e+38f;
        unk0 = 0;
    }
};

class TESObjectLAND
{
public:
    struct LoadedLandData
    {
        void* unk0[4];
        uint8_t unk20[0x6378 - 0x20];
        Member6378 unk6378;
        Member6388 unk6388;
        Ptr unk6390[4];
        Range unk63b0;
        uint64_t unk63c0[4];
        uint8_t unk63e0[0x6560 - 0x63e0];
        void* unk6560;
        uint32_t unk6568;

        LoadedLandData();
    };
};

// src: PC_PDB_2019 0x1403a7d70
TESObjectLAND::LoadedLandData::LoadedLandData() : unk6560(0), unk6568(0)
{
    for (uint32_t i = 0; i < 4; ++i) {
        unk0[i] = 0;
        unk6390[i].Reset();
        unk63c0[i] = pDefText;
    }
}
}   // namespace ns_TESObjectLAND_LoadedLandData_ctor

// @f4 0x1403a7ff0  shared/tesforms/world/TESLand.cpp:2158
// Does nothing (an empty override or callback).
void TESObjectLAND_RemoveFromLandShaderBuffers()
{
}

// @f4 0x1403a8000  shared/tesforms/world/TESLand.cpp:2232
// Does nothing (an empty override or callback).
void TESObjectLAND_UpdateGPUShaderBuffers()
{
}

// @f4 0x1403a8010  shared/tesforms/world/TESLand.cpp:2250
// Does nothing (an empty override or callback).
void TESObjectLAND_ClearLandShaderBuffers()
{
}

// @f4 0x1403a8020  shared/tesforms/world/TESLand.cpp:2270
// Does nothing (an empty override or callback).
void TESObjectLAND_CullLandShaderBuffers()
{
}

// @f4 0x1403a8030  shared/tesforms/world/TESLand.cpp:2313
// Does nothing (an empty override or callback).
void TESObjectLAND_DebugOutputLandShaderData()
{
}

// @f4 0x1403a9110  shared/tesforms/world/TESLand.cpp:3831
namespace ns_TESObjectLAND_RemoveTextureFromArrays {


struct LandShapeArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;
};

class TESObjectLAND
{
public:
	struct LoadedLandData
	{
		NiNode* ppMesh[4];
		float pfHeights[4][289];
		unsigned char pPercentArrays[4][289][12];
		unsigned char pColors[4][289][3];
		CHAR_NORM pNormals[4][289];
		LandShapeArray SaveLoadHfDataA;
		BSTriShape* spGeom[4];
		BSTriShape* spBorder;
		NiPoint2 HeightExtents;
		TESLandTexture* pDefQuadTexture[4];
		TESLandTexture* pQuadTextureArray[4][12];
		int iCellX;
		int iCellY;
		float fBaseHeight;
		LoadedLandData* pNext;
	};

	static void RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, LoadedLandData* apLoadedData, bool abUpdatePercents);
};

// src: PC_PDB_2019 0x1403a9110
void TESObjectLAND::RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, LoadedLandData* apLoadedData, bool abUpdatePercents)
{
	if (acBlock < 4 && asRemoveIndex < 12 && apLoadedData)
	{
		for (int i = asRemoveIndex; i < 11; ++i)
			apLoadedData->pQuadTextureArray[acBlock][i] = apLoadedData->pQuadTextureArray[acBlock][i + 1];
		apLoadedData->pQuadTextureArray[acBlock][11] = 0;
		if (abUpdatePercents)
		{
			for (int v = 0; v < 289; ++v)
			{
				for (unsigned int j = asRemoveIndex; j < 11; ++j)
					apLoadedData->pPercentArrays[acBlock][v][j] = apLoadedData->pPercentArrays[acBlock][v][j + 1];
				apLoadedData->pPercentArrays[acBlock][v][11] = 0;
			}
		}
	}
}
}   // namespace ns_TESObjectLAND_RemoveTextureFromArrays

// @f4 0x1403a9200  shared/tesforms/world/TESLand.cpp:144
namespace ns_UpdateGrassVisibility {
// Same code as 0x1414d8440 (matched). Original name unknown.

void TESObjectCELL_ShowGrass(void* apThis);

void UpdateGrassVisibility(void* apCell)
{
	if (apCell)
		TESObjectCELL_ShowGrass(apCell);
}
}   // namespace ns_UpdateGrassVisibility

// @f4 0x1403a93a0  shared/tesforms/world/TESLand.cpp:5431
namespace ns_TESLand_lambda_b263f41a_operator_call {
// src: reasoned name for the four color channels selected for each line
struct LineColor
{
    float red;
    float green;
    float blue;
    float alpha;
};

// src: PC_PDB_2019 0x1403a93a0
struct lambda_b263f41a68e6cbde357721d9bf9f9d52
{
    // src: reasoned names from the captured line geometry and colors
    NiPoint3*& linePositions;
    const __m128& position;
    const __m128& origin;
    const unsigned int& raisedLineStart;
    const bool& alternateColors;
    const float& alternateHeight;
    const float& defaultHeight;
    LineColor*& lineColors;
    const LineColor& oddColor;
    const LineColor& evenColor;
    const LineColor& defaultColor;

    void operator()(unsigned int auiLineIdx) const;
};

void lambda_b263f41a68e6cbde357721d9bf9f9d52::operator()(unsigned int auiLineIdx) const
{
    const __m128 point = _mm_load_ps(position.m128_f32);
    const __m128 basePoint = _mm_load_ps(origin.m128_f32);
    const __m128 relativePosition = _mm_sub_ps(point, basePoint);
    NiPoint3& linePosition = linePositions[auiLineIdx];
    const float y = _mm_cvtss_f32(_mm_shuffle_ps(relativePosition, relativePosition, _MM_SHUFFLE(1, 1, 1, 1)));
    linePosition.x = _mm_cvtss_f32(relativePosition);
    const float z = _mm_cvtss_f32(_mm_shuffle_ps(relativePosition, relativePosition, _MM_SHUFFLE(2, 2, 2, 2)));
    linePosition.y = y;
    linePosition.z = z;
    if (auiLineIdx >= raisedLineStart) {
        linePosition.z = (alternateColors ? alternateHeight : defaultHeight) + z;
    }

    if (alternateColors) {
        if (auiLineIdx & 1) {
            lineColors[auiLineIdx] = oddColor;
        } else {
            lineColors[auiLineIdx] = evenColor;
        }
    } else {
        lineColors[auiLineIdx] = defaultColor;
    }
}
}   // namespace ns_TESLand_lambda_b263f41a_operator_call

// @f4 0x1403a9460  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESLand_lambda_a0a545db_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1403a9470  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLand_lambda_a0a545db_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLand_lambda_a0a545db_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLand_lambda_a0a545db_operator_call

// @f4 0x1403a94f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLand_lambda_11ed22cd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLand_lambda_11ed22cd_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLand_lambda_11ed22cd_operator_call

// @f4 0x1403a9580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLand_lambda_baca713c_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESLand_lambda_baca713c_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESLand_lambda_baca713c_operator_call

// @f4 0x1403a95d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLand_lambda_baca713c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLand_lambda_baca713c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESLand_lambda_baca713c_helper_func_cdecl

// @f4 0x1403a9650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLand_lambda_9c53c1ee_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESLand_lambda_9c53c1ee_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESLand_lambda_9c53c1ee_operator_call

// @f4 0x1403a9670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLand_lambda_9c53c1ee_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESLand_lambda_9c53c1ee_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESLand_lambda_9c53c1ee_helper_func_cdecl

// @f4 0x1403a9740  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSTextureSet_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_BGSTextureSet_BSScrapArrayAllocator(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_BGSTextureSet_BSScrapArrayAllocator

// @f4 0x1403a97f0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_TESGrass_BSScrapArrayAllocator {
class ScrapHeap;

struct BSScrapArrayOfPointers {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers::AddUnique(void* const& arValue)
{
    uint32_t index = Find(arValue);
    if (index == 0xFFFFFFFF) {
        index = Push(arValue);
    }
    return index;
}
}   // namespace ns_AddUnique_TESGrass_BSScrapArrayAllocator

// @f4 0x1403a9900  bscore/bstarrayalg.h:197
int32_t Find_BGSTextureSet_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x1403a9950  bscore/bstarrayalg.h:220
namespace ns_Find_BGSTextureSet_BSScrapArrayAllocator_BGSTextureSet {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_BGSTextureSet_BSScrapArrayAllocator_BGSTextureSet(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BGSTextureSet_BSScrapArrayAllocator_BGSTextureSet

// @f4 0x1403a99a0  bscore/bstarrayalg.h:197
int32_t Find_TESGrass(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x1403a99f0  bscore/bstarrayalg.h:220
namespace ns_Find_TESGrass_BSScrapArrayAllocator_TESGrass {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_TESGrass_BSScrapArrayAllocator_TESGrass(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_TESGrass_BSScrapArrayAllocator_TESGrass

// @f4 0x1403a9a40  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hknpBSMaterial {
// The element's virtual table; slot 0 clears it.  src: reasoned name
struct VTable {
    void (*m_pMethod0)(void* self, int a2);   // +0x00
};

// A 0x18-byte element.  src: reasoned name
struct hknpBSMaterial {
    VTable* m_pVTable;   // +0x00
    uint8_t m_pad008[0x10];
};

// Clears the elements from the last down to the first.  src: reasoned name
void hkArrayUtil_destruct_hknpBSMaterial(hknpBSMaterial* t, int n)
{
    for (int i = n - 1; i >= 0; i--)
        t[i].m_pVTable->m_pMethod0(&t[i], 0);
}
}   // namespace ns_hkArrayUtil_destruct_hknpBSMaterial

// @f4 0x1403a9aa0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BGSTextureSet_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BGSTextureSet_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BGSTextureSet_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BGSTextureSet_ctor

// @f4 0x1403a9ad0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_TESGrass_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESGrass_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESGrass_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESGrass_ctor

// @f4 0x1403a9b00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BGSTextureSet_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BGSTextureSet_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_ctor

// @f4 0x1403a9b30  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_TESGrass_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_TESGrass_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_ctor

// @f4 0x1403a9b60  bscore/BSTArray.inl:43
namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_ctor

// @f4 0x1403a9ba0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESObjectLAND_75_ctor {
class TESObjectLAND;


// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectLAND, 75>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(75, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectLAND_75_ctor

// @f4 0x1403a9cc0
namespace ns_BSScrapArray_BGSTextureSet_dtor {
struct BGSTextureSet;  // BGSTextureSet
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSTextureSet*, BSScrapArrayAllocator>
struct BGSTextureSetPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSTextureSet_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSTextureSetPtrArrayScrap::BSScrapArray_BGSTextureSet_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSTextureSet_dtor

// @f4 0x1403a9cf0
namespace ns_BSScrapArray_TESGrass_dtor {
struct TESGrass;  // TESGrass
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESGrass*, BSScrapArrayAllocator>
struct TESGrassPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESGrass_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESGrassPtrArrayScrap::BSScrapArray_TESGrass_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESGrass_dtor

// @f4 0x1403a9d20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BGSTextureSet_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BGSTextureSet_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_dtor

// @f4 0x1403a9d50  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESGrass_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESGrass_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_dtor

// @f4 0x1403a9d80  bscore/BSTArray.inl:155
namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_dtor {
void BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_dtor

// @f4 0x1403a9db0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESObjectLAND_75_dtor {
class TESObjectLAND;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory()
{
    UnregisterFormFactory(75);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectLAND_75_dtor

// @f4 0x1403a9e20  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_dtor {

// A dynamic array of Element: block pointer at +0x0, element count at +0x8, and a capacity
// word at +0xC whose two high bits are flags (0x80000000 marks the array as holding no block).
struct Container {
    hknpBSMaterial* elements; // +0x00
    int size;          // +0x08
    int capacity;      // +0x0C
};

// The global memory manager, laid out as the game stores it until the shared headers define
// its class: the first field points to the dispatch table, whose fifth entry releases a block.
struct MemManager;
struct MemManagerVtbl {
    void (*slot0)(MemManager*);
    void (*slot1)(MemManager*);
    void (*slot2)(MemManager*);
    void (*slot3)(MemManager*);
    void (*Free)(MemManager* self, void* block, unsigned int byteSize); // vtable +0x20
};
struct MemManager {
    MemManagerVtbl* vfptr;
};
extern MemManager hkContainerHeapAllocator_s_alloc;

// Runs each element's destructor from the last one down to the first, releases the element
// block when the capacity word says one was allocated, and resets the array to empty.
void hkArray_hknpBSMaterial_hkContainerHeapAllocator_dtor(Container* self) {
    hknpBSMaterial* elements = self->elements;
    for (int i = self->size - 1; i >= 0; i--) {
        elements[i].~hknpBSMaterial();
    }
    int capacity = self->capacity;
    self->size = 0;
    if (capacity >= 0) {
        hkContainerHeapAllocator_s_alloc.vfptr->Free(&hkContainerHeapAllocator_s_alloc, self->elements, (capacity & 0x3FFFFFFF) * 24);
    }
    self->elements = 0;
    self->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_dtor

// @f4 0x1403a9fa0  Havok/physics/custom/collide/shape/material/hknpBSMaterial.h:35
namespace ns_hknpBSMaterialProperties_operator_new_TESLand {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSMaterialProperties_operator_new_TESLand(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpBSMaterialProperties_operator_new_TESLand

// @f4 0x1403a9fe0  Havok/physics/custom/collide/shape/material/hknpBSMaterial.h:35
namespace ns_hknpBSMaterialProperties_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpBSMaterialProperties_operator_delete(uint64_t a2);
};

void Cls::hknpBSMaterialProperties_operator_delete(uint64_t nbytes)
{
    uint16_t w = f0a;
    uint64_t idx = nbytes;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* tgt = *(hkMemoryAllocator**)((char*)tls + 0x58);
    tgt->blockFree(this, (uint32_t)idx);
}
}   // namespace ns_hknpBSMaterialProperties_operator_delete

// @f4 0x1403aa0d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectLAND_75_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectLAND;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectLAND, 75>* ConcreteFormFactory_TESObjectLAND_75_scalar_deleting_dtor(ConcreteFormFactory<TESObjectLAND, 75>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectLAND_75_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403aa140
namespace ns_hkRefPtr_hknpShape_scalar_deleting_dtor {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
LocalHkRefPtr& LocalHkRefPtr::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hknpShape_scalar_deleting_dtor

// @f4 0x1403aa1b0
namespace ns_TESObjectLAND_LoadedLandData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectLAND_LoadedLandData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectLAND_LoadedLandData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectLAND_LoadedLandData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectLAND_LoadedLandData_scalar_deleting_dtor

// @f4 0x1403aa210
namespace ns_TESChildCell_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESChildCell_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESChildCell_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESChildCell_vftable;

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
}   // namespace ns_TESChildCell_scalar_deleting_dtor

// @f4 0x1403aa260
namespace ns_TESObjectLAND_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectLAND_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectLAND_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectLAND_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectLAND_scalar_deleting_dtor

// @f4 0x1403aa2c0
namespace ns_hknpBSMaterialProperties_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


extern void hknpBSMaterialProperties_dtor(hkReferencedObject* self);

void* hknpBSMaterialProperties_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hknpBSMaterialProperties_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hknpBSMaterialProperties_scalar_deleting_dtor

// @f4 0x1403aa340  bscore/BSTArray.inl:602
namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_Add_TESLand {
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    uint64_t* data;
    uint32_t capacity;
};
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
};
static inline uint32_t doAdd(ScrapArray* self, uint32_t cap, uint32_t itemSize) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    return self->AddUninitialized(functor, cap, itemSize);
}
uint32_t ScrapArrayPushBack(ScrapArray* self, uint64_t* amValue) {
    uint32_t index = doAdd(self, self->capacity, 8);
    uint64_t* dest = self->data + index;
    if (dest) *dest = *amValue;
    return index;
}
}   // namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_Add_TESLand

// @f4 0x1403aa3a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_Add_TESLand_2 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_BGSTextureSet_BSScrapArrayAllocator_Add(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_Add_TESLand_2

// @f4 0x1403aa400  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_TESGrass_BSScrapArrayAllocator_Add(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_Add

// @f4 0x1403aa460  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_AddUninitialized {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_BGSTextureSet_BSScrapArrayAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BGSTextureSet_BSScrapArrayAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1403aa4a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_AddUninitialized {
struct TESGrass;  // TESGrass
class ScrapHeap;

// BSTArray<TESGrass*, BSScrapArrayAllocator>
struct TESGrassPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESGrassPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESGrass*));
}
}   // namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1403aa4e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSTextureSet_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BGSTextureSet_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSTextureSet_BSScrapArrayAllocator_Clear

// @f4 0x1403aa510  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESGrass_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESGrass_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESGrass_BSScrapArrayAllocator_Clear

// @f4 0x1403aa540  bscore/BSTArray.inl:1188
namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear {


// An array of counted Havok pointers.
struct HavokPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear(bool deallocate) throw();
};

// Lets go of every object in the array and empties it, giving the memory back when asked to.
void HavokPointerArray::BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear(bool abFreeMemory) throw()
{
    if (data) {
        hkRefPtr<hkReferencedObject>* items = static_cast<hkRefPtr<hkReferencedObject>*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i] = hkRefPtr<hkReferencedObject>();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Clear

// @f4 0x1403aa5f0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESObjectLAND_75_Create {
struct TESObjectLAND;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
TESObjectLAND* TESObjectLAND_ctor(void* storage);

struct LandFormFactory
{
    TESObjectLAND* ConcreteFormFactory_TESObjectLAND_75_Create();
};

TESObjectLAND* LandFormFactory::ConcreteFormFactory_TESObjectLAND_75_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x48, 0, false);
    return storage ? TESObjectLAND_ctor(storage) : 0;
}
}   // namespace ns_ConcreteFormFactory_TESObjectLAND_75_Create

// @f4 0x1403aa660  bscore/BSTArray.inl:1452

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences(hkRefPtrArray* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}

// @f4 0x1403aa760  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESObjectLAND_75_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectLAND factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectLANDFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x4b);
}
}   // namespace ns_ConcreteFormFactory_TESObjectLAND_75_GetFormID

// @f4 0x1403aa770  shared/formcomponents/TESForm.h:215
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectLAND_75_GetFormName(UnkObject* self) {
    return self->unk08;
}

// @f4 0x1403aa780  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_TESGrass_GetItem(void* self) { return self; }

// @f4 0x1403aa790  shared/tesforms/world/TESObjectCELL.h:1290
extern "C" void* TESObjectCELL_Get3D(void* self);

struct Mid {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Top {
    uint8_t unk00[0x128];
    void* unk128;
    uint8_t unk130[2];
    uint16_t unk132;
};

extern "C" void* TESObjectCELL_GetLandNode(void* self, uint32_t index)
{
    Top* p = static_cast<Top*>(TESObjectCELL_Get3D(self));
    if (p != nullptr && static_cast<uint16_t>(2) < p->unk132) {
        Mid* m = static_cast<Mid*>(p->unk128);
        void* q = m->unk10;
        if (q != nullptr) {
            void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(q) + 0x128);
            return table[index];
        }
    }
    return nullptr;
}

// @f4 0x1403aa810  shared/tesforms/world/TESLand.h:432
namespace ns_TESObjectLAND_GetSaveParentCell {
class TESObjectCELL;

// The child-cell interface is a secondary base of the land record.

class TESObjectLAND
{
public:
    TESObjectCELL* TESObjectLAND_GetSaveParentCell() const;

private:
    const void* childCellVtable;
    uint32_t landFlags;
    TESObjectCELL* parentCell;
};

TESObjectCELL* TESObjectLAND::TESObjectLAND_GetSaveParentCell() const
{
    return parentCell;
}
}   // namespace ns_TESObjectLAND_GetSaveParentCell

// @f4 0x1403aa820  shared/tesforms/world/TESLandTexture.h:85
namespace ns_TESLandTexture_GetTextureSet {
class BGSTextureSet;
struct TESLandTexture {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    BGSTextureSet* pTextureSet;
    BGSTextureSet* GetTextureSet();
};

BGSTextureSet* TESLandTexture::GetTextureSet() {
    return pTextureSet;
}
}   // namespace ns_TESLandTexture_GetTextureSet

// @f4 0x1403aa830  shared/tesforms/objects/TESGrass.h:171
namespace ns_TESGrass_GetWaveOffsetRange {
extern float TESGrass_fWaveOffsetRange_uValue_str;

float TESGrass_GetWaveOffsetRange()
{
    return TESGrass_fWaveOffsetRange_uValue_str;
}
}   // namespace ns_TESGrass_GetWaveOffsetRange

// @f4 0x1403aa840  shared/distantterrain/BGSTerrainNode.h:147
namespace ns_BGSTerrainNode_GetX {
struct BGSTerrainNode {
    uint64_t pManager;
    uint64_t ChunkHandle;
    uint64_t BlockHandle;
    uint64_t TreeHandle;
    uint64_t MapChunkHandle;
    uint64_t MapBlockHandle;
    uint64_t pChildren;
    uint64_t pParent;
    uint64_t unk40;
    uint16_t sBaseCellX;
    unsigned int GetX();
};

unsigned int BGSTerrainNode::GetX() {
    return sBaseCellX;
}
}   // namespace ns_BGSTerrainNode_GetX

// @f4 0x1403aa850  shared/distantterrain/BGSTerrainNode.h:148
namespace ns_BGSTerrainNode_GetY {
struct BGSTerrainNode {
    uint64_t pManager;
    uint64_t ChunkHandle;
    uint64_t BlockHandle;
    uint64_t TreeHandle;
    uint64_t MapChunkHandle;
    uint64_t MapBlockHandle;
    uint64_t pChildren;
    uint64_t pParent;
    uint64_t unk40;
    uint16_t sBaseCellX;
    uint16_t sBaseCellY;
    unsigned int GetY();
};

unsigned int BGSTerrainNode::GetY() {
    return sBaseCellY;
}
}   // namespace ns_BGSTerrainNode_GetY

// @f4 0x1403aa860  shared/tesforms/world/TESObjectCELL.h:855
namespace ns_TESObjectCELL_HasReferences {
// TESObjectCELL_HasReferences: whether the 32-bit value at +0x80 is not zero.
// src: reasoned (name unknown)
struct TESObjectCELL {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t GrassCreateLock;  // 30
    uint64_t GrassTaskLock;  // 38
    uint64_t unk40;  // 40
    uint64_t spExtraList;  // 48
    uint64_t pCellData;  // 50
    uint64_t pCellLand;  // 58
    uint64_t unk60;  // 60
    uint64_t pNavMeshes;  // 68
    uint64_t ReferencesA_pBuffer;  // 70
    uint64_t unk78;  // 78
    uint32_t ReferencesA_iSize;  // 80

    bool TESObjectCELL_HasReferences();
};

bool TESObjectCELL::TESObjectCELL_HasReferences()
{
    return ReferencesA_iSize != 0;
}
}   // namespace ns_TESObjectCELL_HasReferences

// @f4 0x1403aa870  bscore/BSSimpleList.inl:46

extern "C" bool BSSimpleList_TESGrass_IsEmpty(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}

// @f4 0x1403aa890  shared/tesforms/world/TESObjectCELL.h:1327
namespace ns_TESObjectCELL_IsNodeCulled {
extern uint32_t TESObjectCELL_iNodeCullFlags; // a global flag word

// Reasoned: tests one bit of the global flag word.
bool TESObjectCELL_IsNodeCulled(uint32_t aiNode)
{
    return ((TESObjectCELL_iNodeCullFlags & (1 << aiNode)) != 0) ? true : false;
}
}   // namespace ns_TESObjectCELL_IsNodeCulled

// @f4 0x1403aa8a0  bsmain/BSMultiBoundAABB.h:57
namespace ns_BSMultiBoundAABB_QCenter {
struct BSMultiBoundAABB {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
    void* QCenter();
};

void* BSMultiBoundAABB::QCenter() {
    return &unk20;
}
}   // namespace ns_BSMultiBoundAABB_QCenter

// @f4 0x1403aa8b0  bsmain/BSMultiBoundAABB.h:60
namespace ns_BSMultiBoundAABB_QHalfExtents {
struct BSMultiBoundAABB {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    void* QHalfExtents();
};

void* BSMultiBoundAABB::QHalfExtents() {
    return &unk30;
}
}   // namespace ns_BSMultiBoundAABB_QHalfExtents

// @f4 0x1403aa8c0  gamebryo/corelibs/nimain/nismartpointer.h:82
class SharedReferencedObject {
public:
  virtual ~SharedReferencedObject();
};
// src: reasoned — releases an intrusive reference and deletes the last owner.
void ReleaseSharedObjectReference(void *context,
                                  SharedReferencedObject *object) {
  (void)context;
  if (object && _InterlockedDecrement(reinterpret_cast<long *>(
                    reinterpret_cast<uint8_t *>(object) + 0x30)) == 0) {
    delete object;
  }
}

// @f4 0x1403aa8e0  gamebryo/corelibs/nimain/nismartpointer.h:82
// NiPointer_NiAlphaProperty_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiAlphaProperty {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiAlphaProperty_Release(NiAlphaProperty* a_object);
};

void Object::NiPointer_NiAlphaProperty_Release(NiAlphaProperty* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->DeleteThis();
    }
}

// @f4 0x1403aa900  gamebryo/corelibs/nimain/NiBound.inl:58
namespace ns_NiBound_SetCenterAndRadius {
struct NiPoint3;
struct NiBound;

struct NiPoint3
{
	unsigned int u0;
	unsigned int u4;
	unsigned int z;
};

struct NiBound
{
	unsigned int u0;
	unsigned int u4;
	unsigned int m_kCenter_z;
	float m_fRadius;
    void SetCenterAndRadius(const NiPoint3& apArg1, float afArg2);
};

void NiBound::SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
{
	u0 = kCenter.u0;
	u4 = kCenter.u4;
	unsigned int v0 = kCenter.z;
	m_kCenter_z = v0;
	m_fRadius = fRadius;
}
}   // namespace ns_NiBound_SetCenterAndRadius

// @f4 0x1403aa920  gamebryo/corelibs/nimain/BSGeometry.h:135
namespace ns_BSGeometry_SetProperty {
// A reference-counted object that frees itself.  src: reasoned name
struct NiShadeProperty {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x138.  src: reasoned name
struct BSGeometry {
    char unknown000[0x138];
    NiShadeProperty* object;

    void BSGeometry_SetProperty(NiShadeProperty* other);
};

// Takes a reference to the new object and releases the old one.
void BSGeometry::BSGeometry_SetProperty(NiShadeProperty* apProp)
{
    NiShadeProperty* old = object;
    if (old != apProp) {
        if (apProp)
            _InterlockedIncrement(&apProp->refCount);
        object = apProp;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSGeometry_SetProperty

// @f4 0x1403aa960  shared/tesforms/world/TESLandTexture.h:87
class BGSTextureSet;

void TESLandTexture::SetTextureSet(BGSTextureSet* value) {
    pTextureSet = value;
}

// @f4 0x1403aa970  gamebryo/corelibs/nimain/NiPoint2.inl:143
struct Vector2
{
    float x;
    float y;
};

float NiPoint2_SqrLength(const Vector2* vector)
{
    return vector->x * vector->x + vector->y * vector->y;
}

// @f4 0x1403aa990  WindowsKits/8.0/include/um/directxpackedvector.inl:103
// Converts a 32-bit float to a 16-bit half-precision value.
uint16_t DirectX_PackedVector_XMConvertFloatToHalf(float Value)
{
    union {
        float f;
        uint32_t i;
    } u;
    u.f = Value;
    uint32_t IValue = u.i;

    uint32_t Sign = (IValue & 0x80000000U) >> 16U;
    IValue &= 0x7FFFFFFFU;

    uint32_t Result;
    if (IValue > 0x47FFEFFFU) {
        Result = 0x7FFFU;
    } else {
        if (IValue < 0x38800000U) {
            uint32_t Shift = 113U - (IValue >> 23U);
            IValue = (0x800000U | (IValue & 0x7FFFFFU)) >> Shift;
        } else {
            IValue += 0xC8000000U;
        }
        Result = ((IValue + 0x0FFFU + ((IValue >> 13U) & 1U)) >> 13U) & 0x7FFFU;
    }
    return (uint16_t)(Result | Sign);
}

// @f4 0x1403aaa10  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpBSMaterial_clearAndDeallocate {


struct Array
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hknpBSMaterial* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayBase_hknpBSMaterial_clearAndDeallocate(Array* self, hkMemoryAllocator* alloc)
{
    hknpBSMaterial* base = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i)
        base[i].~hknpBSMaterial();
    self->m_size = 0;
    if ((self->m_capacityAndFlags & Array::DONT_DEALLOCATE_FLAG) == 0)
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & Array::CAPACITY_MASK) * sizeof(hknpBSMaterial));
    self->m_data = 0;
    self->m_capacityAndFlags = Array::DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_clearAndDeallocate

// @f4 0x1403aaac0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpBSMaterial_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;


namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x1403aaac0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1403aaac0
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template void hkArrayBase<hknpBSMaterial>::clear();
}   // namespace ns_hkArrayBase_hknpBSMaterial_clear

// @f4 0x1403aab30  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_clearAndDeallocate {
// clearAndDeallocate: empties a Havok array of 24-byte objects with a virtual destructor and frees its buffer (the SDK's
// hkArray::clearAndDeallocate): each element is destroyed from the last to the first, the size becomes 0, the buffer
// goes back to the container heap allocator (hkContainerHeapAllocator_s_alloc) unless the array does not own it, and the array is left
// without storage. Written after the Havok 2014.1.0 SDK headers (hkArray.h/.inl, hkArrayUtil.h/.inl,
// hkMemoryAllocator.h, hkContainerAllocators.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private
// stand-ins of those classes until include/ has them. The element type is a private stand-in.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the container heap allocator (hkContainerHeapAllocator::s_alloc)

// src: Havok 2014.1.0 SDK, Common/Base/Container/hkContainerAllocators.h
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    __forceinline void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            int numBytes = getCapacity() * sizeof(T);
            alloc.bufFree(m_data, numBytes);
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    // The SDK's clearAndDeallocate.
    void clearAndDeallocate() { hkArrayBase<T>::_clearAndDeallocate(AllocatorType().get(this)); }
};

class hknpBSMaterial
{
public:
    virtual ~hknpBSMaterial();

    uint8_t unknown008[0x10];
};

template void hkArray<hknpBSMaterial>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1429cb5b0  shared/tesforms/world/TESLand.cpp:546
namespace ns_init_TESObjectLAND_sDefaultLandDiffuseTexture {
// dynamic initializer for 'TESObjectLAND::sDefaultLandDiffuseTexture'  // src: PDB 1.10.155

extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_INISettingCollection_pCollection;                // INISettingCollection instance
extern unsigned char TESObjectLAND_sDefaultLandDiffuseTexture[];                 // sDefaultLandDiffuseTexture setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_INISettingCollection_InitCollection();                    // initialize the INI settings collection
__int64 atexit_atonexit(__int64);          // register an atexit callback
void atexit_TESObjectLAND_sDefaultLandDiffuseTexture();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_TESObjectLAND_sDefaultLandDiffuseTexture()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_INISettingCollection_InitCollection();

    void* collection = (void*)SettingT_INISettingCollection_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, TESObjectLAND_sDefaultLandDiffuseTexture);

    etMemContextS = savedGuard;

    return atexit_atonexit((__int64)atexit_TESObjectLAND_sDefaultLandDiffuseTexture);
}
}   // namespace ns_init_TESObjectLAND_sDefaultLandDiffuseTexture

// @f4 0x1429cb610  shared/tesforms/world/TESLand.cpp:547
namespace ns_init_TESObjectLAND_sDefaultLandNormalTexture {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESObjectLAND_sDefaultLandNormalTexture;   // INISetting "sDefaultLandNormalTexture:Landscape"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESObjectLAND_sDefaultLandNormalTexture();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sDefaultLandNormalTexture:Landscape": registers it with the INISettingCollection.
// src: STRING "sDefaultLandNormalTexture:Landscape" (the key of the setting at TESObjectLAND_sDefaultLandNormalTexture)
void InitINISetting_sDefaultLandNormalTexture_Landscape()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESObjectLAND_sDefaultLandNormalTexture);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESObjectLAND_sDefaultLandNormalTexture);
}
}   // namespace ns_init_TESObjectLAND_sDefaultLandNormalTexture

// @f4 0x1429cb670  shared/tesforms/world/TESLand.cpp:548
namespace ns_init_TESObjectLAND_sDefaultLandSpecularTexture {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESObjectLAND_sDefaultLandSpecularTexture;   // INISetting "sDefaultLandSpecularTexture:Landscape"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESObjectLAND_sDefaultLandSpecularTexture();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sDefaultLandSpecularTexture:Landscape": registers it with the INISettingCollection.
// src: STRING "sDefaultLandSpecularTexture:Landscape" (the key of the setting at TESObjectLAND_sDefaultLandSpecularTexture)
void InitINISetting_sDefaultLandSpecularTexture_Landscape()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESObjectLAND_sDefaultLandSpecularTexture);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESObjectLAND_sDefaultLandSpecularTexture);
}
}   // namespace ns_init_TESObjectLAND_sDefaultLandSpecularTexture

// @f4 0x1429cb6d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESLand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESLand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESLand, 0);
}

// @f4 0x1429cb6e0  shared/tesforms/world/TESLand.cpp:5763
extern int LoadedLandDataCacheLock_uiLockCount;

void init_LoadedLandDataCacheLock()
{
    LoadedLandDataCacheLock_uiLockCount = 0;
}

// @f4 0x1429cb810  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESLand {
extern float fHk2BSScaleSC_TESLand;
extern float fBS2HkScaleSC_TESLand;

float init_bhkConvert_fBS2HkScaleSC_TESLand()
{
    fBS2HkScaleSC_TESLand = 1.0f / fHk2BSScaleSC_TESLand;
    return 1.0f / fHk2BSScaleSC_TESLand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESLand

// @f4 0x1429cbe20  shared/tesforms/world/TESLand.cpp:123
namespace ns_init_sLandFactory {
extern unsigned char sLandFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sLandFactory();

void init_sLandFactory()
{
    IFormFactory_RegisterFormFactory(0x4b, sLandFactory);
    atexit_atonexit(atexit_sLandFactory);
}
}   // namespace ns_init_sLandFactory

// @f4 0x1429cbe50  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESLand {
extern "C" float fBS2HkScaleSC_TESLand;
extern "C" float vBS2HkScaleSC_TESLand;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESLand;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESLand;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESLand()
{
    float v = fBS2HkScaleSC_TESLand;
    vBS2HkScaleSC_TESLand = v;
    vBS2HkScaleSC_m128_f32_1_TESLand = v;
    vBS2HkScaleSC_m128_f32_2_TESLand = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESLand

// @f4 0x1429cbe80  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESLand {
extern "C" float fHk2BSScaleSC_TESLand;
extern "C" float vHk2BSScaleSC_TESLand;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESLand;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESLand;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESLand()
{
    float v = fHk2BSScaleSC_TESLand;
    vHk2BSScaleSC_TESLand = v;
    vHk2BSScaleSC_m128_f32_1_TESLand = v;
    vHk2BSScaleSC_m128_f32_2_TESLand = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESLand

// @f4 0x142b689e0
namespace ns_atexit_TESObjectLAND_sDefaultLandDiffuseTexture {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sDefaultLandDiffuseTexture:Landscape".
extern SettingT<INISettingCollection> TESObjectLAND_sDefaultLandDiffuseTexture;

// Exit-time destructor of the INI setting "sDefaultLandDiffuseTexture:Landscape".  src: STRING "sDefaultLandDiffuseTexture:Landscape" (the setting's key)
void DestroyINISetting_sDefaultLandDiffuseTexture_Landscape()
{
    TESObjectLAND_sDefaultLandDiffuseTexture.~SettingT();
}
}   // namespace ns_atexit_TESObjectLAND_sDefaultLandDiffuseTexture

// @f4 0x142b68a20
namespace ns_atexit_TESObjectLAND_sDefaultLandNormalTexture {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sDefaultLandNormalTexture:Landscape".
extern SettingT<INISettingCollection> TESObjectLAND_sDefaultLandNormalTexture;

// Exit-time destructor of the INI setting "sDefaultLandNormalTexture:Landscape".  src: STRING "sDefaultLandNormalTexture:Landscape" (the setting's key)
void DestroyINISetting_sDefaultLandNormalTexture_Landscape()
{
    TESObjectLAND_sDefaultLandNormalTexture.~SettingT();
}
}   // namespace ns_atexit_TESObjectLAND_sDefaultLandNormalTexture

// @f4 0x142b68a60
namespace ns_atexit_TESObjectLAND_sDefaultLandSpecularTexture {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sDefaultLandSpecularTexture:Landscape".
extern SettingT<INISettingCollection> TESObjectLAND_sDefaultLandSpecularTexture;

// Exit-time destructor of the INI setting "sDefaultLandSpecularTexture:Landscape".  src: STRING "sDefaultLandSpecularTexture:Landscape" (the setting's key)
void DestroyINISetting_sDefaultLandSpecularTexture_Landscape()
{
    TESObjectLAND_sDefaultLandSpecularTexture.~SettingT();
}
}   // namespace ns_atexit_TESObjectLAND_sDefaultLandSpecularTexture
