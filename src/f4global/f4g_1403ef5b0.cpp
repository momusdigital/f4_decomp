#include "TESForm.h"
#include "BSExtraData.h"

class TESBoundObject : public TESForm {};
class TESObjectREFR;
class NiAVObject;
class BGSLoadGameBuffer {
public:
  virtual ~BGSLoadGameBuffer();
  virtual unsigned char GetVersion() const;
  char Buffer[0x18];
  unsigned iBufferSize, iBufferPosition;
  bool LoadFormID(unsigned int &);
  void LoadDataEndian(void *, unsigned int, unsigned int);
};
class BGSLoadFormData {
public:
  char formData[0x18];
  unsigned iChangeFlags;
  bool HasChange(unsigned bit) const { return ((iChangeFlags >> bit) & 1) != 0; }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned int state[2];
};
struct ReadGuard {
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class ExtraReferenceHandles : public BSExtraData {
public:
  unsigned int originalRef, containerRef;
};
class BaseExtraList {
public:
  BSExtraData *GetExtraData(unsigned char) const throw();
  BSExtraData *pHead;
  BSExtraData **ppTail;
  unsigned char *pFlags;
};
class ExtraDataList {
public:
  unsigned int refCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  void LoadGame(BGSLoadFormBuffer *);
  void RemoveExtra(BSExtraData *, bool);
  float GetObjectHealth();
  ExtraReferenceHandles *GetReferenceHandles() {
    ReadGuard guard(ExtraRWLock);
    ExtraReferenceHandles *handles = static_cast<ExtraReferenceHandles *>(ExtraData.GetExtraData(0x1c));
    return handles;
  }
};
class BGSInventoryList {
public:
  void LoadGame(BGSLoadFormBuffer *);
};
class BGSSaveLoadGame;
class BGSDestructibleObjectForm {
public:
  static BGSDestructibleObjectForm *GetDestructionForm(TESForm *);
  bool UpdateCurrentDamageStage(TESObjectREFR *, bool);
};
class TESProduceForm {
public:
  static void UpdateProduce3D(TESObjectREFR &, NiAVObject *, bool);
};
class TESContainer;
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned int index;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle();
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
struct ReferenceDispatch {
  void *formAndReferenceMethods[0x88];
  void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
  void *sceneMethods[3];
  NiAVObject *(*Get3D)(TESObjectREFR *);
  void *referenceMethods[0x1a];
  void (*CreateInventoryList)(TESObjectREFR *, const TESContainer *);
  void (*DestroyInventoryList)(TESObjectREFR *);
  void *inventoryMethod;
  void (*SetObjectReference)(TESObjectREFR *, TESBoundObject *);
};
struct __declspec(align(16)) OBJ_REFR {
  float angle[4], location[4];
  TESBoundObject *objectReference;
};
struct LOADED_REF_DATA {
  void *waterType;
  NiAVObject *pData3D;
};
class TESObjectREFR : public TESForm {
  char referenceBases[0x98];
  void *pParentCell;
  OBJ_REFR data;
  LOADED_REF_DATA *pLoadedData;
  BGSInventoryList *pInventoryList;
  ExtraDataList *spExtraList;
  const ReferenceDispatch *Dispatch() const { return *reinterpret_cast<ReferenceDispatch *const *>(this); }
  bool HasFormFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
  bool IsDisabledOrDeleted() const { return HasFormFlag(11) || HasFormFlag(5); }
  TESObjectREFR *AsActor() { return cFormType == 0x41 ? this : 0; }

public:
  virtual void LoadGame(BGSLoadFormBuffer *);
  ReferenceHandle GetHandle();
  void SetScale(float);

protected:
  void UpdateDynamicNavmesh(bool);

public:
  void UpdateAddonNodeSounds(bool);
};
extern TESForm *FUN_140152c90(unsigned);
extern void FUN_1401540d0(TESForm *, bool);
extern bool FUN_14014f1f0(int);

extern void FUN_140cddf50(BGSSaveLoadGame *, int, BGSLoadFormBuffer *, TESForm *);
extern void FUN_140096750(ExtraDataList *, int);
extern const float DAT_142c4b1f0;
extern unsigned DAT_1438cce04;
extern BGSSaveLoadGame *DAT_145a73360;

// src: PC_PDB_2019 0x1403ef5b0
void TESObjectREFR::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  TESForm::LoadGame(apLoadGameBuffer);
  if (apLoadGameBuffer->HasChange(7)) {
    unsigned formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    TESBoundObject *object = dynamic_cast<TESBoundObject *>(FUN_140152c90(formID));
    if (object != data.objectReference && object) {
      Dispatch()->Set3D(this, 0, true);
      Dispatch()->SetObjectReference(this, object);
    }
  }
  bool actor = AsActor() != 0;
  if (!actor && apLoadGameBuffer->HasChange(21)) {
    FUN_1401540d0(this, true);
    if (Dispatch()->Get3D(this))
      TESProduceForm::UpdateProduce3D(*this, Dispatch()->Get3D(this), true);
  }
  if (apLoadGameBuffer->HasChange(4)) {
    float frefScale = 0;
    apLoadGameBuffer->LoadDataEndian(&frefScale, sizeof(frefScale), sizeof(frefScale));
    SetScale(frefScale);
  }
  unsigned mask = actor ? 0xa6061b40 : 0xa6021f40;
  if (apLoadGameBuffer->GetVersion() < 20)
    mask &= ~0x100u;
  if (apLoadGameBuffer->iChangeFlags & mask) {
    spExtraList->LoadGame(apLoadGameBuffer);
    ExtraReferenceHandles *handles = spExtraList->GetReferenceHandles();
    if (handles) {
      if (!FUN_14014f1f0(data.objectReference->cFormType) || handles->containerRef == DAT_1438cce04)
        spExtraList->RemoveExtra(handles, true);
      else if (handles->originalRef == DAT_1438cce04) {
        handles->originalRef = GetHandle().index;
      }
    }
  }
  if (apLoadGameBuffer->iChangeFlags & 0x08000020) {
    Dispatch()->DestroyInventoryList(this);
    Dispatch()->CreateInventoryList(this, 0);
    pInventoryList->LoadGame(apLoadGameBuffer);
  }
  if (apLoadGameBuffer->HasChange(28))
    FUN_140cddf50(DAT_145a73360, 0, apLoadGameBuffer, 0);
  if (!AsActor() && apLoadGameBuffer->HasChange(22))
    FUN_140096750(spExtraList, 8);
  if (HasFormFlag(24) && pLoadedData && pLoadedData->pData3D &&
      spExtraList->GetObjectHealth() != DAT_142c4b1f0) {
    BGSDestructibleObjectForm *destruction =
        BGSDestructibleObjectForm::GetDestructionForm(data.objectReference);
    if (destruction && destruction->UpdateCurrentDamageStage(this, false))
      UpdateAddonNodeSounds(false);
  }
  UpdateDynamicNavmesh(!IsDisabledOrDeleted());
}
