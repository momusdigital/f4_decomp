// Functions of bsshader/BSShadowDirectionalLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4fcc0  bsshader/BSShadowDirectionalLight.cpp:32
// src: PC_PDB_2019 0x142b4fcc0: fDirShadowDistance. One definition, two functions: its dynamic initializer 0x142b4fcc0 and its atexit
// destructor 0x142c0b8b0.
SettingT<INIPrefSettingCollection> fDirShadowDistance("fDirShadowDistance:Display", 3000.0f);

// @f4 0x142b4fd30  bsshader/BSShadowDirectionalLight.cpp:38
// src: PC_PDB_2019 0x142b4fd30: fShadowBiasScale. One definition, two functions: its dynamic initializer 0x142b4fd30 and its atexit
// destructor 0x142c0b8f0.
SettingT<INIPrefSettingCollection> fShadowBiasScale("fShadowBiasScale:Display", 1.0f);

// @f4 0x142b4fda0  bsshader/BSShadowDirectionalLight.cpp:27
namespace ns_init_fShadowDistance {
// src: f4decomp symbol map: DestroyINIPrefSetting_fShadowDistance_Display

// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.


struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
};

void SettingT_INIPrefSettingCollection_InitCollection();
int atexit_atonexit(void (*destructor)());
void DestroyINIPrefSetting_fShadowDistance_Display();

extern __declspec(thread) unsigned int etMemContextS;
extern SettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern Setting fShadowDistance;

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

void init_fShadowDistance()
{
    {
        MemoryContextScope scope(0x63);
        SettingT_INIPrefSettingCollection_InitCollection();
        SettingT_INIPrefSettingCollection_pCollection->Add(&fShadowDistance);
    }
    atexit_atonexit(DestroyINIPrefSetting_fShadowDistance_Display);
}
}   // namespace ns_init_fShadowDistance

// @f4 0x142b4fe10  bsshader/BSShadowDirectionalLight.cpp:37
// src: PC_PDB_2019 0x142b4fe10: fSunShadowUpdateTime. One definition, two functions: its dynamic initializer 0x142b4fe10 and its atexit
// destructor 0x142c0b970.
SettingT<INISettingCollection> fSunShadowUpdateTime("fSunShadowUpdateTime:Display", 1.0f);

// @f4 0x142b4fe80  bsshader/BSShadowDirectionalLight.cpp:36
namespace ns_init_fSunUpdateThreshold {
// src: f4decomp symbol map: DestroyINISetting_fSunUpdateThreshold_Display

// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.


struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
};

void SettingT_INISettingCollection_InitCollection();
int atexit_atonexit(void (*destructor)());
void DestroyINISetting_fSunUpdateThreshold_Display();

extern __declspec(thread) unsigned int etMemContextS;
extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern Setting fSunUpdateThreshold;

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

void init_fSunUpdateThreshold()
{
    {
        MemoryContextScope scope(0x63);
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Add(&fSunUpdateThreshold);
    }
    atexit_atonexit(DestroyINISetting_fSunUpdateThreshold_Display);
}
}   // namespace ns_init_fSunUpdateThreshold
