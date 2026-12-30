// Functions of game/savegame/BGSSaveLoadGame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "NiPoint3A.h"
#include "types/FORM_ENUM_STRING.h"
#include "types/BGSSaveLoadFile.h"
#include "types/BGSSaveLoadFormIDMap.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/FORM.h"
#include "types/FORM_GROUP.h"
#include "types/TBO_InstanceData.h"
#include "types/TESObjectCELL.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x140cddf70  game/savegame/BGSSaveLoadGame.cpp:1757
namespace ns_BGSSaveLoadGame_ClearForm {
void SaveGameWarning(const char* apFormat, ...);
extern const char str_FORMS_Form_08X_with_form_type_i_s_was_re[];   // "FORMS: Form %08X with form type %i %s was re-numbered by BGSSaveLoadGame::ClearForm()"
extern const char str_empty[];   // ""

extern FORM_ENUM_STRING formEnumString_0_pFormString[];   // TESForm::FormEnumString

class TESForm {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void VUnk053();
    virtual void VUnk054();
    virtual void VUnk055();
    virtual void VUnk056();
    virtual void VUnk057();
    virtual void VUnk058();
    virtual void VUnk059();
    virtual void VUnk060();
    virtual void VUnk061();
    virtual void VUnk062();
    virtual void VUnk063();
    virtual void VUnk064();
    virtual void SetFormID(uint32_t auiID, bool abUpdateFile);

    uint8_t GetFormType() const { return cFormType; }
    uint32_t GetFormID() const { return iFormID; }
    static const char* GetFormTypeString(int aeType) { return aeType < 0x9f ? formEnumString_0_pFormString[aeType].pFormString : str_empty; }
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;    // 14
    uint16_t sInGameFormFlags;
    uint8_t cFormType;   // 1a
};

class TESDataHandler {
public:
    uint32_t GetNextID();
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

class BGSSaveLoadGame {
public:
    void ClearForm(TESForm* apForm);
    void DeleteForm(TESForm* apForm);
};

// src: PC_PDB_2019 0x140cddf70
void BGSSaveLoadGame::ClearForm(TESForm* apForm) {
    if (!apForm)
        return;
    const int eType = apForm->GetFormType();
    switch (eType) {
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 125:
        DeleteForm(apForm);
        break;
    case 9:
    case 22:
    case 23:
    case 45:
    case 63:
    case 75:
    case 76:
    case 82:
        apForm->SetFormID(BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetNextID(), true);
        break;
    default:
        SaveGameWarning(str_FORMS_Form_08X_with_form_type_i_s_was_re, apForm->GetFormID(), eType, TESForm::GetFormTypeString(eType));
        apForm->SetFormID(BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetNextID(), true);
        break;
    }
}
}   // namespace ns_BGSSaveLoadGame_ClearForm

// @f4 0x140cdfab0  game/savegame/BGSSaveLoadGame.cpp:1257
namespace ns_BGSSaveLoadGame_CheckInitialData {
enum ENUM_FORM_ID { FORM_ID_WRLD = 0x4a };
enum INITIAL_DATA_TYPE { INITIAL_DATA_CREATED = 5, INITIAL_DATA_MOVED = 6 };

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;
    float y;
    float z;
};

extern "C" float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;

class BGSChangeFlags {
public:
    BGSChangeFlags(unsigned int auiFlags) : iFlags(auiFlags) {}
    static BGSChangeFlags GetUnrevertibleChanges(BGSChangeFlags aOldFlags, BGSChangeFlags aNewFlags, unsigned int auiFormType, bool abReference);
    bool IsSet(unsigned int auiBit) const { return (iFlags >> auiBit) & 1; }

    unsigned int iFlags;
};

class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR;

class TESForm {
public:
    virtual void VirtualSlots00();
    virtual void VirtualSlots01();
    virtual void VirtualSlots02();
    virtual void VirtualSlots03();
    virtual void VirtualSlots04();
    virtual void VirtualSlots05();
    virtual void VirtualSlots06();
    virtual void VirtualSlots07();
    virtual void VirtualSlots08();
    virtual void VirtualSlots09();
    virtual void VirtualSlots10();
    virtual void VirtualSlots11();
    virtual void VirtualSlots12();
    virtual void VirtualSlots13();
    virtual void VirtualSlots14();
    virtual void VirtualSlots15();
    virtual void VirtualSlots16();
    virtual void VirtualSlots17();
    virtual void VirtualSlots18();
    virtual void VirtualSlots19();
    virtual void VirtualSlots20();
    virtual void VirtualSlots21();
    virtual void VirtualSlots22();
    virtual void VirtualSlots23();
    virtual void VirtualSlots24();
    virtual void VirtualSlots25();
    virtual void VirtualSlots26();
    virtual void VirtualSlots27();
    virtual void VirtualSlots28();
    virtual void VirtualSlots29();
    virtual void VirtualSlots30();
    virtual void VirtualSlots31();
    virtual void VirtualSlots32();
    virtual void VirtualSlots33();
    virtual void VirtualSlots34();
    virtual void VirtualSlots35();
    virtual void VirtualSlots36();
    virtual void VirtualSlots37();
    virtual void VirtualSlots38();
    virtual void VirtualSlots39();
    virtual void VirtualSlots40();
    virtual void VirtualSlots41();
    virtual void VirtualSlots42();
    virtual void VirtualSlots43();
    virtual void VirtualSlots44();
    virtual void VirtualSlots45();
    virtual void VirtualSlots46();
    virtual void VirtualSlots47();
    virtual void VirtualSlots48();
    virtual void VirtualSlots49();
    virtual void VirtualSlots50();
    virtual TESObjectREFR* AsReference();
    virtual void VirtualSlots52();
    virtual void VirtualSlots53();
    virtual void VirtualSlots54();
    virtual void VirtualSlots55();
    virtual void VirtualSlots56();
    virtual void VirtualSlots57();
    virtual void VirtualSlots58();
    virtual void VirtualSlots59();
    virtual void VirtualSlots60();
    virtual void VirtualSlots61();
    virtual void VirtualSlots62();
    virtual void VirtualSlots63();
    virtual void VirtualSlots64();
    virtual void SetFormID(unsigned int auiFormID, bool abUpdateFile);

    char pad08[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    bool IsFlagSet(unsigned int auiBit) const { return (iFormFlags >> auiBit) & 1; }

    char pad18[0x2];
    unsigned char cFormType;
    char pad1b[0x5];
};

class TESObjectCELL : public TESForm {
public:
    void RemoveReference(TESObjectREFR* apRef);

    char pad20[0x20];
    unsigned char cCellFlags;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& arPoint) const;
};

class TESObjectREFR : public TESForm {
public:
    virtual void VirtualSlots66();
    virtual void VirtualSlots67();
    virtual void VirtualSlots68();
    virtual void VirtualSlots69();
    virtual void VirtualSlots70();
    virtual void VirtualSlots71();
    virtual void VirtualSlots72();
    virtual void VirtualSlots73();
    virtual void VirtualSlots74();
    virtual void VirtualSlots75();
    virtual void VirtualSlots76();
    virtual bool GetEditorLocation(NiPoint3& arLocation, NiPoint3& arAngle, TESForm*& arpSpace, TESForm* apUnused);

    static bool IsReferenceFormType(ENUM_FORM_ID aeType);
    bool GetPermanentlyPersistent() const;

    char pad20[0x98];
    TESObjectCELL* pParentCell;
};

void* ResolveExtraOrBaseReferenceData(const void* apRef);

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIncludeBuffer);
};

class TESDataHandler {
public:
    bool IsFormIDCreated(unsigned int auiFormID);
    static TESForm* CreateFormOfType(ENUM_FORM_ID aeType);
};

extern "C" TES* tes_2;
extern "C" TESObjectREFR* pPlayer_2;
extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" const char str_CELLS_Worldspace_or_Cell_08X_could_not_b[];

void SaveGameWarning(const char* apFormat, ...);

struct ReferenceInitialData {
    bool GetLocationCellAndWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld);
    bool GetOriginalLocationCellAndWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld);

    unsigned int iLocationFormID;
    unsigned int iBaseFormID;
    unsigned int uiUnk08;
    int iCellX;
    int iCellY;
    NiPoint3 Location;
    NiPoint3 Angle;
    unsigned char cFlags;
};

class BGSUnloadedFormBuffer {
public:
    BGSUnloadedFormBuffer(const BGSUnloadedFormBuffer& arRhs) : pBuffer(arRhs.pBuffer) {}
    void* pBuffer;
};


class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE GetInitialDataType(unsigned int auiFormID, ENUM_FORM_ID aeType, BGSChangeFlags aChangeFlags);
    static unsigned int LoadInitialDataStruct(const BGSUnloadedFormBuffer& arBuffer, INITIAL_DATA_TYPE aeType, void* apData);
    static unsigned int LoadInitialDataStruct(BGSSaveLoadFile* apFile, unsigned int auiSize, INITIAL_DATA_TYPE aeType, void* apData);
    static TESForm* CreateReference(unsigned int auiFormID, ReferenceInitialData* apData, TESForm* apForm);
};

class BGSSaveLoadFormInfo {
public:
    ENUM_FORM_ID GetFormType();

    unsigned char cInfo;
};

class BGSLoadFormData {
public:
    TESForm* GetForm();

    unsigned int iFormID;
    unsigned int uiDataSize;
    unsigned int uiUncompressedSize;
    TESForm* pForm;
    BGSChangeFlags iChangeFlags;
    BGSChangeFlags iOldChangeFlags;
    unsigned short usFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned char cVersion;
};


class BGSSaveLoadChangesMap {
public:
    BGSUnloadedFormBuffer GetChangeBuffer(unsigned int auiFormID) const;
};

class BGSConstructFormsInAllFilesMap {
public:
    void AddReference(TESObjectCELL* apCell, unsigned int auiFormID, unsigned int auiFlags);
    void AddReference(TESWorldSpace* apWorld, int aiX, int aiY, unsigned int auiFormID, unsigned int auiFlags);

    char pad00[0x80];
};

class BGSSaveLoadReferencesMap {
public:
    void AddReference(unsigned int auiCellFormID, unsigned int auiFormID);
    void AddReference(unsigned int auiWorldFormID, unsigned int auiFormID, const NiPoint3& arLocation);
    void AddMovedReference(unsigned int auiFormID);

    char pad00[0x98];
};

class BGSSaveLoadGame {
public:
    void ClearForm(TESForm* apForm);
    void DeleteForm(TESForm* apForm);

protected:
    unsigned int CheckInitialData(BGSSaveLoadFile* apFile, BGSLoadFormData* apLoadFormData, BGSSaveLoadFormIDMap* apOldFormIDMap);

    char pad00[0xe0];
    BGSSaveLoadReferencesMap ReferencesMap;
    char pad178[0x30];
    BGSConstructFormsInAllFilesMap ReconstructForms;
    char pad228[0x90];
    BGSSaveLoadFormIDMap FormIDMap;
    char pad320[0x30];
    BGSSaveLoadChangesMap* pChangesMap;
};

// src: PC_PDB_2019 0x140cdfab0
unsigned int BGSSaveLoadGame::CheckInitialData(BGSSaveLoadFile* apFile, BGSLoadFormData* apLoadFormData, BGSSaveLoadFormIDMap* apOldFormIDMap)
{
    unsigned int uiResult = 0;
    ENUM_FORM_ID eFormType = apLoadFormData->FormInfo.GetFormType();
    BGSChangeFlags iChangeFlags = apLoadFormData->iChangeFlags;
    BGSChangeFlags iOldChangeFlags = apLoadFormData->iOldChangeFlags;
    unsigned int iFormID = apLoadFormData->iFormID;
    TESForm* pForm = apLoadFormData->GetForm();
    if (TESObjectREFR::IsReferenceFormType(eFormType)) {
        INITIAL_DATA_TYPE eDataType = BGSSaveLoadInitialData::GetInitialDataType(iFormID, eFormType, iChangeFlags);
        if (eDataType == INITIAL_DATA_CREATED || eDataType == INITIAL_DATA_MOVED) {
            ReferenceInitialData refData;
            uiResult = BGSSaveLoadInitialData::LoadInitialDataStruct(apFile, apLoadFormData->uiUncompressedSize ? apLoadFormData->uiDataSize : 0, eDataType, &refData);
            TESObjectREFR* pRef = 0;
            if (pForm) {
                pRef = pForm->AsReference();
                if (eDataType == INITIAL_DATA_CREATED
                    && (!pRef || pRef->IsFlagSet(5) || static_cast<TESForm*>(ResolveExtraOrBaseReferenceData(pRef))->iFormID != refData.iBaseFormID)) {
                    ClearForm(pForm);
                    apLoadFormData->pForm = 0;
                    apLoadFormData->iOldChangeFlags = 0;
                    pForm = 0;
                    pRef = 0;
                }
            }
            TESObjectCELL* pcell = 0;
            TESWorldSpace* pworld = 0;
            refData.GetLocationCellAndWorld(pcell, pworld);
            bool bHasLocation = pcell || pworld;
            bool bPersistent = (refData.cFlags & 2) || apLoadFormData->iChangeFlags.IsSet(25) || (pRef && pRef->GetPermanentlyPersistent());
            if (bHasLocation && ((pcell && tes_2->IsCellLoaded(pcell, false)) || bPersistent)) {
                if (eDataType == INITIAL_DATA_CREATED) {
                    if (pForm) {
                        BGSChangeFlags iunrevertibleChanges = BGSChangeFlags::GetUnrevertibleChanges(iOldChangeFlags, iChangeFlags, eFormType, true);
                        if (iunrevertibleChanges.iFlags) {
                            DeleteForm(pForm);
                            pForm = 0;
                            apLoadFormData->iOldChangeFlags = 0;
                        }
                    }
                    TESForm* pNewForm = BGSSaveLoadInitialData::CreateReference(iFormID, &refData, pForm);
                    if (pNewForm)
                        apLoadFormData->pForm = pNewForm;
                    else
                        apLoadFormData->usFlags |= 1;
                } else if (eDataType == INITIAL_DATA_MOVED && !pForm) {
                    refData.GetOriginalLocationCellAndWorld(pcell, pworld);
                    if (pcell) {
                        ReconstructForms.AddReference(pcell, iFormID, 0);
                        apLoadFormData->usFlags |= 0xa;
                    } else {
                        ReconstructForms.AddReference(pworld, refData.iCellX, refData.iCellY, iFormID, 0);
                        apLoadFormData->usFlags |= 0xa;
                    }
                }
            } else if (!pRef || (!bPersistent && pRef != pPlayer_2)) {
                if (pcell && ((pcell->cCellFlags & 1) || pcell->IsFlagSet(13))) {
                    ReferencesMap.AddReference(refData.iLocationFormID, iFormID);
                    if (eDataType == INITIAL_DATA_MOVED)
                        ReferencesMap.AddMovedReference(iFormID);
                } else if (pworld) {
                    ReferencesMap.AddReference(refData.iLocationFormID, iFormID, refData.Location);
                    if (eDataType == INITIAL_DATA_MOVED)
                        ReferencesMap.AddMovedReference(iFormID);
                } else {
                    SaveGameWarning(str_CELLS_Worldspace_or_Cell_08X_could_not_b, refData.iLocationFormID, eDataType == INITIAL_DATA_CREATED ? "created" : "moved");
                    apLoadFormData->usFlags |= 1;
                }
                if (pRef) {
                    if (pRef->pParentCell)
                        pRef->pParentCell->RemoveReference(pRef);
                    DeleteForm(pForm);
                    apLoadFormData->pForm = 0;
                }
            }
        } else if (BGSSaveLoadInitialData::GetInitialDataType(iFormID, eFormType, iOldChangeFlags) == INITIAL_DATA_MOVED) {
            if (!pForm) {
                BGSUnloadedFormBuffer unloadedFormBuffer = pChangesMap->GetChangeBuffer(iFormID);
                if (unloadedFormBuffer.pBuffer) {
                    apOldFormIDMap->Swap(FormIDMap);
                    ReferenceInitialData refData;
                    BGSSaveLoadInitialData::LoadInitialDataStruct(unloadedFormBuffer, INITIAL_DATA_MOVED, &refData);
                    TESObjectCELL* pcell = 0;
                    TESWorldSpace* pworld = 0;
                    refData.GetOriginalLocationCellAndWorld(pcell, pworld);
                    if (pcell && tes_2->IsCellLoaded(pcell, false)) {
                        ReconstructForms.AddReference(pcell, iFormID, 0);
                        apLoadFormData->usFlags |= 0xa;
                    }
                    apOldFormIDMap->Swap(FormIDMap);
                }
            } else {
                TESObjectREFR* pRef = pForm->AsReference();
                if (pRef && !apLoadFormData->iChangeFlags.IsSet(25) && !pRef->GetPermanentlyPersistent()) {
                    NiPoint3 loc(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
                    NiPoint3 angle(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
                    TESForm* pspace = 0;
                    TESObjectCELL* pcell = 0;
                    if (pRef->GetEditorLocation(loc, angle, pspace, 0)) {
                        pcell = static_cast<TESObjectCELL*>(pspace);
                        if (pspace->cFormType == FORM_ID_WRLD)
                            pcell = static_cast<TESWorldSpace*>(pspace)->GetCellFromWorldCoord(loc);
                    }
                    if (!pcell || !tes_2->IsCellLoaded(pcell, false)) {
                        DeleteForm(pForm);
                        apLoadFormData->pForm = 0;
                        apLoadFormData->iOldChangeFlags = 0;
                    }
                }
            }
        }
    } else if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(iFormID)) {
        if (!pForm || pForm->cFormType != eFormType) {
            if (pForm) {
                ClearForm(pForm);
                apLoadFormData->pForm = 0;
                apLoadFormData->iOldChangeFlags = 0;
            }
            if (eFormType != 0x3f) {
                TESForm* pNewForm = TESDataHandler::CreateFormOfType(eFormType);
                pNewForm->SetFormID(iFormID, true);
                apLoadFormData->pForm = pNewForm;
            }
        }
    }
    return uiResult;
}
}   // namespace ns_BGSSaveLoadGame_CheckInitialData

// @f4 0x140ce0020  game/savegame/BGSSaveLoadGame.cpp:1489
namespace ns_BGSSaveLoadGame_HandleUnrevertibleChanges {
class Actor;
class BGSSaveLoadChangesMap;
class TESBoundObject;
class TESDataHandler;
class TESFile;
class TESObjectREFR;

namespace BGSMod {
    namespace Template {
        class Items;
    }
}

template <class T0, class T1>
struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;

// Temporary local TESForm declaration with non-const IsReference() before IsReference() const
// (VC2012 reverses overloaded virtual slots in the vftable; TESForm.h L85-86 currently emits +0x190).
class TESForm : public BaseFormComponent {
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual bool CheckSaveGameFolded(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData* apInstanceData) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* apFile);
    virtual void SavePreviewTransform(CHUNK_ID aChunkID);
    virtual void LoadPreviewTransform(TESFile* apFile);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM* apForm, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(const char* apEditorID);
    virtual bool IsParentFormTree();
    virtual bool IsParentFormTreeFolded();
    virtual bool IsFormTypeChild(unsigned char acFormType);
    virtual bool LoopingActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjectToGet, int aiCount);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual float GetDesirability(TBO_InstanceData* apInstanceData, const TESForm* apForm) const;
    virtual float GetDesirabilityFolded(TBO_InstanceData* apInstanceData, const TESForm* apForm) const;

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject : public TESForm {
};

class BGSChangeFlags {
public:
    int iFlags;
};


extern TESForm* pPlayer_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern const FORM_ENUM_STRING formEnumString_0_pFormString[];

void SaveGameWarning(const char* apFmt, ...);
// TESObjectREFR::GetPersistFlagValue (unbound in f4decomp_symbols.json)
bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);

class TESDataHandler {
public:
    bool IsFormIDCreated(unsigned int auiFormID);
};


class BSActiveGraphIfInactiveEvent;

namespace BGSInventoryListEvent {
    class Event;
}

namespace ActorValueEvents {
    class ActorValueChangedEvent;
}








struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    bool MoveToEditorLocation(TESForm* apForm, bool abFlag);
    const char* GetBaseFullName() const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {
};

class BGSSaveLoadGame {
public:
    void DeleteForm(TESForm* apForm);

protected:
    void QueueInitPackageLocations(Actor* apActor);
    bool HandleUnrevertibleChanges(TESForm*& arpForm, BGSChangeFlags aiUnrevertibleChanges, bool abRevertOnly);
};

// src: PC_PDB_2019 0x140ce0020
bool BGSSaveLoadGame::HandleUnrevertibleChanges(TESForm*& arpForm, BGSChangeFlags aiUnrevertibleChanges, bool abRevertOnly) {
    if (arpForm == pPlayer_2) {
        return true;
    }

    TESObjectREFR* pRef = arpForm->IsReference();
    if (pRef && (aiUnrevertibleChanges.iFlags & 0xE) != 0) {
        if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(arpForm->iFormID) || pRef->MoveToEditorLocation(NULL, false)) {
            aiUnrevertibleChanges.iFlags &= 0xFFFFFFF1;
            Actor* pActor = (pRef->cFormType == 0x41) ? static_cast<Actor*>(pRef) : NULL;
            if (aiUnrevertibleChanges.iFlags == 0 && pActor) {
                QueueInitPackageLocations(pActor);
            }
        } else if (abRevertOnly && !TESObjectREFR_GetRefPersists(pRef)) {
            DeleteForm(pRef);
            arpForm = NULL;
        } else {
            const char* pName = pRef->GetFormEditorIDLength() ? pRef->GetFormEditorID() : pRef->GetBaseFullName();
            SaveGameWarning(
                "Reference %s %08X with type %s and with changes %08X could not revert its changed location",
                pName,
                pRef->iFormID,
                formEnumString_0_pFormString[pRef->data.pObjectReference->cFormType].pFormString,
                aiUnrevertibleChanges.iFlags
            );
        }
    }

    if (aiUnrevertibleChanges.iFlags == 0) {
        return true;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGame_HandleUnrevertibleChanges
