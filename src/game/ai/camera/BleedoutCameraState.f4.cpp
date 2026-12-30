// Functions of game/ai/camera/BleedoutCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Setting.h"
#include "BSHandleRefObject.h"

// @f4 0x141242a50  game/ai/camera/BleedoutCameraState.cpp:147

class TESForm {
public:
    virtual void Unk00();
    uint64_t SourceFiles_pArray;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A counted pointer to a reference.  src: modding community
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer() {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

struct PositionedObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    NiPoint3 position;
};

class LocatedRef : public TESObjectREFR {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual PositionedObject* GetLocation(uint32_t flags);
};

struct TargetLink;
bool PlayerCamera_GetCameraTarget(TargetLink* link, NiPointer<LocatedRef>& reference);
float Actor_GetEyeLevel(LocatedRef* reference);

struct TargetWatcher {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TargetLink* link;
};

inline PositionedObject* Override(TargetWatcher* watcher) {
    return *reinterpret_cast<PositionedObject**>(reinterpret_cast<char*>(watcher) + 0x180);
}

// The watched target's position: the override object's, else the reference's location raised by its height.
void BleedoutCameraState_GetTargetPos(TargetWatcher* watcher, NiPoint3* position) {
    NiPointer<LocatedRef> reference;
    if (PlayerCamera_GetCameraTarget(watcher->link, reference)) {
        PositionedObject* override = Override(watcher);
        if (override) {
            *position = override->position;
        } else {
            *position = reference.object->GetLocation(0)->position;
            position->z += Actor_GetEyeLevel(reference.object);
        }
    }
}

// @f4 0x142ac2aa0  game/ai/camera/BleedoutCameraState.cpp:30
namespace ns_init_sDeathCameraEffect {
// src: PC_PDB_2019 0x142ac2aa0: sDeathCameraEffect. One definition, two functions: its dynamic initializer 0x142ac2aa0 and its atexit
// destructor 0x142bee630.
SettingT<INISettingCollection> sDeathCameraEffect("sDeathCameraEffect:Audio", "MAGShoutSlowTimeActiveLP");
}   // namespace ns_init_sDeathCameraEffect

// @f4 0x142bee630
// src: PC_PDB_2019 0x142ac2aa0: sDeathCameraEffect. One definition, two functions: its dynamic initializer 0x142ac2aa0 and its atexit
// destructor 0x142bee630.
SettingT<INISettingCollection> sDeathCameraEffect("sDeathCameraEffect:Audio", "MAGShoutSlowTimeActiveLP");
