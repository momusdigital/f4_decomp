// HUDFatigueWarning: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSTValueEventSink.h"
#include "shared/ShowingWideSubtitleEvent.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/HUDComponentBase.h"

class DisplayFatigueWarningEvent;

class HUDFatigueWarning : public HUDComponentBase
{
public:
    virtual ~HUDFatigueWarning();
    virtual bool CanBeVisible() const;

    BSGFxShaderFXTarget FatigueWarning_tf;   // 0xf8
    BSGFxShaderFXTarget FatigueHead_mc;   // 0x1a8
    BSTValueEventSink<DisplayFatigueWarningEvent> ShowFatigueWarning;   // 0x258
    BSTValueEventSink<ShowingWideSubtitleEvent> ShowingWideSubtitle;   // 0x270
};   // 0x288
