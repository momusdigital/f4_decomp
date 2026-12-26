// src/f4staging/f4blk_140030000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "Setting.h"
#include <emmintrin.h>

// @f4 0x14003d120
namespace f4m_14003d120 {
class Actor;
class ActorValueInfo;
class AIProcess;
class BGSArtObject;
class BGSExplosion;
class BGSKeyword;
class NiAVObject;
class NiNode;
class TESObjectCELL;
class TESObjectREFR;
class TESRace;
class ScrapHeap;

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
}

class TESForm {
public:
    uint8_t formHeader[0x14];
    uint32_t formID;
    uint16_t formFlags;
    uint8_t formType;
};

class BGSKeyword : public TESForm {};

struct NiPoint3 {
    NiPoint3() {}
    explicit NiPoint3(__m128 v) : x(v.m128_f32[0]), y(v.m128_f32[1]), z(v.m128_f32[2]) {}

    float x, y, z;
};

struct NiMatrix3 {
    NiMatrix3() {}
    NiMatrix3(__m128 x, __m128 y, __m128 z) {
        entries[0][0] = x.m128_f32[0];
        entries[0][1] = x.m128_f32[1];
        entries[0][2] = x.m128_f32[2];
        entries[0][3] = x.m128_f32[3];
        entries[1][0] = y.m128_f32[0];
        entries[1][1] = y.m128_f32[1];
        entries[1][2] = y.m128_f32[2];
        entries[1][3] = y.m128_f32[3];
        entries[2][0] = z.m128_f32[0];
        entries[2][1] = z.m128_f32[1];
        entries[2][2] = z.m128_f32[2];
        entries[2][3] = z.m128_f32[3];
    }

    float entries[3][4];
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform() : scale(1.0f) {}
};

struct __declspec(align(16)) NiWorldTransform {
    __m128 rotation[3];
    __m128 translation;
};

struct SegmentNodeData {
    uint8_t localData[0x70];
    NiWorldTransform world;
};

struct NiAVObjectVTable {
    void* inherited[0x170 / sizeof(void*)];
    NiAVObject* (*GetObjectByName)(NiAVObject*, const BSFixedString&);
};

class NiAVObject {
public:
    NiAVObjectVTable* vtable;

    NiAVObject* GetObjectByName(const BSFixedString& name) { return vtable->GetObjectByName(this, name); }
};

class NiNode : public NiAVObject {};

class NiExtraData {
public:
    uint8_t extraData[0x20];
    SegmentNodeData* transforms;
};

class BGSBodyPart {
public:
    uint8_t partData[0x48];
    BSFixedString nodeName;
    uint8_t fxData[0xb8];
    BGSArtObject* crippleArt;
    uint8_t goreData[5];
    uint8_t limb;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(const ActorValueInfo*) const;
};

class AIProcess {
public:
    NiNode* GetDamageNode(BGSBodyPartDefs::LIMB_ENUM) const;
};

class TESRace {
public:
    BGSExplosion* GetSubsegmentExplosion() const;
};

struct KeywordForm;
struct KeywordFormVTable {
    void* inherited;
    bool (*HasKeyword)(const KeywordForm*, const BGSKeyword*, const void*);
};

struct KeywordForm {
    KeywordFormVTable* vtable;
    bool HasKeyword(const BGSKeyword* keyword) const { return vtable->HasKeyword(this, keyword, nullptr); }
};

struct ReferenceVTable {
    void* inherited[0x458 / sizeof(void*)];
    NiAVObject* (*Get3D)(const TESObjectREFR*, bool);
    void* between[5];
    TESRace* (*GetRace)(const TESObjectREFR*);
};

class TESObjectREFR {
public:
    ReferenceVTable* vtable;
    uint8_t formData[0x48];
    KeywordForm keywords;
    uint8_t referenceData[0x60];
    TESObjectCELL* parentCell;

    NiAVObject* Get3D(bool firstPerson) const { return vtable->Get3D(this, firstPerson); }
    TESRace* GetRace() const { return vtable->GetRace(this); }
};

class Actor : public TESObjectREFR {
public:
    BGSBodyPartData* GetBodyPartData() const;
    void SetupDismembermentGoreTransform(const BGSBodyPart&, const NiAVObject&, float, NiTransform&);
    void ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM, NiAVObject*, const NiTransform&);

    uint8_t actorState[0x210];
    uint32_t actorFlags;
    bool ExcludesLimbDamage() const { return (static_cast<uint8_t>(actorFlags >> 26) & 1) != 0; }
    uint8_t processState[0x2c];
    AIProcess* currentProcess;
};

class ProcessLists {
public:
    void FinishModelEffect(TESObjectREFR*, BGSArtObject*);
};

struct __declspec(align(16)) SpawnExplosionData {
    SpawnExplosionData(BGSExplosion* explosion,
        __m128 translation, __m128 rowX, __m128 rowY, __m128 rowZ)
        : explosion(explosion), target(nullptr), weapon(nullptr),
          handles(_mm_setzero_si128()), position(translation), rotation(rowX, rowY, rowZ) {}

    BGSExplosion* explosion;
    TESObjectCELL* cell;
    TESObjectREFR* source;
    TESObjectREFR* target;
    TESObjectREFR* owner;
    void* weapon;
    __m128i handles;
    NiPoint3 position;
    __declspec(align(16)) NiMatrix3 rotation;
    float scale;
};

class Explosion {
public:
    static Explosion* SpawnExplosion(SpawnExplosionData&);
};

namespace BSRandom {
float Float0To1();
}

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {};
}
}

struct LimbSubsegmentDamage {
    const BGSMod::Attachment::Mod* mod;
    const NiExtraData* segmentData;
    bool enabled;
    bool wasEnabled;
    bool lostSegment;
    bool matchedData;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

extern "C" void FUN_141b10d00(BSTArrayBase*);
extern "C" void FUN_141b10fc0(BSTArrayBase*);

template <class T>
class BSScrapArray {
public:
    BSScrapArray() : allocator() { FUN_141b10d00(&base); }
    ~BSScrapArray() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    T* data() const { return static_cast<T*>(allocator.data); }
    uint32_t size() const { return base.size; }

private:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ModIndexData {
    uint32_t formID;
    uint8_t attachIndex;
    uint8_t rank;
    bool damaged;
    uint8_t flags;
};

struct ObjectInstanceData {
    struct Section {
        union {
            uint32_t sizeAndType;
            struct {
                uint8_t size[3];
                uint8_t type;
            };
        };
    };

    uint8_t* data;
    uint32_t size;

    uint32_t GetModData(ModIndexData*& mods) const {
        if (data) {
            const Section* sections = reinterpret_cast<const Section*>(data + size);
            if (sections) {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 1; ++i) {
                    const Section& section = sections[i];
                    if (section.type == 0) {
                        mods = reinterpret_cast<ModIndexData*>(data + offset);
                        return (section.sizeAndType >> 3) & 0x1fffff;
                    }
                    if (section.type == 0xff)
                        break;
                    offset += section.sizeAndType & 0xffffff;
                }
            }
        }
        mods = nullptr;
        return 0;
    }
};

struct SetModDamage {
    const uint32_t& formID;
    const bool& damaged;
};

class BGSObjectInstanceExtra {
public:
    bool UpdateLimbSubsegmentDamage(Actor&, const ActorValueInfo&, float, float);

private:
    uint8_t extraData[0x18];
    ObjectInstanceData* instanceData;
};

extern "C" void FUN_14003eae0(BSScrapArray<LimbSubsegmentDamage>&, const NiAVObject&, const BGSBodyPart&, float);
extern "C" void FUN_140041220(BGSObjectInstanceExtra*, const SetModDamage&);
extern "C" TESForm* DAT_1459dc028;
extern "C" TESForm* DAT_1459dc060;
extern "C" BGSExplosion* DAT_1459dbff0;
extern "C" ProcessLists* DAT_1458cee98;
extern SettingT<GameSettingCollection> iPartialCrippleAV;

inline BGSKeyword* AsKeyword(TESForm* form) {
    return form && form->formType == 4 ? static_cast<BGSKeyword*>(form) : nullptr;
}

// src: PC_PDB_2019 0x14003d120
bool BGSObjectInstanceExtra::UpdateLimbSubsegmentDamage(Actor& actor, const ActorValueInfo& actorValue, float previousValue, float value) {
    bool changed = false;
    const BGSKeyword* exclusionKeyword = AsKeyword(DAT_1459dc028);
    const BGSKeyword* inclusionKeyword = AsKeyword(DAT_1459dc060);
    if (actor.keywords.HasKeyword(inclusionKeyword) ||
        (!actor.ExcludesLimbDamage() && !actor.keywords.HasKeyword(exclusionKeyword))) {
        NiAVObject* const model = actor.Get3D(false);
        if (model) {
            BSScrapArray<LimbSubsegmentDamage> updates;
            BGSBodyPartData* bodyParts = actor.GetBodyPartData();
            if (bodyParts) {
                BGSBodyPart* part = bodyParts->GetBodyPart(&actorValue);
                if (part) {
                    FUN_14003eae0(updates, *model, *part, value);
                    if (previousValue > value) {
                        const float threshold = static_cast<float>(iPartialCrippleAV.uValue.u);
                        if (previousValue > threshold && !(value > threshold)) {
                            NiAVObject* limbNode = model->GetObjectByName(part->nodeName);
                            if (!limbNode && actor.currentProcess) {
                                limbNode = actor.currentProcess->GetDamageNode(static_cast<BGSBodyPartDefs::LIMB_ENUM>(part->limb));
                            }
                            if (limbNode) {
                                NiTransform transform;
                                actor.SetupDismembermentGoreTransform(*part, *limbNode, 0.0f, transform);
                                actor.ExplodeLimb(static_cast<BGSBodyPartDefs::LIMB_ENUM>(part->limb), limbNode, transform);
                            }
                        }
                    } else {
                        const float threshold = static_cast<float>(iPartialCrippleAV.uValue.u);
                        if (!(previousValue > threshold) && value > threshold && part->crippleArt) {
                            DAT_1458cee98->FinishModelEffect(&actor, part->crippleArt);
                        }
                    }

                    LimbSubsegmentDamage* const data = updates.data();
                    const uint32_t count = updates.size();
                    const NiExtraData* explosionSegment = nullptr;
                    const LimbSubsegmentDamage* begin = !count ? nullptr : data;
                    const LimbSubsegmentDamage* end = !count ? nullptr : data + count;
                    if (begin != end) {
                        bool damaged;
                        uint32_t formID;
                        const SetModDamage setDamage = {formID, damaged};
                        for (const LimbSubsegmentDamage* entry = begin; entry != end; ++entry) {
                            const LimbSubsegmentDamage& update = *entry;
                            if (update.lostSegment) {
                                if (!explosionSegment)
                                    explosionSegment = update.segmentData;
                                else if (!(BSRandom::Float0To1() >= 0.5f))
                                    explosionSegment = update.segmentData;
                            }
                            const BGSMod::Attachment::Mod* mod = update.mod;
                            damaged = false;
                            formID = mod->formID;
                            const bool wasEnabled = update.wasEnabled;
                            if (wasEnabled && !update.enabled) {
                                damaged = true;
                                changed = true;
                                if (instanceData) {
                                    ModIndexData* mod;
                                    const uint32_t modCount = instanceData->GetModData(mod);
                                    for (uint32_t i = 0; i < modCount; ++i, ++mod) {
                                        if (mod->formID == formID) {
                                            mod->damaged = damaged;
                                            break;
                                        }
                                    }
                                }
                            } else if (!update.wasEnabled && update.enabled) {
                                changed = true;
                                FUN_140041220(this, setDamage);
                            }
                        }
                    }

                    if (explosionSegment && actor.parentCell) {
                        const NiWorldTransform& world = explosionSegment->transforms->world;
                        const __m128 rowX = world.rotation[0];
                        const __m128 rowY = world.rotation[1];
                        const __m128 rowZ = world.rotation[2];
                        const __m128 position = world.translation;
                        BGSExplosion* explosion = actor.GetRace()->GetSubsegmentExplosion();
                        TESObjectCELL* const cell = actor.parentCell;
                        SpawnExplosionData spawn(explosion ? explosion : DAT_1459dbff0, position, rowX, rowY, rowZ);
                        spawn.scale = 1.0f;
                        spawn.cell = cell;
                        spawn.owner = &actor;
                        spawn.source = &actor;
                        Explosion::SpawnExplosion(spawn);
                    }
                }
            }
        }
    }
    return changed;
}
}   // namespace f4m_14003d120
