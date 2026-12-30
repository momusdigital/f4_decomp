// src/f4staging/f4blk_140500000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"


// @f4 0x14050e6b0
namespace f4m_14050e6b0 {
struct BSReadWriteLock {
    void FUN_141b10930();
    void FUN_141b10bf0();
};

// Holds a read lock for the scope.  src: modding community (BSAutoReadLock)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock() {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (MagicCaster)
class MagicCaster {
public:
    virtual ~MagicCaster();

    void FUN_140c63910(void* unused);
};

struct ExtraList {
    uint64_t unk00;
    uint8_t data[0x18];
    BSReadWriteLock lock;
};

BSExtraData* FUN_140080680(void* data, uint8_t type);

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0xe5];
    ExtraList* extra;
};

struct Actor : TESForm {
    void FUN_140e13670(void* unused);
};

// Interrupts the form's casting: actors directly, other references through their caster extra data.
bool FUN_14050e6b0(void* unused1, void* unused2, TESForm* form) {
    if (form) {
        Actor* actor = form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
        if (actor) {
            actor->FUN_140e13670(0);
            return true;
        }
        ExtraList* list = form->extra;
        BSExtraData* data;
        {
            BSAutoReadLock guard(&list->lock);
            data = FUN_140080680(list->data, 0x31);
        }
        MagicCaster* caster = dynamic_cast<MagicCaster*>(data);
        if (caster) {
            caster->FUN_140c63910(0);
        }
    }
    return true;
}
}   // namespace f4m_14050e6b0
