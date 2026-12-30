#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include "types/BGSScenePhase.h"

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg) throw();
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T> void SaveData(const T *apData, unsigned auiSize, unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = uiBufferPosition + sizeof(T);
      if (end > uiBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = value;
      uiBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *const &value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }

};
template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray : public Alloc, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
};
class BGSSceneAction {
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual unsigned GetType() const;
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void SaveGame(BGSSaveFormBuffer*);
};
class BGSScene : public TESForm {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    void* keywordInterface;
    unsigned m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned> ActorsA, ActorFlagsA, ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    char sceneState[0x20];
    unsigned iSpeakerID, iCurrentActivePhase, iStartPhase;
    float fRandomSceneTimer, fMaxREFDistanceCenter;
    ObjectHandle hTargetRef;
    bool bShouldNotRotateToTrack;
};

// src: PC_PDB_2019 0x14058e710
void BGSScene::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&iCurrentActivePhase, sizeof(iCurrentActivePhase));
    unsigned uisize = ActionsA.size;
    apSaveGameBuffer->SaveData(&uisize, sizeof(uisize));
    for (unsigned i = 0; i < uisize; ++i) {
        unsigned uiloadtype = ActionsA[i]->GetType();
        apSaveGameBuffer->SaveData(&uiloadtype, sizeof(uiloadtype));
        ActionsA[i]->SaveGame(apSaveGameBuffer);
    }
    uisize = PhasesA.size;
    apSaveGameBuffer->SaveData(&uisize, sizeof(uisize));
    for (unsigned i = 0; i < uisize; ++i) PhasesA[i]->SaveGame(apSaveGameBuffer);
    unsigned flags = m_uFlags;
    apSaveGameBuffer->SaveData(&flags, sizeof(flags));
    apSaveGameBuffer->SaveData(&iSpeakerID, sizeof(iSpeakerID));
    {
        NiPointer<TESObjectREFR> target;
        ObjectHandle handle(hTargetRef);
        BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(handle, target);
        apSaveGameBuffer->SaveFormID(target.ptr, 0);
    }
    apSaveGameBuffer->SaveData(&bShouldNotRotateToTrack, sizeof(bShouldNotRotateToTrack));
}
