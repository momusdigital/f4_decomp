// GameMenuBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/BSTOptional.h"
#include "shared/NiRect.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/HUDModeType.h"
#include "types/IMenu.h"

class BSFixedString;
class BSGFxShaderFXTarget;
class HUDModeType;

class GameMenuBase : public IMenu
{
public:
    virtual ~GameMenuBase();
    virtual void AppendShaderFXInfos();
    void SetUpButtonBar(BSGFxShaderFXTarget &, const char *, int);
    void SetMenuHUDMode(const HUDModeType &);
    void ClearMenuHUDMode();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString &);
    virtual void SetViewportRect(const NiRect<float> &);
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuDisplayStateChanged();
    void UpdateButtonBarVisibility();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();

    BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator> ShaderFXObjectsA;   // 0x70
    __declspec(align(8)) uint8_t pFilterHolder[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x88
    __declspec(align(8)) uint8_t pButtonHintBar_mc[0x8];   // std::unique_ptr<ButtonHintBar,std::default_delete<ButtonHintBar> >, 0x90
    __declspec(align(8)) uint8_t CachedColorFXInfosA[0x18];   // BSTArray<UIShaderFXInfo,BSTAlignedHeapArrayAllocator<16>::Allocator>, 0x98
    __declspec(align(8)) uint8_t CachedBackgroundFXInfosA[0x18];   // BSTArray<UIShaderFXInfo,BSTAlignedHeapArrayAllocator<16>::Allocator>, 0xb0
    BSReadWriteLock CachedQuadsLock;   // 0xc8
    BSTOptional<HUDModeType> MenuHUDMode;   // 0xd0
};   // 0xe0
