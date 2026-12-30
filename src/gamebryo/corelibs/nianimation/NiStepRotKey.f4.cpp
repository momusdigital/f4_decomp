// Functions of gamebryo/corelibs/nianimation/NiStepRotKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include "shared/NiAnimationKey.h"

// @f4 0x141c51d30  gamebryo/corelibs/nianimation/NiStepRotKey.cpp:52
namespace ns_NiStepRotKey_CreateArray {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
void NiQuaternion_ctor(void* self, float a, float b, float c, float d) throw();

struct Inner
{
    float v[4];
    Inner() throw() { NiQuaternion_ctor(this, 0.0f, 0.0f, 0.0f, 0.0f); }
};

struct Entry
{
    float value;
    Inner inner;
    Entry() throw() : value(-1.0f) {}
    ~Entry() throw() {}

    static void* operator new[](size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
};

Entry* NiStepRotKey_CreateArray(uint32_t uiNumKeys) throw()
{
    return new Entry[uiNumKeys];
}
}   // namespace ns_NiStepRotKey_CreateArray

// @f4 0x141c51e60  gamebryo/corelibs/nianimation/NiStepRotKey.cpp:75
namespace ns_NiStepRotKey_Insert {
class NiAnimationKey;

extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern bool NiAnimationKey_OkayToInsert(float fTime, class NiAnimationKey const *pkKeys,
                          unsigned int uiNumKeys, unsigned int &uiInsertAt,
                          unsigned char ucSize);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
inline MemoryManager *KeyMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
class NiAnimationKey {
public:
  float m_fTime;
  NiAnimationKey() : m_fTime(-1.0f) {}
  ~NiAnimationKey() {}
  static void *operator new[](size_t size) throw() {
    return MemoryManager_Allocate(KeyMemoryManager(), size, 0, false);
  }
  static void operator delete[](void *block) {
    MemoryManager_Deallocate(KeyMemoryManager(), block, false);
  }
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion() {}
  NiQuaternion(float w, float x, float y, float z);
};
class NiRotKey : public NiAnimationKey {
public:
  NiQuaternion m_kQuat;
  NiRotKey() : m_kQuat(0, 0, 0, 0) {}
};
extern NiQuaternion NiRotKey_GenInterpDefault(float, NiRotKey *, int, unsigned,
                                  unsigned char);
extern void NiRotKey_FillDerivedVals(NiAnimationKey *, unsigned, unsigned char);
class NiStepRotKey : public NiRotKey {

protected:
  static bool Insert(float fTime, NiAnimationKey *&pkKeys, unsigned &uiNumKeys);
};
// src: PC_PDB_2019 0x141c51e60
bool NiStepRotKey::Insert(float fTime, NiAnimationKey *&pkKeys,
                          unsigned &uiNumKeys) {
  NiStepRotKey *keys = static_cast<NiStepRotKey *>(pkKeys);
  unsigned uiInsertAt;
  if (NiAnimationKey_OkayToInsert(fTime, keys, uiNumKeys, uiInsertAt, sizeof(NiStepRotKey))) {
    NiStepRotKey *newKeys = new NiStepRotKey[uiNumKeys + 1];
    memcpy_s(newKeys, (uiNumKeys + 1) * unsigned(sizeof(NiStepRotKey)), keys,
             uiInsertAt * sizeof(NiStepRotKey));
    if (uiNumKeys > uiInsertAt) {
      unsigned tailSize =
          (uiNumKeys - uiInsertAt) * unsigned(sizeof(NiStepRotKey));
      memcpy_s(newKeys + (uiInsertAt + 1), tailSize, keys + uiInsertAt,
               tailSize);
    }
    NiQuaternion kQ =
        NiRotKey_GenInterpDefault(fTime, keys, ::NiAnimationKey::STEPKEY, uiNumKeys, sizeof(NiStepRotKey));
    auto &key = newKeys[uiInsertAt];
    key.m_fTime = fTime;
    key.m_kQuat = kQ;
    ++uiNumKeys;
    delete[] keys;
    pkKeys = newKeys;
    NiRotKey_FillDerivedVals(newKeys, uiNumKeys, sizeof(NiStepRotKey));
    return true;
  }
  return false;
}
}   // namespace ns_NiStepRotKey_Insert
