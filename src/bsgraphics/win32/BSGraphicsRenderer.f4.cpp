// Functions of bsgraphics/win32/BSGraphicsRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/SettingLifetime.h"

// @f4 0x142af6070  bsgraphics/win32/BSGraphicsRenderer.cpp:86
namespace ns_init_NVHBAO_fBias {

void atexit_NVHBAO_fBias();
extern Setting NVHBAO_fBias; // src: fBias:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void init_NVHBAO_fBias();
};

// src: dynamic initializer of the INI preference setting fBias:NVHBAO
void SettingInitializer::init_NVHBAO_fBias()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fBias);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fBias).SettingInit::SettingInit();
    atexit(atexit_NVHBAO_fBias);
}
}   // namespace ns_init_NVHBAO_fBias

// @f4 0x142af60f0  bsgraphics/win32/BSGraphicsRenderer.cpp:91
namespace ns_init_NVHBAO_fBlurSharpness {

void atexit_NVHBAO_fBlurSharpness();
extern Setting NVHBAO_fBlurSharpness; // src: fBlurSharpness:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void init_NVHBAO_fBlurSharpness();
};

// src: dynamic initializer of the INI preference setting fBlurSharpness:NVHBAO
void SettingInitializer::init_NVHBAO_fBlurSharpness()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fBlurSharpness);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fBlurSharpness).SettingInit::SettingInit();
    atexit(atexit_NVHBAO_fBlurSharpness);
}
}   // namespace ns_init_NVHBAO_fBlurSharpness

// @f4 0x142af6170  bsgraphics/win32/BSGraphicsRenderer.cpp:95
namespace ns_init_NVHBAO_fBlurSharpnessProfileBackgroundViewDepth {

void atexit_NVHBAO_fBlurSharpnessProfileBackgroundViewDepth();
extern Setting NVHBAO_fBlurSharpnessProfileBackgroundViewDepth; // src: fBlurSharpnessProfileBackgroundViewDepth:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void init_NVHBAO_fBlurSharpnessProfileBackgroundViewDepth();
};

// src: dynamic initializer of the INI preference setting fBlurSharpnessProfileBackgroundViewDepth:NVHBAO
void SettingInitializer::init_NVHBAO_fBlurSharpnessProfileBackgroundViewDepth()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fBlurSharpnessProfileBackgroundViewDepth);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fBlurSharpnessProfileBackgroundViewDepth).SettingInit::SettingInit();
    atexit(atexit_NVHBAO_fBlurSharpnessProfileBackgroundViewDepth);
}
}   // namespace ns_init_NVHBAO_fBlurSharpnessProfileBackgroundViewDepth

// @f4 0x142af61f0  bsgraphics/win32/BSGraphicsRenderer.cpp:93
namespace ns_init_NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale {

void atexit_NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale();
extern Setting NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale; // src: fBlurSharpnessProfileForegroundSharpnessScale:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void init_NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale();
};

// src: dynamic initializer of the INI preference setting fBlurSharpnessProfileForegroundSharpnessScale:NVHBAO
void SettingInitializer::init_NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale).SettingInit::SettingInit();
    atexit(atexit_NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale);
}
}   // namespace ns_init_NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale

// @f4 0x142af6270  bsgraphics/win32/BSGraphicsRenderer.cpp:94
namespace ns_init_NVHBAO_fBlurSharpnessProfileForegroundViewDepth {

void atexit_NVHBAO_fBlurSharpnessProfileForegroundViewDepth();
extern Setting NVHBAO_fBlurSharpnessProfileForegroundViewDepth; // src: fBlurSharpnessProfileForegroundViewDepth:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void init_NVHBAO_fBlurSharpnessProfileForegroundViewDepth();
};

// src: dynamic initializer of the INI preference setting fBlurSharpnessProfileForegroundViewDepth:NVHBAO
void SettingInitializer::init_NVHBAO_fBlurSharpnessProfileForegroundViewDepth()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fBlurSharpnessProfileForegroundViewDepth);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fBlurSharpnessProfileForegroundViewDepth).SettingInit::SettingInit();
    atexit(atexit_NVHBAO_fBlurSharpnessProfileForegroundViewDepth);
}
}   // namespace ns_init_NVHBAO_fBlurSharpnessProfileForegroundViewDepth

// @f4 0x142af62f0  bsgraphics/win32/BSGraphicsRenderer.cpp:99
namespace ns_init_NVHBAO_fCoarseAO {

void atexit_NVHBAO_fCoarseAO();
extern Setting NVHBAO_fCoarseAO; // src: fCoarseAO:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void init_NVHBAO_fCoarseAO();
};

// src: dynamic initializer of the INI preference setting fCoarseAO:NVHBAO
void SettingInitializer::init_NVHBAO_fCoarseAO()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fCoarseAO);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fCoarseAO).SettingInit::SettingInit();
    atexit(atexit_NVHBAO_fCoarseAO);
}
}   // namespace ns_init_NVHBAO_fCoarseAO

// @f4 0x142af6370  bsgraphics/win32/BSGraphicsRenderer.cpp:102
namespace ns_init_NVHBAO_fDepthThresholdMaxViewDepth {

void atexit_NVHBAO_fDepthThresholdMaxViewDepth();
extern Setting NVHBAO_fDepthThresholdMaxViewDepth; // src: fDepthThresholdMaxViewDepth:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void init_NVHBAO_fDepthThresholdMaxViewDepth();
};

// src: dynamic initializer of the INI preference setting fDepthThresholdMaxViewDepth:NVHBAO
void SettingInitializer::init_NVHBAO_fDepthThresholdMaxViewDepth()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fDepthThresholdMaxViewDepth);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fDepthThresholdMaxViewDepth).SettingInit::SettingInit();
    atexit(atexit_NVHBAO_fDepthThresholdMaxViewDepth);
}
}   // namespace ns_init_NVHBAO_fDepthThresholdMaxViewDepth

// @f4 0x142af63f0  bsgraphics/win32/BSGraphicsRenderer.cpp:103
namespace ns_init_NVHBAO_fDepthThresholdSharpness {

void atexit_NVHBAO_fDepthThresholdSharpness();
extern Setting NVHBAO_fDepthThresholdSharpness; // src: fDepthThresholdSharpness:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void init_NVHBAO_fDepthThresholdSharpness();
};

// src: dynamic initializer of the INI preference setting fDepthThresholdSharpness:NVHBAO
void SettingInitializer::init_NVHBAO_fDepthThresholdSharpness()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fDepthThresholdSharpness);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fDepthThresholdSharpness).SettingInit::SettingInit();
    atexit(atexit_NVHBAO_fDepthThresholdSharpness);
}
}   // namespace ns_init_NVHBAO_fDepthThresholdSharpness

// @f4 0x142af6470  bsgraphics/win32/BSGraphicsRenderer.cpp:98
namespace ns_init_NVHBAO_fDetailAO {

extern Setting NVHBAO_fDetailAO;
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
__declspec(noalias) unsigned int SettingT_INIPrefSettingCollection_InitCollection() throw();
void atexit_NVHBAO_fDetailAO();
int atexit_atonexit(void (*apFunc)());

struct MemoryContextScope
{
    unsigned int m_saved;
    MemoryContextScope(uint32_t context) : m_saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = m_saved; }
    MemoryContextScope& operator=(const MemoryContextScope& rhs_) { m_saved = rhs_.m_saved; return *this; }
};

static inline void Help_1()
{
    atexit_atonexit(atexit_NVHBAO_fDetailAO);
}

void init_NVHBAO_fDetailAO()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope(99);
            SettingT_INIPrefSettingCollection_InitCollection();
            SettingT_INIPrefSettingCollection_pCollection->Add(&NVHBAO_fDetailAO);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fDetailAO).SettingInit::SettingInit();
    {
        atexit_atonexit(atexit_NVHBAO_fDetailAO);
    }
}
}   // namespace ns_init_NVHBAO_fDetailAO

// @f4 0x142af64f0  bsgraphics/win32/BSGraphicsRenderer.cpp:87
namespace ns_init_NVHBAO_fPowerExponent {

extern Setting NVHBAO_fPowerExponent;
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
__declspec(noalias) unsigned int SettingT_INIPrefSettingCollection_InitCollection() throw();
void atexit_NVHBAO_fPowerExponent();
int atexit_atonexit(void (*apFunc)());

struct MemoryContextScope
{
    unsigned int m_saved;
    MemoryContextScope(uint32_t context) : m_saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = m_saved; }
    MemoryContextScope& operator=(const MemoryContextScope& rhs_) { m_saved = rhs_.m_saved; return *this; }
};

static inline void Help_1()
{
    atexit_atonexit(atexit_NVHBAO_fPowerExponent);
}

void init_NVHBAO_fPowerExponent()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope(99);
            SettingT_INIPrefSettingCollection_InitCollection();
            SettingT_INIPrefSettingCollection_pCollection->Add(&NVHBAO_fPowerExponent);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fPowerExponent).SettingInit::SettingInit();
    {
        atexit_atonexit(atexit_NVHBAO_fPowerExponent);
    }
}
}   // namespace ns_init_NVHBAO_fPowerExponent

// @f4 0x142af6570  bsgraphics/win32/BSGraphicsRenderer.cpp:85
namespace ns_init_NVHBAO_fRadius {

extern Setting NVHBAO_fRadius;
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
__declspec(noalias) unsigned int SettingT_INIPrefSettingCollection_InitCollection() throw();
void atexit_NVHBAO_fRadius();
int atexit_atonexit(void (*apFunc)());

struct MemoryContextScope
{
    unsigned int m_saved;
    MemoryContextScope(uint32_t context) : m_saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = m_saved; }
    MemoryContextScope& operator=(const MemoryContextScope& rhs_) { m_saved = rhs_.m_saved; return *this; }
};

static inline void Help_1()
{
    atexit_atonexit(atexit_NVHBAO_fRadius);
}

void init_NVHBAO_fRadius()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope(99);
            SettingT_INIPrefSettingCollection_InitCollection();
            SettingT_INIPrefSettingCollection_pCollection->Add(&NVHBAO_fRadius);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fRadius).SettingInit::SettingInit();
    {
        atexit_atonexit(atexit_NVHBAO_fRadius);
    }
}
}   // namespace ns_init_NVHBAO_fRadius
