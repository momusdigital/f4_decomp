// HUDScreenModel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"

struct UIAdvanceMenusFunctionCompleteEvent;

class HUDScreenModel : public BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>
{
public:
    virtual ~HUDScreenModel();
    void InitModel();

    BSFixedString CustomRendererName;   // 0x10
    __declspec(align(8)) uint8_t hModel[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x18
};   // 0x20
