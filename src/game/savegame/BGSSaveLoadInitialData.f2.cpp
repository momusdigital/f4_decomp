// Functions of game/savegame/BGSSaveLoadInitialData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiAVObject.h"
#include "ENUM_FORM_ID.h"
#include "BSPointerHandle.h"
#include "types/BGSPrimitive.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/INSTANCE_FILTER.h"

// @f4 0x140ceb4a0  game/savegame/BGSSaveLoadInitialData.cpp:504
namespace ns_BGSSaveLoadInitialData_LoadInitialData {
class Actor;
class BGSLoadFormBuffer;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

enum INITIAL_DATA_TYPE {};
enum QUEUED_SUB_BUFFER_TYPE {};

class BGSChangeFlags {
public:
  unsigned uiFlags;
  bool GetFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};

class NiPoint3 {
public:
  float x, y, z;
  bool IsOk() const;
  NiPoint3 &operator=(const NiPoint3 &aPoint) { x = aPoint.x; y = aPoint.y; z = aPoint.z; return *this; }
};

struct InitialDataFormat {
  unsigned char cSize;
  bool bReference;
  bool bCell;
};
extern InitialDataFormat BGSSaveLoadInitialData_iInitialDataTypeData[];

struct FormTypeInfo {
  const char *pCode;
  const char *pName;
  unsigned uiID;
};
extern FormTypeInfo formEnumString[];

struct CELL_INITIAL_DATA {
  unsigned uiWorldID;
  int iX;
  int iY;
  unsigned uiDetachTime;
};

struct REFR_INITIAL_DATA {
  unsigned uiLocationID;
  unsigned uiBaseObjectID;
  unsigned uiOriginalLocationID;
  int iOriginalX;
  int iOriginalY;
  NiPoint3 Location;
  NiPoint3 Angle;
  unsigned char cFlags;
};

class TESFileArray;
class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual void FormMethod51();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual const char *GetFormEditorID() const;
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  TESFileArray* pSourceFiles;
  unsigned uiFormFlags;
  unsigned uiFormID;
  unsigned short usInGameFormFlags;
  unsigned char cFormType;
  bool GetFormFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
  unsigned GetFormID() const { return uiFormID; }
  static TESForm *GetFormByNumericID(unsigned aiSearchID);
  void SetInGameFormFlags(unsigned short ausFlags, bool abBool);
};
class TESBoundObject : public TESForm {};

class TESWorldSpace : public TESForm {
public:
  TESObjectCELL *GetCellFromKey(unsigned auiKey) const;
  TESObjectCELL *GetCell(short asX, short asY) const {
    return GetCellFromKey((asX << 16) | (asY & 0xffff));
  }
  TESObjectCELL *GetPersistentCell() const;
  void AddToSky(TESObjectREFR *apRef) throw();
  void RemoveFromSky(TESObjectREFR *apRef) throw();
  void AddPersistentRef(TESObjectREFR *apRef);
};

class TESObjectCELL : public TESForm {
public:
  char data[0x40 - 0x20];
  unsigned char cCellFlags;
  char more[0xc8 - 0x41];
  TESWorldSpace *pWorldSpace;
  bool IsInterior() const { return (cCellFlags & 1) != 0; }
  TESWorldSpace *GetWorldSpace() const {
    return IsInterior() ? 0 : pWorldSpace;
  }
  void SetDetachTime(unsigned aiTime, bool abForce);
};

extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer,
                          unsigned *apuiInitFence) throw();
extern void MemoryManager_Deallocate(char *apManager, void *apMem,
                          bool abAlignmentRequired) throw();
class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList *apList) throw();
class ExtraDataList {
public:
  long uiRefCount;
  void DecRef() {
    if (_InterlockedDecrement(&uiRefCount) == 0) {
      ExtraDataList_dtor(this);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
  }
  void SetPersistentCell(TESObjectCELL *apCell);
};
template <class T> class BSTSmartPointer {
public:
  T *pPointer;
  ~BSTSmartPointer() {
    if (pPointer)
      pPointer->DecRef();
  }
};

class TESObjectREFR : public TESForm {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual void RefMethod77();
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void Update3DPosition(bool abWarp);
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual void RefMethod92();
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual void RefMethod109();
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void Set3D(NiAVObject *apObject, bool abQueue3DTasks);
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual NiAVObject *Get3D() const;
  virtual void RefMethod141();
  virtual void RefMethod142();
  virtual void RefMethod143();
  virtual void RefMethod144();
  virtual void RefMethod145();
  virtual void RefMethod146();
  virtual void RefMethod147();
  virtual void RefMethod148();
  virtual void RefMethod149();
  virtual void RefMethod150();
  virtual void RefMethod151();
  virtual void RefMethod152();
  virtual void RefMethod153();
  virtual void RefMethod154();
  virtual void RefMethod155();
  virtual void RefMethod156();
  virtual void RefMethod157();
  virtual void RefMethod158();
  virtual void RefMethod159();
  virtual void RefMethod160();
  virtual void RefMethod161();
  virtual void RefMethod162();
  virtual void RefMethod163();
  virtual void RefMethod164();
  virtual void RefMethod165();
  virtual void RefMethod166();
  virtual void RefMethod167();
  virtual void RefMethod168();
  virtual void RefMethod169();
  virtual void RefMethod170();
  virtual void RefMethod171();
  virtual void RefMethod172();
  virtual void RefMethod173();
  virtual void RefMethod174();
  virtual void RefMethod175();
  virtual void RefMethod176();
  virtual void RefMethod177();
  virtual void RefMethod178();
  virtual void RefMethod179();
  virtual void RefMethod180();
  virtual void RefMethod181();
  virtual void RefMethod182();
  virtual void RefMethod183();
  virtual void RefMethod184();
  virtual void RefMethod185();
  virtual void RefMethod186();
  virtual void RefMethod187();
  virtual void RefMethod188();
  virtual void RefMethod189();
  virtual TESObjectCELL *GetSaveParentCell() const;
  virtual void SetParentCell(TESObjectCELL *apCell);
  char referenceData[0xb8 - 0x20];
  TESObjectCELL *pParentCell;
  char more[0x100 - 0xc0];
  ExtraDataList *pExtraList;
  ExtraDataList *GetExtraList() const { return pExtraList; }
  bool GetRefPersists() const;
  void SetLocationOnReference(const NiPoint3 &arPoint);
  void SetAngleOnReference(const NiPoint3 &arPoint);
  void EnsureStartingPosition();
  void SetRefPersists(bool abVal);
  static void MoveRefToNewSpace(TESObjectREFR *apRef, TESObjectCELL *apInterior,
                                TESWorldSpace *apWorld);
};

class Actor : public TESObjectREFR {
public:
  bool HasEditorLocation();
  void SetEditorLocationForm(TESForm *apSpace);
};
inline Actor *AsActor(TESForm *apForm) {
  return apForm->cFormType == 0x41 ? static_cast<Actor *>(apForm) : 0;
}

struct NEW_REFR_DATA {
  virtual void HandlePre3D(TESObjectREFR *) {}
  NiPoint3 Location;
  NiPoint3 Direction;
  TESBoundObject *pObject;
  TESObjectCELL *pInterior;
  TESWorldSpace *pWorld;
  TESObjectREFR *pReference;
  BGSPrimitive* pAddPrimitive;
  void *pAdditionalData;
  BSTSmartPointer<ExtraDataList> spExtra;
  INSTANCE_FILTER* pInstanceFilter;
  BGSObjectInstanceExtra* pModExtra;
  unsigned short usMaxLevel;
  bool bForcePersist;
  bool bClearStillLoadingFlag;
  bool bInitializeScripts;
  bool bInitiallyDisabled;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

class TESDataHandler {
public:
  ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA &arData) throw();
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
};
extern TES *tes_2;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;

class BGSSaveLoadGame {
public:
  char data[0x360];
  unsigned uiGlobalFlags;
  bool GetGlobalFlag(unsigned bit) const { return (uiGlobalFlags >> bit) & 1; }
  void DeleteForm(TESForm *apForm);
  void QueueSubBuffer(QUEUED_SUB_BUFFER_TYPE aeType,
                      BGSLoadFormBuffer *apLoadFormBuffer,
                      TESForm *apParentForm);
};
extern BGSSaveLoadGame *pSaveLoadGame;
extern void BGSSaveLoadGame_CancelInitPackageLocations(BGSSaveLoadGame *self, Actor *apActor);

class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *apData, unsigned auiSize, unsigned auiElementSize);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
public:
  char data[0x38];
  TESForm *pForm;
  char more[0x48 - 0x40];
  unsigned short usLoadFlags;
};

extern bool GetLocationCellOrWorld(TESForm *apLocation, TESObjectCELL *&arpCell,
                                   TESWorldSpace *&arpWorld);
extern void SaveGameWarning(const char *apFormat, ...);
extern const char str_Created_reference_08X_with_bound_object[];
extern const char str_Trying_to_load_non_persistent_reference[];
extern const char str_Could_not_find_world_or_cell_08X_for_ref[];
extern const char str_Ref_s_08X_in_cell_s_08X_has_been_moved_f[];

inline float Floor(float afValue) {
  float fResult = (float)(int)afValue;
  return (afValue - fResult < 0.0f) ? fResult - 1.0f : fResult;
}

class BGSSaveLoadInitialData {
public:
  static INITIAL_DATA_TYPE GetInitialDataType(unsigned aiFormID,
                                              ENUM_FORM_ID aeFormType,
                                              BGSChangeFlags aiChangeFlags);
  static unsigned LoadInitialDataStruct(char *apBuffer, INITIAL_DATA_TYPE aeType,
                                        void *apInitialDataBuffer);
  static INITIAL_DATA_TYPE LoadInitialData(BGSLoadFormBuffer *apLoadGameBuffer,
                                           TESForm *apForm,
                                           BGSChangeFlags aiChangeFlags);
};

// src: PC_PDB_2019 0x140ceb4a0
INITIAL_DATA_TYPE
BGSSaveLoadInitialData::LoadInitialData(BGSLoadFormBuffer *apLoadGameBuffer,
                                        TESForm *apForm,
                                        BGSChangeFlags aiChangeFlags) {
  INITIAL_DATA_TYPE eType = GetInitialDataType(
      apForm->uiFormID, (ENUM_FORM_ID)apForm->cFormType, aiChangeFlags);
  if (BGSSaveLoadInitialData_iInitialDataTypeData[eType].bCell) {
    CELL_INITIAL_DATA cellData;
    if (eType != 0) {
      char buffer[128];
      apLoadGameBuffer->LoadDataEndian(buffer, BGSSaveLoadInitialData_iInitialDataTypeData[eType].cSize, 1);
      LoadInitialDataStruct(buffer, eType, &cellData);
    }
    static_cast<TESObjectCELL *>(apForm)->SetDetachTime(cellData.uiDetachTime,
                                                        true);
  } else if (BGSSaveLoadInitialData_iInitialDataTypeData[eType].bReference) {
    TESObjectREFR *pRef = static_cast<TESObjectREFR *>(apForm);
    REFR_INITIAL_DATA refData;
    if (eType != 0) {
      char buffer[128];
      apLoadGameBuffer->LoadDataEndian(buffer, BGSSaveLoadInitialData_iInitialDataTypeData[eType].cSize, 1);
      LoadInitialDataStruct(buffer, eType, &refData);
    }
    TESWorldSpace *pworld = 0;
    TESObjectCELL *pcell = 0;
    GetLocationCellOrWorld(TESForm::GetFormByNumericID(refData.uiLocationID),
                           pcell, pworld);
    if (pworld) {
      int iX = (int)Floor(refData.Location.x) >> 12; int iY = (int)Floor(refData.Location.y) >> 12; pcell = pworld->GetCell((short)iX, (short)iY);
    }
    if (pcell && pcell->GetFormFlag(13))
      pworld = pcell->GetWorldSpace();
    switch (eType) {
    case 4:
    case 6: {
      bool bBadLocation = (eType == 4 && pRef->pParentCell != pcell &&
                           !pRef->GetRefPersists()) ||
                          !refData.Location.IsOk();
      if (aiChangeFlags.GetFlag(13) && !AsActor(apForm))
        apForm->SetInGameFormFlags(0x100, true);
      if ((pRef != TESObjectREFR_pPlayerRefr || !pSaveLoadGame->GetGlobalFlag(6)) &&
          !bBadLocation) {
        pRef->SetAngleOnReference(refData.Angle);
        pRef->SetLocationOnReference(refData.Location);
      }
      pRef->Update3DPosition(true);
      if (aiChangeFlags.GetFlag(25)) {
        pRef->EnsureStartingPosition();
        if (!apForm->GetFormFlag(10)) {
          pRef->SetRefPersists(true);
          TESObjectCELL *poriginalCell = 0;
          TESWorldSpace *poriginalWorldSpace = 0;
          if (!pRef->GetSaveParentCell()) {
            bool bFound = GetLocationCellOrWorld(
                TESForm::GetFormByNumericID(refData.uiOriginalLocationID),
                poriginalCell, poriginalWorldSpace);
            if (poriginalWorldSpace)
              poriginalCell = poriginalWorldSpace->GetCell(
                  (short)refData.iOriginalX, (short)refData.iOriginalY);
            if (bFound && poriginalWorldSpace)
              poriginalWorldSpace->AddPersistentRef(pRef);
          }
        }
      }
      if (pRef != TESObjectREFR_pPlayerRefr && !bBadLocation) {
        if (pcell && pcell->IsInterior()) {
          if (pcell != pRef->pParentCell)
            TESObjectREFR::MoveRefToNewSpace(pRef, pcell, 0);
        } else if (pworld) {
          if ((pcell && (pcell == pRef->pParentCell ||
                         tes_2->IsCellLoaded(pcell, false))) ||
              pRef->GetRefPersists()) {
            if (!pcell || pcell != pRef->pParentCell) {
              if (pcell && pcell->GetFormFlag(13)) {
                pworld->AddToSky(pRef);
              } else {
                TESObjectCELL *pParent = pRef->pParentCell;
                if (pParent && pParent->GetFormFlag(13))
                  pParent->GetWorldSpace()->RemoveFromSky(pRef);
              }
              TESObjectREFR::MoveRefToNewSpace(pRef, 0, pworld);
            }
          } else {
            SaveGameWarning(str_Trying_to_load_non_persistent_reference, pRef->GetFormEditorID(),
                            pRef->GetFormID(), pworld->GetFormEditorID(),
                            pworld->GetFormID());
            apLoadGameBuffer->usLoadFlags |= 0x10;
          }
        } else {
          SaveGameWarning(str_Could_not_find_world_or_cell_08X_for_ref, refData.uiLocationID,
                          pRef->GetFormEditorID(), pRef->GetFormID());
        }
      } else if (bBadLocation) {
        SaveGameWarning(str_Ref_s_08X_in_cell_s_08X_has_been_moved_f, pRef->GetFormEditorID(),
                        pRef->GetFormID(),
                        pRef->pParentCell ? pRef->pParentCell->GetFormEditorID()
                                          : "Unknown",
                        pRef->pParentCell ? pRef->pParentCell->GetFormID() : 0,
                        pcell ? pcell->GetFormEditorID() : "Unknown",
                        pcell ? pcell->GetFormID() : 0);
      }
      if (pRef->Get3D()) {
        if (!pcell || !tes_2->IsCellLoaded(pcell, false))
          pRef->Set3D(0, true);
      }
      Actor *pActor = AsActor(apForm);
      if (pActor) {
        BGSSaveLoadGame_CancelInitPackageLocations(pSaveLoadGame, pActor);
        if (eType == 6 && !pActor->HasEditorLocation())
          pActor->SetEditorLocationForm(
              TESForm::GetFormByNumericID(refData.uiOriginalLocationID));
      }
      break;
    }
    case 5: {
      TESBoundObject *pObject = dynamic_cast<TESBoundObject *>(
          TESForm::GetFormByNumericID(refData.uiBaseObjectID));
      if (refData.cFlags & 4) {
        pRef->SetLocationOnReference(refData.Location);
        pRef->SetAngleOnReference(refData.Angle);
        if (pcell)
          pRef->SetParentCell(pcell);
        else if (pworld)
          pRef->GetExtraList()->SetPersistentCell(pworld->GetPersistentCell());
      } else {
        NEW_REFR_DATA newRefData;
        newRefData.Location = refData.Location;
        newRefData.Direction = refData.Angle;
        newRefData.pObject = pObject;
        newRefData.pInterior = pcell;
        newRefData.pWorld = pworld;
        newRefData.pReference = pRef;
        newRefData.pAddPrimitive = 0;
        newRefData.pAdditionalData = 0;
        newRefData.spExtra.pPointer = 0;
        newRefData.pInstanceFilter = 0;
        newRefData.pModExtra = 0;
        newRefData.usMaxLevel = 0;
        newRefData.bForcePersist = false;
        newRefData.bClearStillLoadingFlag = true;
        newRefData.bInitializeScripts = true;
        newRefData.bInitiallyDisabled = false;
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(newRefData);
        if (pworld && pcell && pcell->GetFormFlag(13)) {
          pworld->AddToSky(pRef);
        } else {
          TESObjectCELL *pParent = pRef->pParentCell;
          if (pParent && pParent->GetFormFlag(13))
            pParent->GetWorldSpace()->RemoveFromSky(pRef);
        }
      }
      if (!pcell && !pworld) {
        SaveGameWarning(str_Created_reference_08X_with_bound_object, apForm->uiFormID,
                        refData.uiBaseObjectID,
                        pObject ? formEnumString[pObject->cFormType].pName
                                : "UNKNOWN");
        apForm->uiFormFlags &= ~0x200000;
        pSaveLoadGame->DeleteForm(apForm);
        apLoadGameBuffer->pForm = 0;
        return (INITIAL_DATA_TYPE)5;
      }
      pRef->Update3DPosition(true);
      Actor *pActor = AsActor(apForm);
      if (pActor)
        BGSSaveLoadGame_CancelInitPackageLocations(pSaveLoadGame, pActor);
      break;
    }
    }
    if (aiChangeFlags.GetFlag(2))
      pSaveLoadGame->QueueSubBuffer((QUEUED_SUB_BUFFER_TYPE)2, apLoadGameBuffer,
                                    0);
  } else if (eType != 0) {
    SaveGameWarning("Unknown initial data type %i", eType);
  }
  return eType;
}
}   // namespace ns_BGSSaveLoadInitialData_LoadInitialData
