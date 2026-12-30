// Functions of game/interface/HUDScreenModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include <new>
#include "BSTEventSink.h"
#include "NiPointer.h"
#include "types/NiNode.h"

// @f4 0x140a02df0  game/interface/HUDScreenModel.cpp:38
namespace ns_HUDScreenModel_ctor {
// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString(const BSFixedString& arOther);
    const char* pData;
};
// The interface's shared names.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QHUDScreenModel();
}

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };
    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
struct UIAdvanceMenusFunctionCompleteEvent;
// The menu-advance event's source, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_UIAdvanceMenusFunctionCompleteEvent[];
__forceinline BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* GetAdvanceMenusEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent) {
        BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_UIAdvanceMenusFunctionCompleteEvent) BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;
}

// The singleton base that keeps its instance in a static.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_HUDScreenModel = static_cast<T*>(this); }
    // src: reasoned
    bool bUnk00;
    // The instance.  src: reasoned
    static T* BSTSingletonSDMBase_pinstanceS_HUDScreenModel;
};

// The engine's resource loaders.  src: PC_PDB_2019 (namespace and class names)
namespace BSResource {
    enum ErrorCode {
    };
    template <class Traits>
    class EntryDB;
    template <class Traits, class DB>
    class EntryDBTraits {
    public:
        struct CArgs;
    };
    template <class T, class Args>
    class Entry;
    // A handle to a loaded resource.  src: PC_PDB_2019 (class name); layout src: reasoned
    template <class EntryType, class DB>
    class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        EntryType* pEntry;
    };
}
// The model loader.  src: PC_PDB_2019 (namespace name)
namespace BSModelDB {
    // src: PC_PDB_2019 (class name)
    struct DBTraits {
        // How a model is loaded.  src: PC_PDB_2019 (class name); layout src: reasoned
        struct ArgsType {
            ArgsType() : uiLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false),
                         bPostProcess(true), bLoadTextures(true), bUseErrorMarker(true), bAllowBlocking(true) {}
            uint32_t uiLODFadeMult;
            uint32_t uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bPostProcess : 1;
            bool bLoadTextures : 1;
            bool bUseErrorMarker : 1;
            bool bAllowBlocking : 1;
        };
    };
    typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
        BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> >
        HandleType;
    // src: PC_PDB_2019 (bound name)
    BSResource::ErrorCode Demand(const char* apName, HandleType& arHandle, const DBTraits::ArgsType& arArgs);
}

// Whether textures may be loaded at a lower level.  src: PC_PDB_2019 (class name)
class NiTexture {
public:
    // src: PC_PDB_2019 (bound name)
    static void SetAllowDegrade(bool abAllow);
};

// How far in front a 3D menu draws.  src: PC_PDB_2019 (enum name)
enum UI_DEPTH_PRIORITY {
};
// The 3D side of the interface.  src: PC_PDB_2019 (namespace name)
namespace Interface3D {
    // Draws one 3D interface model.  src: PC_PDB_2019 (class name); layout src: reasoned
    class Renderer {
    public:
        // src: PC_PDB_2019 (bound names)
        static Renderer* Create(const BSFixedString& arName, UI_DEPTH_PRIORITY aeDepth, float afFOV, bool abAlwaysRender);
        void Enable(bool abOnlyOffscreen);
        uint8_t pad00[0x4e];
        bool bUseFullPremultAlpha;    // +4E
    };
}

// The screen size.  src: reasoned
extern uint32_t BSGraphics_gState_uiBackBufferWidth;
extern uint32_t BSGraphics_gState_uiBackBufferHeight;
inline float Abs(float afValue) { return afValue < 0.0f ? -afValue : afValue; }
// The model paths for a 16:10 screen and for other screens.  src: reasoned
extern const char* sFlatModelNif16x10_uValue_str;
extern const char* sFlatModelNif_uValue_str;

// The 3D frame model of the HUD screen.  src: PC_PDB_2019 (class name); layout src: reasoned
class HUDScreenModel : public BSTSingletonSDM<HUDScreenModel>, public BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    HUDScreenModel();
private:
    // src: PC_PDB_2019 (bound name)
    void InitModel();
public:
    BSFixedString CustomRendererName;     // +10
    BSModelDB::HandleType hModel;         // +18
};

// Makes the renderer, loads the model for the screen's shape, and registers for the menu-advance event.
// src: PC_PDB_2019 0x140a02df0
HUDScreenModel::HUDScreenModel() : CustomRendererName(InterfaceStrings::QHUDScreenModel())
{
    Interface3D::Renderer* pRenderer = Interface3D::Renderer::Create(InterfaceStrings::QHUDScreenModel(), UI_DEPTH_PRIORITY(16),
        0.0f, true);
    pRenderer->bUseFullPremultAlpha = true;
    BSModelDB::DBTraits::ArgsType argstype;
    NiTexture::SetAllowDegrade(false);
    if (!(Abs(1.6f - (float)BSGraphics_gState_uiBackBufferWidth / (float)BSGraphics_gState_uiBackBufferHeight) > 0.0001f))
        BSModelDB::Demand(sFlatModelNif16x10_uValue_str, hModel, argstype);
    else
        BSModelDB::Demand(sFlatModelNif_uValue_str, hModel, argstype);
    InitModel();
    NiTexture::SetAllowDegrade(true);
    pRenderer->Enable(false);
    GetAdvanceMenusEventSource()->source.RegisterSink(this);
}
}   // namespace ns_HUDScreenModel_ctor
