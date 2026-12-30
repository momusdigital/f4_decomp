// Functions of shared/extradata/ExtraDataCell in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/bhkWorld.h"

// @f4 0x14007f160  shared/extradata/ExtraDataCell.cpp:54
// src: RTTI (the listing's vtable symbols ??_7ExtraHavok@@6B@ and ??_7BSExtraData@@6B@ name the class).




class bhkRigidBody : public NiRefObject
{
};

class BSExtraData
{
public:
    virtual ~BSExtraData() {}
    virtual int GetType() const { return 0; }

    BSExtraData* next;   // 0x08
    long         unk10;  // 0x10
    long         unk14;  // 0x14
};

class ExtraHavok : public BSExtraData
{
public:
    virtual ~ExtraHavok();

    NiPointer<bhkWorld>     world; // 0x18
    NiPointer<bhkRigidBody> body;  // 0x20
};

ExtraHavok::~ExtraHavok()
{
    body = nullptr;
    world = nullptr;
}
