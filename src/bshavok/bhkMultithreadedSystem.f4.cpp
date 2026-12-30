// Functions of bshavok/bhkMultithreadedSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "shared/BSEventFlag.h"
#include "types/hkThreadPool.h"

// @f4 0x141db8f30  bshavok/bhkMultithreadedSystem.cpp:275
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int manualReset, int initiallySignaled, const char*);

class ThreadPool
{
public:
	ThreadPool* bhkMultithreadedSystem_ctor();

	uint64_t pad00;                              // 0x00
	SettingT<INISettingCollection> iNumThreads;  // 0x08
	uint32_t field20;                            // 0x20
	uint64_t field28;                            // 0x28
	uint64_t field30;                            // 0x30
	void* event;                                 // 0x38
	uint64_t field40;                            // 0x40
};

extern ThreadPool* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;

ThreadPool* ThreadPool::bhkMultithreadedSystem_ctor()
{
	BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem = this;
	iNumThreads.SettingT<INISettingCollection>::SettingT("iNumThreads:HAVOK", 7);
	field20 = 0;
	field28 = 0;
	field30 = 0;
	event = CreateEventA(0, 0, 0, 0);
	field40 = 0;
	return this;
}

// @f4 0x141db92b0  bshavok/bhkMultithreadedSystem.cpp:379
struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) {
    etMemContextS = context;
  }
  ~ScopedMemoryContext() { etMemContextS = saved; }
  uint32_t saved;
};


namespace BSJobs {
class JobList {
public:
  static void operator delete(void *apMem) {
    MemoryManager::Instance().Deallocate(apMem, false);
  }
  ~JobList();
  void *impl;
};
}


class hkJobQueue {
public:
  static void operator delete(void *p, size_t size) {
    hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(size));
  }
  ~hkJobQueue();
  char data[0x350];
};

class bhkMultithreadedSystem {
public:
  void *singletonBase;
  SettingT<INISettingCollection> iNumThreads;
  unsigned int uiMTResourceOwner;
  hkJobQueue *pJobQueue;
  hkThreadPool *pJobThreadPool;
  BSEventFlag JobsComplete;
  BSJobs::JobList *pJobList;
  void QuitMTSystem();
};

// src: PC_PDB_2019 0x141db92b0
void bhkMultithreadedSystem::QuitMTSystem() {
  ScopedMemoryContext context(50);
  if (uiMTResourceOwner) {
    delete pJobQueue;
    pJobQueue = 0;
    if (pJobThreadPool)
      pJobThreadPool->removeReference();
    pJobThreadPool = 0;
    delete pJobList;
    pJobList = 0;
  }
  uiMTResourceOwner = 0;
}
