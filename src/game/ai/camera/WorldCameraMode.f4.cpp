// Functions of game/ai/camera/WorldCameraMode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "NiPointer.h"

// @f4 0x140841c60  shared/tesforms/world/TESObjectCELL.h:798
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class NiNode;

class NiAVObject {
public:
    void** vftable;
    uint8_t SourceFiles_pArray[0x20];
    NiNode* m_parent;
};

struct NiNodeVtbl {
    void* slots[58];
    void (*AttachChild)(NiNode* apThis, NiAVObject* apChild, bool abFirstAvail);
    void* slots59_60[2];
    void (*DetachChild)(NiNode* apThis, NiAVObject* apChild);
};

class NiNode {
public:
    NiNodeVtbl* vftable;

    __forceinline void AttachChild(NiAVObject* apChild, bool abFirstAvail)
    {
        vftable->AttachChild(this, apChild, abFirstAvail);
    }

    __forceinline void DetachChild(NiAVObject* apChild)
    {
        vftable->DetachChild(this, apChild);
    }
};

class TESBoundObject {
public:
    void** vftable;
    uint64_t SourceFiles_pArray;
    uint32_t uiFormFlags;

    __forceinline bool IsMarker() const
    {
        return ((uiFormFlags >> 28) & 1) != 0;
    }
};

class TESObjectREFR;

struct TESObjectREFRVtbl {
    void* slots[140];
    NiAVObject* (*Get3D)(const TESObjectREFR* apThis);
};

class TESObjectREFR {
public:
    TESObjectREFRVtbl* vftable;
    uint8_t SourceFiles_pArray[0xd8];
    TESBoundObject* pObjectReference;

    __forceinline NiAVObject* Get3D() const
    {
        return vftable->Get3D(this);
    }
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline uint32_t QSize() const { return size; }
    __forceinline T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

namespace anon {

class MoveMapRefFunctor {
public:
    NiNode* pTargetNode;

    __forceinline BSContainer::ForEachResult operator()(TESObjectREFR* apRef)
    {
        if (apRef && apRef->pObjectReference->IsMarker()) {
            NiAVObject* p3D = apRef->Get3D();
            p3D->m_parent->DetachChild(p3D);
            pTargetNode->AttachChild(p3D, true);
        }
        return BSContainer::kContinue;
    }
};

class TESObjectCELL_Sub {
public:
    uint8_t unk00[0x70];
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    uint8_t unk88[0x38];
    BSSpinLock kSpinLock;

    BSContainer::ForEachResult ForEachReference(MoveMapRefFunctor& aFunc);
};

// src: PC_PDB_2019 0x140841c60
BSContainer::ForEachResult TESObjectCELL_Sub::ForEachReference(MoveMapRefFunctor& aFunc)
{
    BSAutoLock<BSSpinLock> lock(kSpinLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (int32_t i = static_cast<int32_t>(ReferencesA.QSize()) - 1; i >= 0 && result == BSContainer::kContinue; --i) {
        result = aFunc(ReferencesA[static_cast<uint32_t>(i)]);
    }
    return result;
}

} // namespace anon

// @f4 0x142a70130  game/ai/camera/WorldCameraMode.cpp:37
namespace ns_init_sMapCloudNIF {
// src: PC_PDB_2019 0x142a70130: sMapCloudNIF. One definition, two functions: its dynamic initializer 0x142a70130 and its atexit
// destructor 0x142bc45f0.
SettingT<INISettingCollection> sMapCloudNIF("sMapCloudNIF:Camera", "Meshes\\Sky\\SkyrimWorldMapCloudBank.nif");
}   // namespace ns_init_sMapCloudNIF

// @f4 0x142a70190  game/ai/camera/WorldCameraMode.cpp:41
// src: PC_PDB_2019 0x142a70190: sWorldCameraOverlayNormalSnowTexture. One definition, two functions: its dynamic initializer 0x142a70190 and its atexit
// destructor 0x142bc4630.
SettingT<INISettingCollection> sWorldCameraOverlayNormalSnowTexture("sWorldCameraOverlayNormalSnowTexture:Camera", "Data\\Textures\\Terrain\\WorldMapOverlaySnow_n.dds");

// @f4 0x142a701f0  game/ai/camera/WorldCameraMode.cpp:40
namespace ns_init_sWorldCameraOverlayNormalTexture {
// src: PC_PDB_2019 0x142a701f0: sWorldCameraOverlayNormalTexture. One definition, two functions: its dynamic initializer 0x142a701f0 and its atexit
// destructor 0x142bc4670.
SettingT<INISettingCollection> sWorldCameraOverlayNormalTexture("sWorldCameraOverlayNormalTexture:Camera", "Data\\Textures\\Terrain\\WorldMapOverlay_n.dds");
}   // namespace ns_init_sWorldCameraOverlayNormalTexture

// @f4 0x142a70250  game/ai/camera/WorldCameraMode.cpp:36
// src: PC_PDB_2019 0x142a70250: sWorldDefaultWorldSpace_G. One definition, two functions: its dynamic initializer 0x142a70250 and its atexit
// destructor 0x142bc46b0.
SettingT<INISettingCollection> sWorldDefaultWorldSpace_G("sWorldDefaultWorldSpace:Camera", "Commonwealth");

// @f4 0x142bc43b0
// src: PC_PDB_2019 0x142a6fd00: fOverlayNormalSnowStrength. One definition, two functions: its dynamic initializer 0x142a6fd00 and its atexit
// destructor 0x142bc43b0.
SettingT<INISettingCollection> fOverlayNormalSnowStrength("fOverlayNormalSnowStrength:Camera", 0.4f);

// @f4 0x142bc43f0
// src: PC_PDB_2019 0x142a6fd70: fOverlayNormalStrength. One definition, two functions: its dynamic initializer 0x142a6fd70 and its atexit
// destructor 0x142bc43f0.
SettingT<INISettingCollection> fOverlayNormalStrength("fOverlayNormalStrength:Camera", 1.1f);

// @f4 0x142bc4430
// src: PC_PDB_2019 0x142a6fde0: fOverlayScale. One definition, two functions: its dynamic initializer 0x142a6fde0 and its atexit
// destructor 0x142bc4430.
SettingT<INISettingCollection> fOverlayScale("fOverlayScale:Camera", 3.5e-05f);

// @f4 0x142bc4470
// src: PC_PDB_2019 0x142a6fe50: fOverlaySnowScale. One definition, two functions: its dynamic initializer 0x142a6fe50 and its atexit
// destructor 0x142bc4470.
SettingT<INISettingCollection> fOverlaySnowScale("fOverlaySnowScale:Camera", 4.5e-05f);

// @f4 0x142bc44b0
// src: PC_PDB_2019 0x142a6ff00: fWorldCameraDepthBlurScale. One definition, two functions: its dynamic initializer 0x142a6ff00 and its atexit
// destructor 0x142bc44b0.
SettingT<INISettingCollection> fWorldCameraDepthBlurScale("fWorldCameraDepthBlurScale:Camera", 0.3f);

// @f4 0x142bc44f0
// src: PC_PDB_2019 0x142a6ff70: fWorldCameraFocalDepth. One definition, two functions: its dynamic initializer 0x142a6ff70 and its atexit
// destructor 0x142bc44f0.
SettingT<INISettingCollection> fWorldCameraFocalDepth("fWorldCameraFocalDepth:Camera", 45000.0f);

// @f4 0x142bc4530
// src: PC_PDB_2019 0x142a6ffe0: fWorldCameraMaximumDepthBlur. One definition, two functions: its dynamic initializer 0x142a6ffe0 and its atexit
// destructor 0x142bc4530.
SettingT<INISettingCollection> fWorldCameraMaximumDepthBlur("fWorldCameraMaximumDepthBlur:Camera", 0.45f);

// @f4 0x142bc4570
// src: PC_PDB_2019 0x142a70050: fWorldCameraNearDepthBlurScale. One definition, two functions: its dynamic initializer 0x142a70050 and its atexit
// destructor 0x142bc4570.
SettingT<INISettingCollection> fWorldCameraNearDepthBlurScale("fWorldCameraNearDepthBlurScale:Camera", 4.0f);

// @f4 0x142bc45b0
// src: PC_PDB_2019 0x142a700c0: fWorldTransitionHeight. One definition, two functions: its dynamic initializer 0x142a700c0 and its atexit
// destructor 0x142bc45b0.
SettingT<INISettingCollection> fWorldTransitionHeight("fWorldTransitionHeight:Camera", 10000.0f);

// @f4 0x142bc45f0
// src: PC_PDB_2019 0x142a70130: sMapCloudNIF. One definition, two functions: its dynamic initializer 0x142a70130 and its atexit
// destructor 0x142bc45f0.
SettingT<INISettingCollection> sMapCloudNIF("sMapCloudNIF:Camera", "Meshes\\Sky\\SkyrimWorldMapCloudBank.nif");

// @f4 0x142bc4630
namespace ns_atexit_sWorldCameraOverlayNormalSnowTexture {
// src: PC_PDB_2019 0x142a70190: sWorldCameraOverlayNormalSnowTexture. One definition, two functions: its dynamic initializer 0x142a70190 and its atexit
// destructor 0x142bc4630.
SettingT<INISettingCollection> sWorldCameraOverlayNormalSnowTexture("sWorldCameraOverlayNormalSnowTexture:Camera", "Data\\Textures\\Terrain\\WorldMapOverlaySnow_n.dds");
}   // namespace ns_atexit_sWorldCameraOverlayNormalSnowTexture

// @f4 0x142bc4670
// src: PC_PDB_2019 0x142a701f0: sWorldCameraOverlayNormalTexture. One definition, two functions: its dynamic initializer 0x142a701f0 and its atexit
// destructor 0x142bc4670.
SettingT<INISettingCollection> sWorldCameraOverlayNormalTexture("sWorldCameraOverlayNormalTexture:Camera", "Data\\Textures\\Terrain\\WorldMapOverlay_n.dds");

// @f4 0x142bc46b0
namespace ns_atexit_sWorldDefaultWorldSpace_G {
// src: PC_PDB_2019 0x142a70250: sWorldDefaultWorldSpace_G. One definition, two functions: its dynamic initializer 0x142a70250 and its atexit
// destructor 0x142bc46b0.
SettingT<INISettingCollection> sWorldDefaultWorldSpace_G("sWorldDefaultWorldSpace:Camera", "Commonwealth");
}   // namespace ns_atexit_sWorldDefaultWorldSpace_G
