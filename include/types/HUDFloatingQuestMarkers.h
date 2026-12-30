// HUDFloatingQuestMarkers: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/HUDComponentBase.h"

class HUDFloatingQuestMarkers : public HUDComponentBase
{
public:
    virtual ~HUDFloatingQuestMarkers();
    virtual void SetColor();
    void UpdateFloatingQuestMarkers();

    __declspec(align(8)) uint8_t FloatingQuestMarkersA[0x18];   // BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker,std::default_delete<HUDFloat, 0xf8
    bool ShowFQMSettingEnabled;   // 0x110
};   // 0x118
