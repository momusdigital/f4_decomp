// Functions of bsshader/ImageSpaceEffectHUDGlass in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b50140  bsshader/ImageSpaceEffectHUDGlass.cpp:78
namespace ns_init_fHUDQuadsOffset {
// src: f4decomp symbol map: DestroyINISetting_fHUDQuadsOffset_Display

// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.


struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
};

void SettingT_INISettingCollection_InitCollection();
int atexit_atonexit(void (*destructor)());
void DestroyINISetting_fHUDQuadsOffset_Display();

extern __declspec(thread) unsigned int etMemContextS;
extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern Setting fHUDQuadsOffset;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : saved(etMemContextS)
    {
        etMemContextS = context;
    }

    ~MemoryContextScope()
    {
        etMemContextS = saved;
    }

private:
    unsigned int saved;
};

void init_fHUDQuadsOffset()
{
    {
        MemoryContextScope scope(0x63);
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Add(&fHUDQuadsOffset);
    }
    atexit_atonexit(DestroyINISetting_fHUDQuadsOffset_Display);
}
}   // namespace ns_init_fHUDQuadsOffset
