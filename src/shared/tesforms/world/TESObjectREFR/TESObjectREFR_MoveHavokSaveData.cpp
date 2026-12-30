#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "NiTransform.h"
#include <xmmintrin.h>

extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct __declspec(align(16)) PackedVector {
  float cells[4];
  PackedVector(__m128 v) { _mm_store_ps(cells, v); }
  operator __m128() const { return _mm_load_ps(cells); }
};

static inline PackedVector Rotate(const NiMatrix3 &rotation, const __m128 &v) {
  PackedVector c = _mm_load_ps(rotation.m_pEntry[2].m_pt);
  PackedVector b = _mm_load_ps(rotation.m_pEntry[1].m_pt);
  PackedVector a = _mm_load_ps(rotation.m_pEntry[0].m_pt);
  __m128 xy =
      _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), b), _mm_mul_ps(_mm_shuffle_ps(v, v, 0), a));
  return _mm_add_ps(xy, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), c));
}

class NiQuaternion {
public:
  void ToRotation(NiMatrix3 &rot) const;
  void FromRotation(const NiMatrix3 &rot);
  float w, x, y, z;
};

static inline NiTransform Compose(const NiTransform &lhs, const NiTransform &rhs) {
  NiTransform result;
  result.m_fScale = 1.0f;
  NiMatrix3 product;
  __m128 origin = _mm_load_ps(&lhs.m_Translate.x);
  __m128 row0 = _mm_load_ps(rhs.m_Rotate.m_pEntry[0].m_pt);
  __m128 row1 = _mm_load_ps(rhs.m_Rotate.m_pEntry[1].m_pt);
  NiMatrix3 rotation = lhs.m_Rotate;
  __m128 c = _mm_load_ps(rotation.m_pEntry[2].m_pt);
  __m128 b = _mm_load_ps(rotation.m_pEntry[1].m_pt);
  __m128 a = _mm_load_ps(rotation.m_pEntry[0].m_pt);
  PackedVector x = _mm_shuffle_ps(row0, row0, 0);
  PackedVector xAxis = _mm_mul_ps(x, a);
  PackedVector y = _mm_shuffle_ps(row0, row0, 0x55);
  __m128 xy = _mm_add_ps(_mm_mul_ps(y, b), xAxis);
  PackedVector firstRow = _mm_add_ps(xy, _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0xaa), c));
  _mm_store_ps(product.m_pEntry[0].m_pt, firstRow);
  _mm_store_ps(product.m_pEntry[1].m_pt, Rotate(rotation, row1));
  _mm_store_ps(product.m_pEntry[2].m_pt,
               Rotate(rotation, _mm_load_ps(rhs.m_Rotate.m_pEntry[2].m_pt)));
  __m128 rotated = Rotate(rotation, _mm_load_ps(&rhs.m_Translate.x));
  __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
  __m128 translation = _mm_and_ps(origin, DirectX_g_XMMask3);
  __m128 w = _mm_and_ps(_mm_load_ps(&rhs.m_Translate.x), DirectX_g_XMMaskW);
  __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
  __m128 composed = _mm_or_ps(w, xyz);
  PackedVector out = _mm_add_ps(_mm_mul_ps(composed, factor), translation);
  _mm_store_ps(&result.m_Translate.x, out);
  result.m_Rotate = product;
  return result;
}

struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  explicit BSAutoReadLock(BSReadWriteLock *lock) : pLock(lock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
};

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class BGSLoadGameSubBuffer {
public:
  BGSLoadGameSubBuffer(BGSSaveFormBuffer &arBuffer);
  void CreateLoadFormData(BGSLoadFormBuffer &arBuffer, TESForm *apForm);
  char *pBuffer;
};

class ExtraSavedHavokData : public BSExtraData {
public:
  void DeleteBuffer();
  BGSLoadGameSubBuffer Buffer;
};

class BSExtraData;
class BaseExtraList {
public:
  BSExtraData *GetExtraData(unsigned char acType) const;
  BSExtraData* pHead;
  void *pTail;
  void *pFlags;
};
class ExtraDataList {
public:
  void SetSavedHavokData(const BGSLoadGameSubBuffer &arBuffer);
  ExtraSavedHavokData *GetSavedHavokData() {
    BSAutoReadLock lock(&ExtraRWLock);
    return static_cast<ExtraSavedHavokData *>(ExtraData.GetExtraData(0x3c));
  }
  void *refCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
};

class BGSLoadGameBuffer {
public:
  BGSLoadGameBuffer();
  virtual ~BGSLoadGameBuffer();
  void LoadDataEndian(void *apData, unsigned auiSize, unsigned auiElementSize);
  unsigned LoadVariableSizedValue();
  char loadState[0x20];
};
class BGSLoadFormData {
public:
  BGSLoadFormData();
  char formState[0x28];
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};

class BGSChangeFlags {
public:
  BGSChangeFlags(unsigned f) : uiFlags(f) {}
  unsigned uiFlags;
};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveVariableSizedValue(unsigned aiVariableValue);
  template <class T> void SaveData(T aData) {
    unsigned end = uiBufferPosition + sizeof(T);
    if (end > uiBufferSize)
      ExpandBuffer(end);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aData;
    uiBufferPosition = end;
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
  BGSSaveFormBuffer();
  void SetHeader(unsigned aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType,
                 unsigned char acVersion);
  char header[0x10];
  TESForm *pForm;
};

class BGSSaveLoadManager {
public:
  unsigned char GetMinorVersion();
};
extern BGSSaveLoadManager *pSaveLoadManager;

class ScrapHeap {
public:
  void *Allocate(uint64_t aSize, uint64_t aAlignment);
  void Deallocate(void *apMem);
};

static inline void InitHeader(BGSSaveFormBuffer &buffer, unsigned aiFormID,
                              unsigned char acFormType) {
  buffer.SetHeader(aiFormID, BGSChangeFlags(4), static_cast<ENUM_FORM_ID>(acFormType),
                   pSaveLoadManager->GetMinorVersion());
}

struct HavokSaveEntry {
  NiPoint3 kPosition;
  NiQuaternion kRotation;
  NiPoint3 kLinearVelocity;
  NiPoint3 kAngularVelocity;
  unsigned char cMotionType;
  bool bHasTransform;
  bool bHasVelocity;
  bool bHasMotionType;
};

// TESObjectREFR::MoveHavokSaveData reads the form and extra list from the first argument.
// The shared class lacks this member, so make its receiver explicit.
// src: PC_PDB_2019 0x1403f2060
void MoveHavokSaveData(TESObjectREFR *self, const NiPoint3 &arNewPos, const NiPoint3 &arNewAng) {
  ExtraSavedHavokData *savedHavokData = self->spExtraList.pPtr->GetSavedHavokData();
  if (!savedHavokData)
    return;

  NiTransform deltaTransf;
  deltaTransf.m_fScale = 1.0f;
  NiPoint3 deltaPos = arNewPos - self->data.Location;
  NiPoint3 deltaAng = arNewAng - self->data.Angle;
  deltaTransf.m_Translate = deltaPos;
  deltaTransf.m_Rotate.FromEulerAnglesZXY(deltaAng.z, deltaAng.x, deltaAng.y);
  deltaTransf.m_fScale = 1.0f;

  unsigned char csaveDataFlags = 0;
  float fpitch = 0.0f;
  float froll = 0.0f;
  unsigned count;
  HavokSaveEntry *entries;
  {
    BGSLoadFormBuffer lfb;
    savedHavokData->Buffer.CreateLoadFormData(lfb, self);
    lfb.LoadDataEndian(&csaveDataFlags, 1, 1);
    count = lfb.LoadVariableSizedValue();
    if (csaveDataFlags & 0x10) {
      lfb.LoadDataEndian(&fpitch, 4, 4);
      lfb.LoadDataEndian(&froll, 4, 4);
    }
    entries =
        static_cast<HavokSaveEntry *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(
            sizeof(HavokSaveEntry) * count, 8));
    memset(entries, 0, sizeof(HavokSaveEntry) * count);

    unsigned char cflags = csaveDataFlags;
    for (unsigned i = 0; i < count; ++i) {
      if (cflags & 2) {
        cflags &= ~2;
      } else {
        lfb.LoadDataEndian(&entries[i].kPosition, 12, 4);
        lfb.LoadDataEndian(&entries[i].kRotation, 16, 4);
        entries[i].bHasTransform = true;
      }
      unsigned char velocityFlag = cflags & 1;
      if (cflags & 4) {
        lfb.LoadDataEndian(&entries[i].cMotionType, 1, 1);
        entries[i].bHasMotionType = true;
        velocityFlag = 0;
      }
      if (velocityFlag) {
        lfb.LoadDataEndian(&entries[i].kLinearVelocity, 12, 4);
        lfb.LoadDataEndian(&entries[i].kAngularVelocity, 12, 4);
        entries[i].bHasVelocity = true;
      }
    }
  }

  for (unsigned i = 0; i < count; ++i) {
    if (entries[i].bHasTransform && !(entries[i].cMotionType & 4)) {
      NiTransform currentTransf;
      currentTransf.m_fScale = 1.0f;
      currentTransf.m_Translate = entries[i].kPosition;
      entries[i].kRotation.ToRotation(currentTransf.m_Rotate);
      currentTransf.m_fScale = 1.0f;
      NiTransform newTransf = Compose(deltaTransf, currentTransf);
      entries[i].kPosition = newTransf.m_Translate;
      entries[i].kRotation.FromRotation(newTransf.m_Rotate);
    }
  }

  {
    BGSSaveFormBuffer saveFormBuffer;
    InitHeader(saveFormBuffer, self->iFormID, self->cFormType);
    saveFormBuffer.pForm = self;
    saveFormBuffer.SaveData(csaveDataFlags);
    saveFormBuffer.SaveVariableSizedValue(count);
    if (csaveDataFlags & 0x10) {
      saveFormBuffer.SaveData(fpitch);
      saveFormBuffer.SaveData(froll);
    }
    for (unsigned i = 0; i < count; ++i) {
      if (entries[i].bHasTransform) {
        saveFormBuffer.SaveData(entries[i].kPosition);
        saveFormBuffer.SaveData(entries[i].kRotation);
      }
      if (entries[i].bHasMotionType)
        saveFormBuffer.SaveData(entries[i].cMotionType);
      if (entries[i].bHasVelocity) {
        saveFormBuffer.SaveData(entries[i].kLinearVelocity);
        saveFormBuffer.SaveData(entries[i].kAngularVelocity);
      }
    }

    BGSLoadGameSubBuffer subBuffer(saveFormBuffer);
    savedHavokData->DeleteBuffer();
    self->spExtraList.pPtr->SetSavedHavokData(subBuffer);
  }
  MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(entries);
}
