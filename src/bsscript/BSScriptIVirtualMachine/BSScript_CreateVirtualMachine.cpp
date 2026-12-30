#include "MemoryManager.h"
#include "BSScript_IVirtualMachine.h"
#include <intrin.h>

enum MEM_CONTEXT { MEM_CONTEXT_SCRIPT = 0x12 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
class AutoMemContext {
public:
  AutoMemContext(MEM_CONTEXT context, bool, const char *, int) : iOldMemContext(etMemContextS) {
    etMemContextS = context;
  }
  ~AutoMemContext() { etMemContextS = iOldMemContext; }

private:
  MEM_CONTEXT iOldMemContext;
};

template <> class BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> {
public:
  void reset(BSScript::IVirtualMachine *incoming) {
    BSScript::IVirtualMachine *previous = pPtr;
    if (incoming != previous) {
      if (incoming)
        _InterlockedIncrement(reinterpret_cast<long *>(&incoming->uiRefCount));
      pPtr = incoming;
      if (previous && _InterlockedDecrement(reinterpret_cast<long *>(&previous->uiRefCount)) == 0)
        delete previous;
    }
  }
  BSScript::IVirtualMachine *pPtr;
};

namespace BSScript {
struct IMemoryPagePolicy;
class IClientVM;
class IStackCallbackSaveInterface;
class IProfilePolicy;
class IVMObjectBindInterface {
public:
  virtual ~IVMObjectBindInterface();
};
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
};
class IVMDebugInterface {
public:
  virtual ~IVMDebugInterface();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface,
                       public IVMDebugInterface {
public:
  bool Initialize();
};
} // namespace Internal

// The constructor returns the constructed object in the integer return register.
extern Internal::VirtualMachine *BSScript_Internal_VirtualMachine_ctor(void *, BSScript::ErrorLogger &, BSScript::IMemoryPagePolicy &,
                                               BSScript::IObjectHandlePolicy &, BSScript::ObjectBindPolicy &,
                                               BSScript::IClientVM &, BSScript::IStackCallbackSaveInterface &,
                                               BSScript::IProfilePolicy *, BSScript::ISavePatcherInterface &);

// src: PC_PDB_2019 0x1426fd010
bool CreateVirtualMachine(BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &apNewVM,
                          IVMSaveLoadInterface *&apNewSaveLoadInterface,
                          IVMDebugInterface *&apNewDebugInterface, ErrorLogger &arkErrorLogger,
                          IMemoryPagePolicy &arkMemoryPagePolicy, IObjectHandlePolicy &arkObjectHandlePolicy,
                          ObjectBindPolicy &arkObjectBindPolicy, IClientVM &arkClientVM,
                          IStackCallbackSaveInterface &arkStackCallbackSaveInterface,
                          IProfilePolicy *apProfilePolicy, ISavePatcherInterface &arkSavePatcherInterface) {
  AutoMemContext context(MEM_CONTEXT_SCRIPT, false, 0, 0);
  bool success = true;
  void *storage = MemoryManager::Instance().Allocate(0xc080, 0, false);
  Internal::VirtualMachine *vm =
      storage ? BSScript_Internal_VirtualMachine_ctor(storage, arkErrorLogger, arkMemoryPagePolicy, arkObjectHandlePolicy,
                              arkObjectBindPolicy, arkClientVM, arkStackCallbackSaveInterface,
                              apProfilePolicy, arkSavePatcherInterface)
              : 0;
  if (!vm || !vm->Initialize())
    success = false;

  if (success) {
    apNewVM.reset(vm);
    apNewSaveLoadInterface = vm;
    apNewDebugInterface = vm;
  } else {
    apNewVM.reset(0);
    apNewSaveLoadInterface = 0;
    apNewDebugInterface = 0;
    delete vm;
  }
  return success;
}
} // namespace BSScript
