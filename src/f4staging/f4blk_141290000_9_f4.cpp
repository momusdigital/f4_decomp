// src/f4staging/f4blk_141290000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1412999d0
namespace f4m_1412999d0 {
// src: PC_PDB_2019 0x1412999d0

class BGSLocation;
class TESLoadScreen;
class NiAVObject;
class BGSModelMaterialSwap;

extern "C" bool DAT_1458df4c2;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct BSIntrusiveRefCounted {
    void IncRefCount() {
        _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount));
    }
    uint32_t DecRefCount() {
        return static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)));
    }

    uint32_t uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObj) {
        apObj->IncRefCount();
    }
    template <class T>
    static void Release(T* apObj) {
        if (apObj->DecRefCount() == 0) {
            typedef T ElementType;
            apObj->~ElementType();
            MemoryManager::Instance().Deallocate(apObj, false);
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apObj) : pPtr(apObj) {
        if (pPtr) {
            RefManager::Acquire(pPtr);
        }
    }
    ~BSTSmartPointer() {
        if (pPtr) {
            RefManager::Release(pPtr);
        }
    }

    T* pPtr;
};

template <class T>
class NiPointer {
public:
    operator T*() const {
        return m_pObject;
    }

    T* m_pObject;
};

class NiAVObject {
public:
    uint64_t unk00[2];
};

class NiNode : public NiAVObject {
};

class VatsEffectTarget : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }
    static void operator delete(void* apPtr) {
        MemoryManager::Instance().Deallocate(apPtr, false);
    }

    VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    uint32_t unk04;
    uint64_t unk08[20];
};

class VatsEffectControl {
public:
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
    static void Disable(bool abDisable);
};

namespace UIUtils {
void PlayMenuSound(const char* apSoundName);
}

namespace BSResource {
class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT>
struct Entry : public EntryBase {
    Entry* pNext;
    DataT Data;
};

template <class EntryT>
class RHandleType {
public:
    EntryT* operator->() const {
        return pEntry;
    }

    EntryT* pEntry;
};
}

class GameMenuBase {
public:
    uint64_t unk00[28];
};

struct ProcessObjectsCheck {
    uint64_t unk00[2];
};

struct ImageSpaceLUTData {
    uint64_t unk00[14];
};

struct NiMatrix3 {
    float m[3][4];
};

struct NiPoint2 {
    float x;
    float y;
};

class LoadingMenu : public GameMenuBase {
protected:
    void ToggleHoloMode();

public:
    BGSLocation* pLoadLocation;
    TESLoadScreen* pArtScreen;
    ProcessObjectsCheck Upgrader;
    BSTArray<TESLoadScreen*> ValidScreensA;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode> > > hForegroundModel;
    NiAVObject* pZoomTarget;
    ImageSpaceLUTData LUT;
    uint32_t uiNumNonDefaultScreens;
    float fModelAggregateRotation;
    float fModelMinAggregateRotation;
    float fModelMaxAggregateRotation;
    float fFrameTimeDelta;
    float CurrentZoom;
    float MinZoom;
    float MaxZoom;
    float HorizontalBound;
    float VerticalBound;
    float VerticalBoundOffset;
    float unk452;
    float unk456;
    float unk460;
    NiMatrix3 InitialRotation;
    NiPoint2 CalcedPanMaxima;
    NiPoint2 CalcedPanMinima;
    uint64_t LastAdvanceMovieTime;
    uint64_t LastUserInteractTime;
    uint64_t LastPanTime;
    uint64_t LastRotationTime;
    uint64_t LastZoomTime;
    BSSoundHandle hRotationSoundLoop;
    BSSoundHandle hZoomSoundLoop;
    const BGSModelMaterialSwap* pModelMaterialSwap;
    NiPoint3 ModelInitialRotation;
    NiPoint3 ModelTranslationOffset;
    float ModelScale;
    uint32_t NumFrames;
    bool bLoadingIntoInterior;
    bool bMenuAdded;
    bool LeftButtonDown;
    bool RightButtonDown;
    bool AllowRotation;
    bool AutoRotate;
    bool AutoRotateInvert;
    bool HoloMode;
    bool bLoadScreenShown;
    bool LeftStickReady;
    bool RightStickReady;
    bool LeftStickWasPreviouslyActive;
    bool RightStickWasPreviouslyActive;
    bool ModelRequested;
    bool PCKeysDebounced;
};

void LoadingMenu::ToggleHoloMode() {
    if (hForegroundModel.pEntry) {
        uint32_t uiState = hForegroundModel->Ctrl & 0x70000000U;
        if (uiState == 0x30000000U || uiState == 0x40000000U) {
            HoloMode = !HoloMode;
            if (HoloMode) {
                BSTSmartPointer<VatsEffectTarget> spvatsTarget(new VatsEffectTarget(hForegroundModel->Data));
                VatsEffectControl::AddTarget(spvatsTarget);
                DAT_1458df4c2 = true;
                UIUtils::PlayMenuSound("UILoadScreenShaderEnter");
            } else {
                VatsEffectControl::Disable(true);
                DAT_1458df4c2 = false;
                UIUtils::PlayMenuSound("UILoadScreenShaderExit");
            }
        }
    }
}
}   // namespace f4m_1412999d0
