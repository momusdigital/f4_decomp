// IMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/BSInputEventUser.h"
#include "shared/BSTAtomicValue.h"
#include "shared/NiRect.h"
#include "shared/SWFToCodeFunctionHandler.h"

class BSFixedString;
class ButtonEvent;
class IUIMessageData;
class InputEvent;
class UIMessage;

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual ~IMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(int, const BSFixedString &) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString &, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent *);
    virtual bool OnButtonEventRelease(const BSFixedString &);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString &);
    virtual void SetViewportRect(const NiRect<float> &);
    unsigned char QPriority() const;
    void DoAdvanceMovie(float);
    void RefreshPlatform();
    void OnSetSafeRect();
    void SetCaptureThreadID();
    void DisplayMenu(bool);
    void ShutdownRendering();
    bool IsShutdownRenderingComplete();
    void UpdateFlag(unsigned int, bool);
    void ReleaseMenu();
    bool IsMenuDisplayEnabled() const;
    void SetMenuCanBeVisible(bool);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    void CacheShaderFXQuadsForRenderer();
    int ProcessScaleformEvent(void *, const IUIMessageData *);

    __declspec(align(8)) uint8_t MenuObj[0x20];   // Scaleform::GFx::Value, 0x20
    __declspec(align(8)) uint8_t pUIMovie[0x8];   // Scaleform::Ptr<Scaleform::GFx::Movie>, 0x40
    BSFixedString CustomRendererName;   // 0x48
    BSFixedString MenuName;   // 0x50
    unsigned int uiMenuFlags;   // 0x58
    BSTAtomicValue<unsigned int> AdvanceWithoutRenderCount;   // 0x5c
    bool bPassesTopMenuTest;   // 0x60
    bool bMenuCanBeVisible;   // 0x61
    bool bHasQuadsForCumstomRenderer;   // 0x62
    bool bHasDoneFirstAdvanceMovie;   // 0x63
    unsigned char ucDepthPriority;   // 0x64
    int eInputContext;   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ReleaseMenuCodeObject();
    bool CheckFlags(unsigned int) const;
    bool QPassesTopMenuTest() const;
};   // 0x70
