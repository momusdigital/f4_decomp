// Functions of shared/misc/BGSConstructFormsInAllFilesMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"

// @f4 0x140179590  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1381
namespace ns_BGSConstructFormsInAllFilesMap_InitConstructedForm {
class TESObjectREFR;
class Actor;

enum PROCESS_TYPE {};

extern void *operator_new(unsigned __int64 aSize) throw();
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern const float real_3c23d70a;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class TESForm {
public:
  virtual ~TESForm();
  virtual void form01();
  virtual void form02();
  virtual void form03();
  virtual void form04();
  virtual void form05();
  virtual void form06();
  virtual void form07();
  virtual void form08();
  virtual void form09();
  virtual void form0a();
  virtual void form0b();
  virtual void form0c();
  virtual void form0d();
  virtual void form0e();
  virtual void form0f();
  virtual void form10();
  virtual void form11();
  virtual void form12();
  virtual void form13();
  virtual void form14();
  virtual void form15();
  virtual void form16();
  virtual void form17();
  virtual void form18();
  virtual void form19();
  virtual void form1a();
  virtual void form1b();
  virtual void form1c();
  virtual void form1d();
  virtual void form1e();
  virtual void form1f();
  virtual void form20();
  virtual void form21();
  virtual void form22();
  virtual void form23();
  virtual void form24();
  virtual void form25();
  virtual void form26();
  virtual void form27();
  virtual void form28();
  virtual void form29();
  virtual void form2a();
  virtual void form2b();
  virtual void form2c();
  virtual void form2d();
  virtual void form2e();
  virtual void form2f();
  virtual void form30();
  virtual void form31();
  virtual void form32();
  virtual TESObjectREFR *AsReference();

  char sourceFiles[8];
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;

  bool GetFlag(unsigned int bit) const { return ((formFlags >> bit) & 1) != 0; }
};

class TESBoundObject : public TESForm {
public:
  char boundData[0x4c];
  float fScale;
};

class TESActorBaseData {
public:
  virtual void abd00();
  virtual void abd01();
  virtual void abd02();
  virtual void abd03();
  virtual void abd04();
  virtual void abd05();
  virtual void abd06();
  virtual void InitAfterLoad(bool);
};

class TESActorBase : public TESForm {
public:
  char baseData[0x48];
};

class TESNPC : public TESActorBase, public TESActorBaseData {};

class TESObjectREFR : public TESForm {
public:
  virtual void refr34();
  virtual void refr35();
  virtual void refr36();
  virtual void refr37();
  virtual void refr38();
  virtual void refr39();
  virtual void refr3a();
  virtual void refr3b();
  virtual void refr3c();
  virtual void refr3d();
  virtual void refr3e();
  virtual void refr3f();
  virtual void refr40();
  virtual void refr41();
  virtual void refr42();
  virtual void refr43();
  virtual void refr44();
  virtual void refr45();
  virtual void refr46();
  virtual void refr47();
  virtual void refr48();
  virtual void refr49();
  virtual void refr4a();
  virtual void refr4b();
  virtual void refr4c();
  virtual void refr4d();
  virtual void refr4e();
  virtual void refr4f();
  virtual void refr50();
  virtual void refr51();
  virtual void refr52();
  virtual void refr53();
  virtual void refr54();
  virtual void refr55();
  virtual void refr56();
  virtual void refr57();
  virtual void refr58();
  virtual void refr59();
  virtual void refr5a();
  virtual void refr5b();
  virtual void refr5c();
  virtual void refr5d();
  virtual void refr5e();
  virtual void refr5f();
  virtual void refr60();
  virtual void refr61();
  virtual void refr62();
  virtual void refr63();
  virtual void refr64();
  virtual void refr65();
  virtual void refr66();
  virtual void refr67();
  virtual void refr68();
  virtual void refr69();
  virtual void refr6a();
  virtual void refr6b();
  virtual void refr6c();
  virtual void refr6d();
  virtual void refr6e();
  virtual void refr6f();
  virtual void refr70();
  virtual void refr71();
  virtual void refr72();
  virtual void refr73();
  virtual void refr74();
  virtual void refr75();
  virtual void refr76();
  virtual void refr77();
  virtual void refr78();
  virtual void refr79();
  virtual void refr7a();
  virtual void refr7b();
  virtual void refr7c();
  virtual void refr7d();
  virtual void refr7e();
  virtual void refr7f();
  virtual void refr80();
  virtual void refr81();
  virtual void refr82();
  virtual void refr83();
  virtual void refr84();
  virtual void refr85();
  virtual void refr86();
  virtual void refr87();
  virtual void ResetProcess(bool, bool);
  virtual void refr89();
  virtual void refr8a();
  virtual void refr8b();
  virtual TESBoundObject *GetObjectReference() const;

  float GetScale() const throw();
  void SetScale(float afNewscale) throw();

  char refrData[0xe8];
  unsigned short usRefScale;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class AIProcess {
public:
  char data[0xe8];
  AIProcess() throw();
  ~AIProcess() throw();
  static void *operator new(size_t size) throw() { return operator_new(size); }
  static void operator delete(void *apMem) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), apMem, false);
  }
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x110];
  AIProcess *currentProcess;

  PROCESS_TYPE GetCurrentProcessType() const throw();
  ActorHandle GetActorHandle() throw();
};

class ProcessLists {
public:
  void RemoveReference(ActorHandle ahActor, PROCESS_TYPE aWhichList) throw();
  void AddActorToTempChangeList(Actor *apActor) throw();
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;

struct ConstructFormData {
  TESForm *pForm;
};

class BGSConstructFormsInAllFilesMap {
public:
  static void InitConstructedForm(const ConstructFormData &arFormData, bool abStillLoading);
};

// src: PC_PDB_2019 0x140179590
void BGSConstructFormsInAllFilesMap::InitConstructedForm(const ConstructFormData &arFormData, bool abStillLoading) {
  TESObjectREFR *pRef = arFormData.pForm->AsReference();
  if (pRef) {
    TESBoundObject *pBase = pRef->GetObjectReference();
    if (pBase) {
      float fBaseScale = pBase->fScale;
      if (fBaseScale != pRef->GetScale())
        pRef->SetScale(pRef->usRefScale * real_3c23d70a);
    }
    if (!abStillLoading)
      pRef->formFlags &= ~0x200000;
    Actor *pActor = pRef->formType == 0x41 ? static_cast<Actor *>(pRef) : 0;
    if (pActor) {
      if (pActor->GetFlag(11) || pActor->GetFlag(5)) {
        ProcessLists *pLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
        pLists->RemoveReference(pActor->GetActorHandle(), pActor->GetCurrentProcessType());
        pActor->ResetProcess(false, true);
        AIProcess *pProcess = pActor->currentProcess;
        pActor->currentProcess = 0;
        delete pProcess;
      } else if (!pActor->currentProcess) {
        pActor->currentProcess = new AIProcess;
        BSTSingletonSDMBase_pinstanceS_ProcessLists->AddActorToTempChangeList(pActor);
      }
    }
  } else {
    if (arFormData.pForm->formType == 0x2d) {
      TESActorBaseData *pData = static_cast<TESNPC *>(arFormData.pForm);
      pData->InitAfterLoad(false);
    }
  }
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_InitConstructedForm
