#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "Scaleform_GFx_Value.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "types/IMenu.h"
#include "types/UIMessage.h"




class BSGFxShaderFXTargetContainer;
struct UIShaderFXInfo;

class GameMenuBase : public IMenu
{
public:
    GameMenuBase();
    virtual ~GameMenuBase();
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> shaderFXObjects;
    BSGFxShaderFXTargetContainer* filterHolder;
    BSGFxShaderFXTarget* buttonHintBar;
    BSFixedString menuHUDMode;
    BSTArray<UIShaderFXInfo, BSTArrayHeapAllocator> cachedQuads;
    BSTArray<UIShaderFXInfo, BSTArrayHeapAllocator> cachedColorQuads;
    BSReadWriteLock shaderFXLock;
    bool hasHUDMode;
};

static_assert(sizeof(GameMenuBase) == 0xE0, "event sink follows the menu base");

// src: RTTI PlayBinkMenu and BSTEventSink<BinkMovieStoppedPlayingEvent>
struct BinkMovieStoppedPlayingEvent;
class PlayBinkMenu : public GameMenuBase, public BSTEventSink<BinkMovieStoppedPlayingEvent>
{
public:
    template <class Message> explicit PlayBinkMenu(Message&) {}
    virtual ~PlayBinkMenu();
};

template PlayBinkMenu::PlayBinkMenu(UIMessage&);
