#include "f4_common.h"
#include "BSFixedString.h"
typedef uint64_t vfunc_t(...);

class Actor;
class BGSBodyPart;
class BGSBodyPartData;
class BSUtilities;
class NiAVObject;
class NiNode;
class TESObjectREFR;
class TESRace;
namespace BGSBodyPartDefs {
enum LIMB_ENUM {};
}
class Actor {
public:
    ::NiNode * GetNodeFromBodyPart(::BGSBodyPartDefs::LIMB_ENUM aeLimb);
};
class BGSBodyPartData {
public:
    ::BGSBodyPart * GetBodyPart(::BGSBodyPartDefs::LIMB_ENUM) const;
};
class BSUtilities {
public:
    static ::NiAVObject * GetObjectByName(::NiAVObject *, ::BSFixedString const &, bool, bool);
};
class TESObjectREFR {
public:
    virtual ::NiAVObject * Get3D() const;
};
class TESRace {
public:
    ::BGSBodyPartData * GetBodyPartData() const;
};

extern uint8_t * DAT_1459d6fd0;
extern uint8_t * DAT_1459da300;
extern uint8_t * DAT_1459da308;

// src: PC_PDB_2019 0x140d6fe20
::NiNode * Actor::GetNodeFromBodyPart(::BGSBodyPartDefs::LIMB_ENUM aeLimb)
{
    uint8_t *self = (uint8_t *)this;
    uint32_t a1 = (uint32_t)aeLimb;
    uint8_t *this_00;
    uint8_t *this_01;
    uint8_t *this_02;
    char *v1;
    uint8_t *v2;
    uint8_t *v3;

    this_01 = (uint8_t *)0x0;
    if ((DAT_1459da308 != (uint8_t *)0x0) && (self == DAT_1459d6fd0)) {
        this_01 = DAT_1459da308;
    }
    this_00 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x488)))(self);
    if ((this_01 == (uint8_t *)0x0) && (((this_00 == (uint8_t *)0x0 || (this_01 = ((uint8_t *)(((::TESRace *)(this_00))->GetBodyPartData())), this_01 == (uint8_t *)0x0)) && (this_01 = DAT_1459da300, DAT_1459da300 == (uint8_t *)0x0)))) {
        return (::NiNode *)((uint8_t *)0x0);
    }
    this_02 = ((uint8_t *)(((::BGSBodyPartData *)(this_01))->GetBodyPart((::BGSBodyPartDefs::LIMB_ENUM)(a1))));
    if ((this_02 != (uint8_t *)0x0) && (v1 = ((char *)(((::BSFixedString *)((uint8_t *)this_02))->QString())), v1 != (char *)0x0)) {
        v2 = ((uint8_t *)(((::TESObjectREFR *)((uint8_t *)self))->TESObjectREFR::Get3D()));
        v2 = ((uint8_t *)(::BSUtilities::GetObjectByName((::NiAVObject *)(v2), *(::BSFixedString const *)((uint8_t *)this_02), true, true)));
        if (v2 != (uint8_t *)0x0) {

            v3 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v2 + 0x20)))(v2);
            return (::NiNode *)(v3);
        }
    }
    return (::NiNode *)((uint8_t *)0x0);
}
