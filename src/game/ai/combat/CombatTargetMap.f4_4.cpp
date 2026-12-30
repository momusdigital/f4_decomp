// Functions of game/ai/combat/CombatTargetMap in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "shared/HandleManager.h"

// @f4 0x141093590  game/ai/combat/CombatTargetMap.cpp:411
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;

  void SaveVariableSizedValue(unsigned aiVariableValue);
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveFormID(unsigned aiFormID, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize,
                      unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);

  template <class T> void Write(T aValue) {
    unsigned uiNewPosition = uiBufferPosition + sizeof(T);
    if (uiNewPosition > uiBufferSize)
      ExpandBuffer(uiNewPosition);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = uiNewPosition;
  }
  template <class T> void SaveData(const T *apData, unsigned auiSize) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), 0);
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);
};

class BGSLoadGameBuffer;
class CombatObject;
class CombatObjectSaveLoadManager;
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
struct CombatObjectT {
  static void Save(SaveBuffer *apSaveGameBuffer, T *apCombatObject);
};

class CombatObject {
public:
  virtual ~CombatObject();
  void *pad_008;
};
class CombatTargetLocationSearchResult : public CombatObject {};

template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
};

struct ActorRefHolder {
  Actor *pActor;
  explicit ActorRefHolder(Actor *apActor) : pActor(apActor) {}
  ~ActorRefHolder() {
    if (pActor)
      pActor->DecRefCount();
  }
};

template <class T, class Manager> struct BSPointerHandleManagerInterface {
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

class CombatTargetLocationAngle {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  float fAngles[4];
};
struct CombatTargetLocationData {
  unsigned uiID;
  CombatTargetLocationAngle Angle;
  NiPoint3 Location;
};

class CombatTargetLocationSearch : public CombatObject {
public:
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  CombatTargetLocationSearchResult *pTargetLocationSearchResult;
  BSTArray<unsigned, BSTArrayHeapAllocator> GoalTriangleKeyArray;
  BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator> GoalLocationArray;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
  unsigned uiTargetID;
  NiPoint3 TargetLocation;
  float fDistance;
  float fActorSize;
  unsigned eState;
  unsigned uiGoalLocationIndex;
};

static __forceinline Actor *GetActor(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahHandle) {
  NiPointer<Actor> spActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      ahHandle, spActor);
  return spActor.pObject;
}

static __forceinline void SaveHandle(
    BGSSaveGameBuffer *apSaveGameBuffer,
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &ahHandle) {
  ActorRefHolder Holder(GetActor(ahHandle));
  apSaveGameBuffer->SaveFormID(Holder.pActor, 0);
}

// src: PC_PDB_2019 0x141093590
void CombatTargetLocationSearch::SaveGame(
    BGSSaveGameBuffer *apSaveGameBuffer) const {
  CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
                BGSLoadGameBuffer>::Save(apSaveGameBuffer,
                                         pTargetLocationSearchResult);
  unsigned uiCount = &GoalTriangleKeyArray ? GoalTriangleKeyArray.size : 0;
  apSaveGameBuffer->SaveVariableSizedValue(uiCount);
  for (unsigned i = 0; i < uiCount; ++i)
    apSaveGameBuffer->SaveData(&static_cast<const unsigned *>(GoalTriangleKeyArray.QBuffer())[i], sizeof(unsigned));
  uiCount = &GoalLocationArray ? GoalLocationArray.size : 0;
  apSaveGameBuffer->SaveVariableSizedValue(uiCount);
  for (unsigned i = 0; i < uiCount; ++i) {
    const CombatTargetLocationData &Data = static_cast<const CombatTargetLocationData *>(
        GoalLocationArray.QBuffer())[i];
    apSaveGameBuffer->SaveData(&Data.uiID, sizeof(Data.uiID));
    Data.Angle.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&Data.Location, sizeof(Data.Location));
  }
  SaveHandle(apSaveGameBuffer, hActor);
  SaveHandle(apSaveGameBuffer, hTarget);
  apSaveGameBuffer->SaveFormID(uiTargetID, 0);
  apSaveGameBuffer->SaveData(&TargetLocation, sizeof(TargetLocation));
  apSaveGameBuffer->SaveData(&fDistance, sizeof(fDistance));
  apSaveGameBuffer->SaveData(&fActorSize, sizeof(fActorSize));
  apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
  apSaveGameBuffer->SaveData(&uiGoalLocationIndex, sizeof(uiGoalLocationIndex));
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
