#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSExtraData.h"
#include "types/TESObject.h"
#include "types/BaseExtraList.h"
#include "enums/OBJECT_ACTION.h"

// Chunk identifiers this function switches on (stored as four-character codes).
enum {
  XCLP_ID = 0x504c4358,
  XWCU_ID = 0x55435758,
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESFile {
public:
  CHUNK_ID GetTESChunk();
  bool NextChunk();
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
  bool GetMaster() const;
  char fileState[0x2b8];
  unsigned int m_actualChunkSize;
};

class TESBoundObject : public TESObject {};


class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForWrite(); }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }

private:
  BSReadWriteLock *pLock;
};


class ExtraDataList {
public:
  TESObjectCELL *GetPersistentCell() const;
  void SetPersistentCell(TESObjectCELL *apCell);
  void SetAction(OBJECT_ACTION aeType);
  void Load(TESFile *apFile, TESForm *apOwner);
  void RemoveAll(bool abDelete) {
    BSAutoWriteLock lock(&ExtraRWLock);
    ExtraData.RemoveAll(abDelete);
  }
  unsigned int uiRefCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
};

namespace BGSMod {
namespace Template {
class Items {
public:
  void Load(TESFile *apFile);
};
}
}

class TESDataHandler {
public:
  bool IsFormIDCreated(unsigned int aiFormID);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

namespace BSCoreMessage {
void Command(const char *apMessage, unsigned __int64 aParam0, unsigned __int64 aParam1, unsigned __int64 aParam2);
}

extern __declspec(thread) unsigned int etMemContextS;
struct MemoryContext {
  unsigned int previous;
  explicit MemoryContext(unsigned int id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};
struct ThreadFlags {
  unsigned int flags;
  bool TestFlag(unsigned int bit) const { return ((flags >> bit) & 1) != 0; }
};
extern __declspec(thread) ThreadFlags BGSSaveLoadGame_iThreadSpecificFlags;

// Form operations.
extern void TESForm_SetInitialized(TESForm *self, bool abInit);                         // TESForm::SetInitialized
extern void TESForm_LoadForm(TESForm *self, TESFile *apFile);                     // TESForm::LoadForm
extern void TESForm_SetInGameFormFlags(TESForm *self, unsigned short ausFlags, bool abBool); // TESForm::SetInGameFormFlags
extern void TESForm_AddCompileIndex(unsigned int &aiID, TESFile *apFile);                // TESForm::AddCompileIndex
extern TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);                        // TESForm::GetFormByNumericID
extern void TESForm_LoadVMData(const TESForm *self, TESFile *apFile);               // TESForm::LoadVMData
extern void TESForm_LoadSoundTagComponent(TESForm *self, TESFile *apFile);                     // TESForm::LoadSoundTagComponent
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::CreateHandle
extern ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *apPtr);
// GetHandle receives the reference first and the return object by address second.
extern ObjectRefHandle *TESObjectREFR_GetHandle(TESObjectREFR *self, ObjectRefHandle *result);
// BGSLocation::SetPluginLocData takes the handle by value; the listing passes the address GetHandle
// returned straight on, which with the spelled-out GetHandle above needs a reference here.
extern void BGSLocation_SetPluginLocData(const ObjectRefHandle &ahRef, unsigned int auiLocID);

static inline bool TestFormFlag(const TESForm *apForm, unsigned int auiBit) {
  return (apForm->iFormFlags >> auiBit) & 1;
}

struct REFR_POS_ROT {
  NiPoint3 pos;
  NiPoint3 rot;
};

// TESObjectREFR::Load takes the reference first and the file second.
// The class has no declaration for the override, so pass the receiver explicitly.
// src: PC_PDB_2019 0x1403ec620
bool TESObjectREFR_Load(TESObjectREFR *self, TESFile *apFile) {
  TESForm_SetInitialized(self, false);
  self->iFormFlags |= 0x200000;
  bool bmissingBase = false;
  unsigned int uirefID = 0;
  TESForm_LoadForm(self, apFile);
  TESForm_SetInitialized(self, false);
  TESForm_SetInGameFormFlags(self, 0x40, TestFormFlag(self, 10));
  if (self->m_uiRefCount & 0x3ff)
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(self);
  if (TestFormFlag(self, 5)) {
    TESObjectCELL *pcell = self->spExtraList.pPtr->GetPersistentCell();
    self->spExtraList.pPtr->RemoveAll(true);
    if (pcell)
      self->spExtraList.pPtr->SetPersistentCell(pcell);
    TESForm_SetInGameFormFlags(self, 0x80, true);
    if (!self->data.pObjectReference) {
      do {
        CHUNK_ID id = apFile->GetTESChunk();
        if (id == NAME_ID) {
          unsigned int iRefID = 0;
          apFile->GetChunkData(&iRefID, 4);
          TESForm_AddCompileIndex(iRefID, apFile);
          TESForm *pform = TESForm_GetFormByNumericID(iRefID);
          if (pform && pform->IsBoundObject())
            self->data.pObjectReference = static_cast<TESBoundObject *>(pform);
          break;
        }
        if (id == 0)
          break;
      } while (apFile->NextChunk());
    }
    return self->data.pObjectReference != 0;
  }
  do {
    CHUNK_ID id = apFile->GetTESChunk();
    if (id == 0)
      break;
    switch (id) {
    case DATA_ID:
      if (!bmissingBase) {
        self->SetDelete(false);
        REFR_POS_ROT refposrot;
        apFile->GetChunkData(&refposrot, sizeof(refposrot));
        self->data.Location.x = refposrot.pos.x;
        self->data.Location.y = refposrot.pos.y;
        self->data.Location.z = refposrot.pos.z;
        self->data.Angle.x = refposrot.rot.x;
        self->data.Angle.y = refposrot.rot.y;
        self->data.Angle.z = refposrot.rot.z;
      }
      break;
    case VMAD_ID:
      TESForm_LoadVMData(self, apFile);
      break;
    case OBND_ID:
      self->LoadObjectBound(apFile);
      break;
    case EDID_ID: {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer scrap(apFile->m_actualChunkSize, 8);
      char *buffer = static_cast<char *>(scrap.pPtr);
      apFile->GetChunkData(buffer, apFile->m_actualChunkSize);
      self->SetFormEditorID(buffer);
      break;
    }
    case NAME_ID: {
      apFile->GetChunkData(&uirefID, 4);
      TESForm_AddCompileIndex(uirefID, apFile);
      TESBoundObject *pbase = dynamic_cast<TESBoundObject *>(TESForm_GetFormByNumericID(uirefID));
      if (!self->data.pObjectReference || !BGSSaveLoadGame_iThreadSpecificFlags.TestFlag(2) ||
          !BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(self->data.pObjectReference->GetFormID())) {
        self->data.pObjectReference = pbase;
        if (!pbase) {
          if (!apFile->GetMaster())
            BSCoreMessage::Command("ShowNext", 0, 0, 0);
          bmissingBase = true;
        }
      }
      break;
    }
    case XSCL_ID: {
      float frefScale = 0.0f;
      apFile->GetChunkData(&frefScale, 4);
      float fscaled = frefScale * 100.0f;
      int iscaled = static_cast<int>(fscaled);
      self->usRefScale = static_cast<unsigned short>(iscaled + (fscaled - static_cast<float>(iscaled) >= 0.5f ? 1 : 0));
      break;
    }
    case XLRL_ID: {
      unsigned int uitempint = 0;
      apFile->GetChunkData(&uitempint, 4);
      TESForm_AddCompileIndex(uitempint, apFile);
      ObjectRefHandle hself;
      BGSLocation_SetPluginLocData(*TESObjectREFR_GetHandle(self, &hself), uitempint);
      break;
    }
    case MNAM_ID:
    case RCLR_ID:
      continue;
    case ONAM_ID:
      self->spExtraList.pPtr->SetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
      break;
    case PTRN_ID:
      self->LoadPreviewTransform(apFile);
      break;
    case STCP_ID:
      TESForm_LoadSoundTagComponent(self, apFile);
      break;
    case OBTE_ID:
    case OBML_ID:
    case OBLT_ID: {
      BGSMod::Template::Items *pitems = self->GetObjectTemplate();
      if (pitems)
        pitems->Load(apFile);
      break;
    }
    case RNAM_ID:
    case XACR_ID:
    case XACT_ID:
    case XALP_ID:
    case XAMC_ID:
    case XAMT_ID:
    case XAPD_ID:
    case XAPR_ID:
    case XASP_ID:
    case XATP_ID:
    case XATR_ID:
    case XBSD_ID:
    case XCAS_ID:
    case XCCM_ID:
    case XCET_ID:
    case XCGD_ID:
    case XCHG_ID:
    case XCIM_ID:
    case XCLP_ID:
    case XCLR_ID:
    case XCMO_ID:
    case XCNT_ID:
    case XCRI_ID:
    case XCVL_ID:
    case XCVR_ID:
    case XCWT_ID:
    case XCZA_ID:
    case XCZC_ID:
    case XCZR_ID:
    case XDCR_ID:
    case XEDL_ID:
    case XEMI_ID:
    case XENC_ID:
    case XESP_ID:
    case XEZN_ID:
    case XFVC_ID:
    case XGDR_ID:
    case XGLB_ID:
    case XHLP_ID:
    case XHLT_ID:
    case XHOR_ID:
    case XHRS_ID:
    case XHTW_ID:
    case XIBS_ID:
    case XILL_ID:
    case XILW_ID:
    case XIS2_ID:
    case XIVG_ID:
    case XLCM_ID:
    case XLCN_ID:
    case XLIB_ID:
    case XLIG_ID:
    case XLKR_ID:
    case XLKT_ID:
    case XLMB_ID:
    case XLOC_ID:
    case XLOD_ID:
    case XLRT_ID:
    case XLTW_ID:
    case XLYR_ID:
    case XMBO_ID:
    case XMBP_ID:
    case XMBR_ID:
    case XMRC_ID:
    case XMRK_ID:
    case XMSP_ID:
    case XNDP_ID:
    case XNVP_ID:
    case XOCP_ID:
    case XORD_ID:
    case XOWN_ID:
    case XPCI_ID:
    case XPDD_ID:
    case XPLK_ID:
    case XPOD_ID:
    case XPPA_ID:
    case XPRD_ID:
    case XPRI_ID:
    case XPRM_ID:
    case XPSL_ID:
    case XPSN_ID:
    case XPTL_ID:
    case XPWR_ID:
    case XRAD_ID:
    case XRDO_ID:
    case XRDS_ID:
    case XRFG_ID:
    case XRGB_ID:
    case XRGD_ID:
    case XRMR_ID:
    case XRNK_ID:
    case XROO_ID:
    case XRTM_ID:
    case XSED_ID:
    case XSOL_ID:
    case XSPC_ID:
    case XTEL_ID:
    case XTIM_ID:
    case XTNM_ID:
    case XTRI_ID:
    case XUSE_ID:
    case XWCN_ID:
    case XWCS_ID:
    case XWCU_ID:
    case XWEM_ID:
    case XWLT_ID:
    case XWNT_ID:
    case XWPG_ID:
    case XWPN_ID:
    case XWSD_ID:
      self->spExtraList.pPtr->Load(apFile, self);
      break;
    }
  } while (apFile->NextChunk());
  return self->data.pObjectReference != 0;
}
