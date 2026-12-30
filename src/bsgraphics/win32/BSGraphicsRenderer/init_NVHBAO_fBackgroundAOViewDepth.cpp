#include "f4_common.h"
#include "Setting.h"
#include "shared/SettingLifetime.h"


// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

// SettingT<INIPrefSettingCollection>::InitCollection (src: f4decomp symbol map)
void SettingT_INIPrefSettingCollection_InitCollection();
// SettingT<INIPrefSettingCollection>::pCollection (src: f4decomp symbol map)
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern SettingT<INIPrefSettingCollection> NVHBAO_fBackgroundAOViewDepth;
void atexit_NVHBAO_fBackgroundAOViewDepth();
int atexit_atonexit(void (*destructor)());

class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS)
    {
        etMemContextS = context;
    }

    ~MemoryContextScope()
    {
        etMemContextS = saved;
    }

private:
    uint32_t saved;
};

void init_NVHBAO_fBackgroundAOViewDepth()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope(99);
            SettingT_INIPrefSettingCollection_InitCollection();
            SettingT_INIPrefSettingCollection_pCollection->Add(&NVHBAO_fBackgroundAOViewDepth);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fBackgroundAOViewDepth).SettingInit::SettingInit();
    atexit_atonexit(atexit_NVHBAO_fBackgroundAOViewDepth);
}
