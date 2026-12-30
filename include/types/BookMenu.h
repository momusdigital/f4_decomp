// BookMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSScaleformExternalTexture.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "NiPointer.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSGeometry.h"
#include "types/GameMenuBase.h"
#include "types/NiNode.h"
#include "types/SimpleAnimationGraphManagerHolder.h"

struct BSAnimationGraphEvent;
class BSFixedString;
class ExtraDataList;
class InputEvent;
class NiMatrix3;
class NiPoint3;
class TESObjectBOOK;
class TESObjectREFR;
class UIMessage;

class BookMenu : public GameMenuBase, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~BookMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual bool OnButtonEventRelease(const BSFixedString &);
    void SetButtonVisibility(int, int, int);
    static void OpenBookMenu(const BSStringT<char,-1,DynamicMemoryManagementPol> &, const ExtraDataList *, TESObjectREFR *, TESObjectBOOK *, NiPoint3, const NiMatrix3 &, float, bool);
    static void SetBookVisibility(bool);
    void SetBookText();
    void AnimatePageFlip(bool);
    void PrepareBookText(char *, unsigned __int64);
    void GetIMGTagFilename(char *, unsigned int, unsigned int, char *);
    void InitBook();
    void LoadBook();
    virtual int ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual void BackgroundTaskFinishedLoading();

    BSTArray<BSScaleformExternalTexture,BSTArrayHeapAllocator> BookTextures;   // 0x100
    NiPointer<NiNode> spBookModel;   // 0x118
    NiPointer<BSGeometry> spTextSpecifierGeom;   // 0x120
    unsigned short uiStartAnimating;   // 0x128
    bool bCloseMenu;   // 0x12a
    bool bNote;   // 0x12b
    bool bBookInitialized;   // 0x12c
    unsigned int uiOffsetX;   // 0x130
    unsigned int uiOffsetY;   // 0x134
};   // 0x138
