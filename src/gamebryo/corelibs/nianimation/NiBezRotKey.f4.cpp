// Functions of gamebryo/corelibs/nianimation/NiBezRotKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "shared/NiAnimationKey.h"

// @f4 0x141c4c730  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:154
namespace ns_NiBezRotKey_CreateFromStream {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, uint32_t, uint8_t) throw();
void NiQuaternion_ctor(void*, float, float, float, float) throw();
void NiRotKey_LoadBinary(void*, void*) throw();

struct NiStream;

struct NiQuaternion
{
    float w;
    float x;
    float y;
    float z;
    NiQuaternion() throw() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) throw()
    {
        NiQuaternion_ctor(this, fW, fX, fY, fZ);
    }
};

struct NiRotKey
{
    float m_fTime;
    NiQuaternion m_quat;
    NiRotKey() throw() : m_fTime(-1.0f), m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}
    void LoadBinary(NiStream& stream)
    {
        NiRotKey_LoadBinary(this, &stream);
    }
};

struct NiBezRotKey : NiRotKey
{
    NiQuaternion m_IntQuat;
    NiBezRotKey() throw() {}
    ~NiBezRotKey() throw() {}
    void* operator new[](size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer[0], &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer[0], size, 0, 0);
    }
};

NiBezRotKey* NiBezRotKey_CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiBezRotKey* pkKeys = new NiBezRotKey[uiNumKeys];
    for (unsigned int uiI = 0; uiI < uiNumKeys; ++uiI)
    {
        pkKeys[uiI].LoadBinary(stream);
    }
    return pkKeys;
}
}   // namespace ns_NiBezRotKey_CreateFromStream

// @f4 0x141c4c8e0  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:59
namespace ns_NiBezRotKey_CreateArray {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*) throw();

class NiQuaternion
{
public:
    float m_fW, m_fX, m_fY, m_fZ;
    NiQuaternion() throw() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) throw();
};

class NiAnimationKey
{
public:
    float m_fTime;
    NiAnimationKey() throw() : m_fTime(-1.0f) {}
};

class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_Quat;
    NiRotKey() throw() : m_Quat(0.0f, 0.0f, 0.0f, 0.0f) {}
};

class NiBezRotKey : public NiRotKey
{
public:
    NiQuaternion m_IntQuat;
    NiBezRotKey() throw() {}
    ~NiBezRotKey() throw() {}

    static void* operator new[](size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    static NiAnimationKey* CreateArray(unsigned int uiNumKeys) throw();
};

// src: PC_PDB_2019 0x141c4c8e0
NiAnimationKey* NiBezRotKey::CreateArray(unsigned int uiNumKeys) throw()
{
    return new NiBezRotKey[uiNumKeys];
}
}   // namespace ns_NiBezRotKey_CreateArray

// @f4 0x141c4ca10  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:110
namespace ns_NiBezRotKey_Insert {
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
extern void NiBezRotKey_FillDerivedVals(NiAnimationKey *, unsigned, unsigned char);
class NiBezRotKey : public NiRotKey {
  NiQuaternion m_IntQuat;

protected:
  static bool Insert(float fTime, NiAnimationKey *&pkKeys, unsigned &uiNumKeys);
};
// src: PC_PDB_2019 0x141c4ca10
bool NiBezRotKey::Insert(float fTime, NiAnimationKey *&pkKeys,
                         unsigned &uiNumKeys) {
  NiBezRotKey *keys = static_cast<NiBezRotKey *>(pkKeys);
  unsigned uiInsertAt;
  if (NiAnimationKey_OkayToInsert(fTime, keys, uiNumKeys, uiInsertAt, sizeof(NiBezRotKey))) {
    NiBezRotKey *newKeys = new NiBezRotKey[uiNumKeys + 1];
    memcpy_s(newKeys, (uiNumKeys + 1) * unsigned(sizeof(NiBezRotKey)), keys,
             uiInsertAt * sizeof(NiBezRotKey));
    if (uiNumKeys > uiInsertAt) {
      unsigned tailSize =
          (uiNumKeys - uiInsertAt) * unsigned(sizeof(NiBezRotKey));
      memcpy_s(newKeys + (uiInsertAt + 1), tailSize, keys + uiInsertAt,
               tailSize);
    }
    NiQuaternion kQ =
        NiRotKey_GenInterpDefault(fTime, keys, ::NiAnimationKey::BEZKEY, uiNumKeys, sizeof(NiBezRotKey));
    auto &key = newKeys[uiInsertAt];
    key.m_fTime = fTime;
    key.m_kQuat = kQ;
    ++uiNumKeys;
    delete[] keys;
    pkKeys = newKeys;
    NiBezRotKey_FillDerivedVals(newKeys, uiNumKeys, sizeof(NiBezRotKey));
    return true;
  }
  return false;
}
}   // namespace ns_NiBezRotKey_Insert
