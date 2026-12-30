// Functions of game/interface/companionapp/commands/FastTravelCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "TESObjectREFR.h"

// @f4 0x1409f8790  game/interface/companionapp/commands/FastTravelCommand.cpp:75
namespace ns_FastTravelCommand_DoExecute {
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char *apBuffer, unsigned int *apInitFence);

inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *(MemoryManager *)&MemoryManager_Instance_cbuffer;
}


template <class T, int N, class Policy> class BSStringT {
public:
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() {
    T *pData = pString;
    if (pData)
      GetMemoryManager().Deallocate(pData, false);
  }

  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <unsigned int A, unsigned int B> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iHandle(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &arOther)
      : iHandle(arOther.iHandle) {}
  unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


extern "C" BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

class PipboyMapData {
public:
  BSPointerHandle<TESObjectREFR> GetTravelLocationRefr(unsigned int auiMarkerId) const;
};

class PipboyDataManager {
public:
  char pad0[0x7f0];
  PipboyMapData MapData;
};

extern "C" PipboyDataManager *BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

class PlayerCharacter {
public:
  void QueueFastTravel(BSPointerHandle<TESObjectREFR> ahTarget, bool abAllowAutoSave);
};

extern "C" PlayerCharacter *pPlayer_2;

class PipboyCommandResult {
public:
  virtual ~PipboyCommandResult();

  static void *operator new(size_t aSize) {
    return GetMemoryManager().Allocate(aSize, 0, false);
  }
  static void operator delete(void *apMemory) {
    GetMemoryManager().Deallocate(apMemory, false);
  }

  const unsigned int uiCommandId;
  const bool bSucceeded;
  const bool bShouldReply;
};

class FastTravelCommandResult : public PipboyCommandResult {
public:
  FastTravelCommandResult(unsigned int auiCommandId, bool abSucceeded,
                          bool abShouldReply, const BSString &arError);
  char pad10[0x18];
};

class PipboyCommand {
public:
  virtual ~PipboyCommand();
  virtual const PipboyCommandResult *DoExecute() = 0;

  unsigned int uiCommandId;
  char padC[0x1c];
};

class FastTravelCommand : public PipboyCommand {
public:
  virtual const PipboyCommandResult *DoExecute();

  unsigned int uiMarkerId;
};

// src: PC_PDB_2019 0x1409f8790
const PipboyCommandResult *FastTravelCommand::DoExecute() {
  BSPointerHandle<TESObjectREFR> locationHandle =
      BSTSingletonSDMBase_pinstanceS_PipboyDataManager->MapData.GetTravelLocationRefr(uiMarkerId);
  if (locationHandle.iHandle != BSUntypedPointerHandle_21_5_hNull.iHandle)
    pPlayer_2->QueueFastTravel(locationHandle, true);
  return new FastTravelCommandResult(uiCommandId, true, true, BSString());
}
}   // namespace ns_FastTravelCommand_DoExecute

// @f4 0x1409f8910  game/interface/companionapp/commands/FastTravelCommand.cpp:109
namespace ns_CheckHardcoreFastTravelCommand_DoExecute {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void FreeHeapMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

class BSStringT
{
public:
    BSStringT() : data(0), size(0), capacity(0) {}
    ~BSStringT()
    {
        if (data)
            FreeHeapMemory(data);
    }

    void Set(const char* text, uint32_t maxLength);

    char* data;
    uint16_t size;
    uint16_t capacity;
};

extern const char* sNoFastTravelSurvivalModeOfferToPlaceMarker_uValue_str;

bool nsPipboyMenu_CheckHardcoreFastTravel(uint32_t formID);

class FastTravelCommandResult
{
public:
    FastTravelCommandResult* FastTravelCommandResult_ctor(uint32_t commandID, bool succeeded, bool allowed, const BSStringT& message);
};

class CheckHardcoreFastTravelCommand
{
public:
    FastTravelCommandResult* DoExecute();

    void* vtable;
    uint32_t uiId;
    uint32_t unk0C;
    uint64_t pValidationResult;
    uint64_t pExecutionResult;
    uint64_t unk20;
    uint32_t uiMarkerId;
};

FastTravelCommandResult* CheckHardcoreFastTravelCommand::DoExecute()
{
    BSStringT fastTravelFailureMessage;
    bool allowed = nsPipboyMenu_CheckHardcoreFastTravel(uiMarkerId);
    if (!allowed)
        fastTravelFailureMessage.Set(sNoFastTravelSurvivalModeOfferToPlaceMarker_uValue_str, 0);
    FastTravelCommandResult* result = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
    if (memory)
        result = static_cast<FastTravelCommandResult*>(memory)->FastTravelCommandResult_ctor(uiId, true, allowed, fastTravelFailureMessage);
    return result;
}
}   // namespace ns_CheckHardcoreFastTravelCommand_DoExecute
