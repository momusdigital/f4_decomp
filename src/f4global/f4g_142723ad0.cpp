#include "f4_common.h"
#include "BSFixedString.h"
typedef uint64_t vfunc_t(...);

class BSStorage;
namespace BSScript {
class CompiledScriptLoader;
class ErrorLogger;
class ICachedErrorMessage;
namespace Internal {
class ReadableStringTable;
}
namespace UnlinkedTypes {
class Function;
}
}
namespace BSScript {
namespace Internal {
class ReadableStringTable {
public:
    bool ReadString(::BSStorage const &, ::BSFixedString &) const;
};
}
class CompiledScriptLoader {
protected:
    bool ReadFunction(::BSFixedString & arsName, ::BSScript::UnlinkedTypes::Function *& arpResult);
    bool ReadFunctionData(::BSFixedString const &, ::BSScript::UnlinkedTypes::Function *&);
};
class ErrorLogger {
public:
    enum Severity {};
    friend class ::BSScript::CompiledScriptLoader;
private:
    void PostCachedError(::BSScript::ICachedErrorMessage const &, char const *, ::BSScript::ErrorLogger::Severity);
};
}

extern uint8_t DAT_142d8dce0;
uint8_t FUN_141b41ca0(uint8_t *);
void FUN_141b41e60(uint8_t *);

uint8_t FUN_14270a120(uint8_t *);
void FUN_14270a140(uint8_t *);

// src: PC_PDB_2019 0x142723ad0
bool BSScript::CompiledScriptLoader::ReadFunction(::BSFixedString & arsName, ::BSScript::UnlinkedTypes::Function *& arpResult)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arsName;
    uint8_t ** a2 = (uint8_t **)&arpResult;
    uint8_t *this_00;
    bool v1;
    uint8_t *this_01;
    char *v2;
    struct { uint8_t **f0; char *f1; } m_s28;
    uint8_t s18[16];

    v1 = ((::BSScript::Internal::ReadableStringTable *)((uint8_t *)(self + 0x18)))->ReadString(*(::BSStorage const *)(*(uint8_t **)(self + 0x10)), *(::BSFixedString *)(a1));
    if (!v1) {
        this_01 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x10) + 0x40)))(*(int64_t **)(self + 0x10));
        v2 = ((char *)(((::BSFixedString *)(this_01))->QString()));
        this_00 = *(uint8_t **)(self + 8);
        FUN_14270a120((uint8_t *)&m_s28.f0);
        m_s28.f0 = (uint8_t **)(&DAT_142d8dce0);
        m_s28.f1 = "Error reading function name from store.";
        FUN_141b41ca0(s18);
        ((::BSScript::ErrorLogger *)(this_00))->PostCachedError(*(::BSScript::ICachedErrorMessage const *)((uint8_t *)&m_s28.f0), (char const *)(v2), (::BSScript::ErrorLogger::Severity)(3));
        FUN_141b41e60(s18);
        FUN_14270a140((uint8_t *)&m_s28.f0);
    }
    else {
        v1 = ((::BSScript::CompiledScriptLoader *)(self))->ReadFunctionData(*(::BSFixedString const *)(a1), *(::BSScript::UnlinkedTypes::Function * *)(a2));
        if (v1) {
            return true;
        }
    }
    return false;
}
