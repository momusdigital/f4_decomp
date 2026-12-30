// BackgroundScreenModel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"

class NiAVObject;
class NiNode;

class BackgroundScreenModel : public BSTSingletonSDM<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer>
{
public:
    void *GetRenderer();
    void Show(bool, bool);
    void Hide();
    void SetAttachedArtObject(NiAVObject *);
    void InitModels();

    __declspec(align(8)) uint8_t hModel[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x8
    __declspec(align(8)) uint8_t hModelTranslucent[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x10
    NiPointer<NiNode> spNode;   // 0x18
    bool bShowing;   // 0x20
};   // 0x28
