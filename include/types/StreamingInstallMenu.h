// StreamingInstallMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/GameMenuBase.h"

class UIMessage;

class StreamingInstallMenu : public GameMenuBase
{
public:
    virtual ~StreamingInstallMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, unsigned __int64);
    static void OpenStreamingInstallMenu();
    static void OnThreadVideoLoaded();
    void UpdateVideoPlaylist(float);
    void InitializeMovieSources();

    bool isLoopingBinkShown;   // 0xe0
    __declspec(align(8)) uint8_t pProgressTextTextbox[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xe8
    __declspec(align(8)) uint8_t pProgressNumberTextbox[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xf0
    __declspec(align(8)) uint8_t pProgressPercentCharTextbox[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xf8
    __declspec(align(8)) uint8_t pFilterHolder[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x100
    __declspec(align(8)) uint8_t pLoadingIcon[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x108
    __declspec(align(8)) uint8_t pBackgroundScreen[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x110
    unsigned short MoviePlayIndex;   // 0x118
    float MovieDelayTimer;   // 0x11c
    bool PostIntallationInitialized;   // 0x120
    bool ReadyToStartGame;   // 0x121
    float MovieDelayTimerConfig;   // 0x124
    BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> RandomMoviePlaylistA;   // 0x128
};   // 0x140
