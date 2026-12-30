// Functions of shared/fileio/ModelLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <math.h>
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"

// @f4 0x1400e1260  shared/fileio/ModelLoader.cpp:561
namespace ns_QueuedReference_AttachDistant3D {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
class NiPoint4 {
public:
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& p) { Set(p.x, p.y, p.z, p.w); return *this; }
    void Set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
    NiMatrix3& operator=(const NiMatrix3& rhs) {
        for (int i = 0; i < 3; ++i) m_pEntry[i] = rhs.m_pEntry[i];
        return *this;
    }
};
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiAVObject {
public:
    char sceneData[0x30];
    NiTransform m_kLocal;
};
class NiNode : public NiAVObject {};
class TESObjectCELL;
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
    char eventSources[0xb8 - 0x30];
public:
    TESObjectCELL* pParentCell;
    struct { float angle[4]; NiPoint3 Location; } data;
    NiMatrix3& GetOrientation(NiMatrix3&) const;
    float GetScale() const;
    void Set3DSimple(NiAVObject*, bool);
    void SetHasTemp3D(bool);
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    void Release() { if (ptr) ptr->Release(); }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
            previous.Release();
        }
    }
    void Set(T* value) {
        T* old = ptr;
        if (old != value) {
            if (value) value->IncRefCount();
            ptr = value;
            if (old) old->Release();
        }
    }
};
template<unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
    unsigned value;
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x14000ac90
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.ptr != 0;
  }
};

class QueuedReference;
class TES {
public:
    void AttachModel(TESObjectREFR*, TESObjectCELL*, QueuedReference*, bool, NiAVObject*);
};
extern TES* tes_2;
class Main { public: char threadState[0x40]; unsigned mainThreadID; };
extern Main* appMain;
extern __declspec(thread) unsigned etMemContextS;
class AutoMemoryContext {
    unsigned previous;
public:
    AutoMemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = previous; }
};
class IOTask {
public:
    virtual ~IOTask();
    char taskState[0x30 - 8];
    volatile long refCount;
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void Release() {
        long count = _InterlockedDecrement(&refCount);
        if (!count) delete this;
    }
};
class AttachDistant3DTask : public IOTask {
public:
    char attachData[0x50 - sizeof(IOTask)];
    AttachDistant3DTask(TESObjectREFR*, NiNode*) throw();
    void* operator new(size_t size) throw() { return MemoryManager::Instance().Allocate(size, 0, false); }
};
class IOManager {
public:
    class ProcessQueue { public: void Push(IOTask*); };
};
class ModelLoader {
    char loaderState[0x80];
public:
    IOManager::ProcessQueue AttachDistant3DTaskQueue;
};
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
class QueuedReference {
    char queuedModelData[0x308 - 8];
public:
    RefHandle hRef;
    NiAVObject* spCloned3D;
    NiPointer<AttachDistant3DTask> spAttachDistant3DTask;
    virtual void AttachDistant3D(NiNode* apNode);
};

// src: PC_PDB_2019 0x1400e1260
void QueuedReference::AttachDistant3D(NiNode* apNode)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(RefHandle(hRef), spref);
    if (spref) {
        apNode->m_kLocal.m_Translate = spref->data.Location;
        NiMatrix3 rot;
        apNode->m_kLocal.m_Rotate = spref->GetOrientation(rot);
        apNode->m_kLocal.m_fScale = fabsf(spref->GetScale());
        unsigned mainThreadID = appMain->mainThreadID;
        if (mainThreadID == GetCurrentThreadId()) {
            spref->Set3DSimple(apNode, true);
            tes_2->AttachModel(spref, spref->pParentCell, 0, false, 0);
            spref->SetHasTemp3D(true);
        } else {
            AutoMemoryContext context(0x56);
            spAttachDistant3DTask.Set(new AttachDistant3DTask(spref, apNode));
            BSTSingletonSDMBase_pinstanceS_ModelLoader->AttachDistant3DTaskQueue.Push(spAttachDistant3DTask);
            context.Restore();
        }
    }
    spref.Release();
}
}   // namespace ns_QueuedReference_AttachDistant3D
