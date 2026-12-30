// Functions of bsshader/BSMaterialManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "BSTSingletonSDM.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include <windows.h>
#include "types/BSShaderMaterial.h"
#include "types/BSSafeSleep.h"

// @f4 0x14285fa50  bsshader/BSMaterialManager.cpp:88
namespace ns_BSMaterialManager_ctor {
class BSMaterialManager;
extern BSMaterialManager* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern bool bActive;
template<class T,class Op> struct BSTSDMTraits {typedef T Singleton;typedef Op Operations;static void Register(T* value){BSTSingletonSDMBase_pinstanceS_BSMaterialManager=value;}};
template<class Traits> struct BSTSingletonSDMBase:public Traits,public Traits::Operations {BSTSingletonSDMBase(){Traits::Register(static_cast<typename Traits::Singleton*>(this));}};
template<class T,template<class>class Op> class BSTSingletonSDM:public BSTSingletonSDMBase<BSTSDMTraits<T,Op<T> > > {};
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t,unsigned int,bool);
    static MemoryManager& GetInstance(){if(MemoryManager_Instance_uiinitFence!=2)UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer),&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer;}
protected:static void UpdateInitState(char*,unsigned int*);
};
template<class T> class BSTAtomicValue {
public:
    T Value;
    BSTAtomicValue(T value){SetValue(value);}
    typename std::remove_volatile<T>::type SetValue(const T& value){return Value=value;}
};
class BSMaterialManager:public BSTSingletonSDM<BSMaterialManager,BSTSingletonSDMOpStaticBuffer> {
public:
    BSShaderMaterial** ppTable;
    unsigned int TableSize,Active,MaxActive;
    BSTAtomicValue<unsigned int> UniqueCounter;
    BSTAtomicValue<volatile unsigned int> Ctrl;
    BSMaterialManager();
};
// src: PC_PDB_2019 0x14285fa50
BSMaterialManager::BSMaterialManager()
    :ppTable(static_cast<BSShaderMaterial**>(MemoryManager::GetInstance().Allocate(8192*sizeof(BSShaderMaterial*),0,false))),TableSize(8192),Active(0),MaxActive(5461),UniqueCounter(0),Ctrl(0) {
    memset(ppTable,0,TableSize*sizeof(*ppTable));
    bActive=true;
}
}   // namespace ns_BSMaterialManager_ctor

// @f4 0x14285fae0  bsshader/BSMaterialManager.cpp:97
extern unsigned char bActive;
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;

void BSMaterialManager_dtor()
{
    bActive = 0;
    BSTSingletonSDMBase_pinstanceS_BSMaterialManager = 0;
}

// @f4 0x14285fb00  bsshader/BSMaterialManager.cpp:119
namespace ns_BSMaterialManager_RegisterMaterial {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) { _InterlockedExchange((long *)&value, desired); }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
  virtual ~BSShaderMaterial();
  virtual BSShaderMaterial *Create() const;
  virtual void CopyMembers(const BSShaderMaterial *);
  virtual unsigned ComputeCRC32(unsigned, bool) const;
  virtual BSShaderMaterial *GetDefault() const;
  virtual unsigned GetType() const;
  void GetRegistrationPolicy(bool &forceUnique) const {
    switch (GetType()) {
    case 5:
      forceUnique = true;
      break;
    default:
      forceUnique = false;
      break;
    }
  }
  bool IsCopy(const BSShaderMaterial *) const;
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
  NiPoint2 kTexCoordOffset[2], kTexCoordScale[2];
  unsigned uiHashKey, uiUniqueCode;
};

extern BSShaderMaterial deadbeef;
extern bool bActive;
extern BSTAtomicValue<unsigned> BSMaterialManagerUtil_RegisterHits, BSMaterialManagerUtil_RegisterMisses;

class BSMaterialManager : public BSTSingletonSDM<BSMaterialManager, BSTSingletonSDMOpStaticBuffer> {
  BSShaderMaterial **ppTable;
  unsigned TableSize, Active, MaxActive;
  BSTAtomicValue<unsigned> UniqueCounter;
  BSTAtomicValue<volatile unsigned> Ctrl;

  static __forceinline BSShaderMaterial **AllocateTable(unsigned count) {
    MemoryManager &manager = MemoryManager::Instance();
    size_t bytes = size_t(count) * sizeof(BSShaderMaterial *);
    BSShaderMaterial **table = static_cast<BSShaderMaterial **>(manager.Allocate(bytes, 0, false));
    memset(table, 0, bytes);
    return table;
  }

  __forceinline void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned expected = Ctrl.value & 0x7fffffffu;
    unsigned observed = Ctrl.compareExchange(expected, expected + 1);
    while (observed != expected) {
      if (observed & 0x80000000u) {
        arSleeper.wait();
        expected = Ctrl.value;
      } else {
        expected = observed;
      }
      expected &= 0x7fffffffu;
      observed = Ctrl.compareExchange(expected, expected + 1);
    }
  }

  __forceinline bool TryWrite(BSSafeSleep &sleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      sleeper.wait();
    }
    return acquired;
  }

  __forceinline static unsigned FreeSlot(BSShaderMaterial **table, unsigned mask, unsigned key) {
    unsigned i = key & mask;
    while (table[i])
      i = (5 * i + 1) & mask;
    return i;
  }

  __forceinline BSShaderMaterial *RegisterImpl(BSShaderMaterial *apMaterial, bool &abForceUnique,
                                               bool abDefaultGlowmap) {
    BSShaderMaterial *result = 0;
    if (bActive && apMaterial) {
      const bool requested = abForceUnique;
      apMaterial->GetRegistrationPolicy(abForceUnique);
      abForceUnique |= requested;
      if (!abForceUnique) {
        if ((apMaterial->uiHashKey != ~0u && !apMaterial->uiUniqueCode) ||
            apMaterial == apMaterial->GetDefault()) {
          apMaterial->IncRef();
          result = apMaterial;
        } else {

          unsigned code = unsigned(abDefaultGlowmap) << 31;
          unsigned key = apMaterial->ComputeCRC32(code, false);
          BSSafeSleep sleeper;
          do {
            AcquireReadCtrl(sleeper);
            unsigned remaining = TableSize;
            unsigned mask = remaining - 1;
            unsigned empty = ~0u;
            bool done = false;
            unsigned i = key & mask;
            while (!done && remaining) {
              BSShaderMaterial *entry = ppTable[i];
              if (!entry) {
                if (empty == ~0u)
                  empty = i;
                done = true;
              } else if (entry == &deadbeef) {
                if (empty == ~0u)
                  empty = i;
              } else if (entry->uiHashKey == key) {
                done = entry->IsCopy(apMaterial);
                if (done) {
                  result = ppTable[i];
                  result->IncRef();
                  // Publish the reference before releasing the read lock.
                  _mm_mfence();
                  Ctrl.decrement();
                }
                BSMaterialManagerUtil_RegisterHits.increment();
              }
              i = (5 * i + 1) & mask;
              --remaining;
            }

            if (result)
              break;
            if (!TryWrite(sleeper))
              continue;
            BSMaterialManagerUtil_RegisterMisses.increment();
            if (Active == MaxActive) {
              unsigned count = TableSize << 1;
              BSShaderMaterial **table = AllocateTable(count);
              unsigned mask = count - 1;
              for (unsigned j = 0; j < TableSize; ++j) {
                BSShaderMaterial *old = ppTable[j];
                if (old)
                  table[FreeSlot(table, mask, old->uiHashKey)] = old;
              }
              i = FreeSlot(table, mask, key);
              result = apMaterial->Create();
              if (result) {
                result->CopyMembers(apMaterial);
                result->uiHashKey = key;
                result->uiUniqueCode = code;
                result->IncRef();
                table[i] = result;
                ++Active;
                TableSize = count;
                MaxActive = count * 2 / 3;
                BSShaderMaterial **old = ppTable;
                MemoryManager::Instance().Deallocate(old, false);
                ppTable = table;
              }
            } else {
              result = apMaterial->Create();
              if (result) {
                result->CopyMembers(apMaterial);
                result->uiHashKey = key;
                result->uiUniqueCode = code;
                result->IncRef();
                ppTable[empty] = result;
                ++Active;
              }
            }
            // Publish the table update before releasing the write lock.
            _mm_mfence();
            Ctrl.releaseWriter(0);
          } while (!result);
        }
      } else {
        result = apMaterial->Create();
        result->CopyMembers(apMaterial);
        result->uiHashKey = ~0u;
        result->uiUniqueCode = _InterlockedIncrement((long *)&UniqueCounter.value);
        result->IncRef();
      }
    }
    return result;
  }

public:
  BSShaderMaterial *RegisterMaterial(BSShaderMaterial *, bool, bool);
};

// src: PC_PDB_2019 0x14285fb00
BSShaderMaterial *BSMaterialManager::RegisterMaterial(BSShaderMaterial *apMaterial, bool abForceUnique,
                                                      bool abDefaultGlowmap) {
  return RegisterImpl(apMaterial, abForceUnique, abDefaultGlowmap);
}
}   // namespace ns_BSMaterialManager_RegisterMaterial

// @f4 0x14285ffa0  bsshader/BSMaterialManager.cpp:289
namespace ns_BSMaterialManager_UnregisterMaterial {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) { _InterlockedExchange((long *)&value, desired); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

class BSShaderMaterial {
public:
  virtual ~BSShaderMaterial();
  virtual BSShaderMaterial *Create() const;
  virtual void CopyMembers(const BSShaderMaterial *);
  virtual unsigned ComputeCRC32(unsigned, bool) const;
  virtual BSShaderMaterial *GetDefault() const;
  virtual unsigned GetType() const;
  long refs;
  float kTexCoordOffset[2][2], kTexCoordScale[2][2];
  unsigned uiHashKey, uiUniqueCode;
};
extern BSShaderMaterial deadbeef;
extern bool bActive;

class BSMaterialManager {
  char singleton;
  BSShaderMaterial **ppTable;
  unsigned TableSize, Active, MaxActive;
  unsigned UniqueCounter;
  BSTAtomicValue<volatile unsigned> Ctrl;

public:
  void UnregisterMaterial(BSShaderMaterial *apMaterial);
};

// src: PC_PDB_2019 0x14285ffa0
void BSMaterialManager::UnregisterMaterial(BSShaderMaterial *apMaterial) {
  if (!bActive)
    return;
  if (_InterlockedDecrement(&apMaterial->refs) != 0)
    return;
  if (apMaterial->uiHashKey == ~0u) {
    delete apMaterial;
    return;
  }
  BSSafeSleep sleeper;
  while (Ctrl.compareExchange(0, 0x80000000u) != 0)
    sleeper.wait();
  unsigned remaining = TableSize;
  unsigned mask = remaining - 1;
  unsigned i = apMaterial->uiHashKey & mask;
  unsigned found = ~0u;
  while (remaining && found == ~0u) {
    if (ppTable[i] == apMaterial)
      found = i;
    i = (5 * i + 1) & mask;
    --remaining;
  }
  if (apMaterial->refs == 0) {
    if (found != ~0u) {
      ppTable[found] = &deadbeef;
      --Active;
      _mm_mfence();
    }
    _mm_mfence();
    Ctrl.releaseWriter(0);
    delete apMaterial;
  } else {
    _mm_mfence();
    Ctrl.releaseWriter(0);
  }
}
}   // namespace ns_BSMaterialManager_UnregisterMaterial

// @f4 0x1428600e0  bsshader/BSMaterialManager.cpp:35
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void AcquireRead(volatile long* lock, uint32_t* spin)
{
    long cur = *lock;
    cur &= 0x7fffffff;
    for (;;)
    {
        long comparand = cur;
        long exchange = cur + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == cur)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = *spin;
            if (n < 10000)
            {
                *spin = n + 1;
                Sleep(0);
                cur = *lock;
            }
            else
            {
                Sleep(1);
                cur = *lock;
            }
        }
        else
        {
            cur = prev;
        }
        cur &= 0x7fffffff;
    }
}

// @f4 0x142860190  bsshader/BSMaterialManager.cpp:57
namespace ns_AcquireWrite {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSSafeSleep
{
public:
    void DoSleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    unsigned int uiCounter;
};

template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace {
// src: PC_PDB_2019 0x142860190
void AcquireWrite(BSTAtomicValue<volatile long>& aCtrl, BSSafeSleep& aSleeper)
{
    while (aCtrl.CompareExchange(0, static_cast<long>(0x80000000)) != 0)
        aSleeper.DoSleep();
}
}
}   // namespace ns_AcquireWrite

// @f4 0x142860210  bsshader/BSMaterialManager.cpp:64
namespace ns_TryPromoteToWriteOrReleaseRead {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

template <class T> struct BSTAtomicValue {
  volatile long value;
#ifdef __clang__
  bool CompareExchange(unsigned int aExpected, unsigned int aNew) {
#else
  bool CompareExchange(const volatile unsigned int& aExpected, const volatile unsigned int& aNew) {
#endif
    return (unsigned int)_InterlockedCompareExchange(&value, (long)aNew, (long)aExpected) == 1u;
  }
};

bool TryPromoteToWriteOrReleaseRead(BSTAtomicValue<unsigned int volatile>& aCtrl, BSSafeSleep& aSleeper)
{
  bool ok = aCtrl.CompareExchange(1u, 0x80000000u);
  if (!ok) {
    _InterlockedDecrement(&aCtrl.value);
    if (aSleeper.uiCounter < 10000) {
      aSleeper.uiCounter++;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
  return ok;
}
}   // namespace ns_TryPromoteToWriteOrReleaseRead
