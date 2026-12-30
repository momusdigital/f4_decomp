// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142ab5c20  game/ai/combat/Projectile.cpp:167
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct Registry
{
    virtual void unk00();
    virtual void Register(void* entry) throw(); // slot 1
};

extern Registry* SettingT_INISettingCollection_pCollection;
extern uint8_t             Projectile_fMostCommonRadius1S;

void SettingT_INISettingCollection_InitCollection() throw();
void atexit_Projectile_fMostCommonRadius1S();
int  atexit_atonexit(void (*function)()); // atexit

// Static initialiser: registers the entry in memory context 0x63.
int init_Projectile_fMostCommonRadius1S()
{
    uint32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&Projectile_fMostCommonRadius1S);
    etMemContextS = previous;
    return atexit_atonexit(atexit_Projectile_fMostCommonRadius1S);
}
