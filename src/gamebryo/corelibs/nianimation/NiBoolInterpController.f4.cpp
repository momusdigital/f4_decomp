// Functions of gamebryo/corelibs/nianimation/NiBoolInterpController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141c556c0  gamebryo/corelibs/nianimation/NiBoolInterpController.cpp:31
// src: PC_PDB_2019 0x141c556c0
class NiBoolInterpolator;
class MemoryManager {
  friend class NiBoolInterpolator;
protected:
  static void UpdateInitState(char* buf, unsigned* fence);
public:
  void* Allocate(unsigned __int64 size, unsigned align, bool aligned);
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class NiInterpolator { public: virtual void Dummy(); };
class NiBoolInterpolator : public NiInterpolator {
public:
  NiBoolInterpolator(bool b);
  static void* operator new(unsigned __int64 size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
  }
  char pad[0x28];
};
class NiBoolInterpController {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void GetBoolValue(bool* out);
  virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex);
};
NiInterpolator* NiBoolInterpController::CreatePoseInterpolator(unsigned short usIndex)
{
  bool bValue;
  GetBoolValue(&bValue);
  return new NiBoolInterpolator(bValue);
}
