#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
extern bool operator==(const BSFixedString&,const char*);
class GeneratorNameStorage {const char* m_stringAndFlag;public:const char* cString() const {return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag)&~static_cast<uintptr_t>(1));}};
class hkbGenerator
{
    unsigned char nodeLayout[56];
    GeneratorNameStorage m_name;
    unsigned char generatorLayout[72];
public:
    const char* getName() const {return m_name.cString();}
};
class hkbManualSelectorGenerator : public hkbGenerator {public: hkArray<hkbGenerator*> m_generators;};
inline bool GeneratorMatchesName(const hkbManualSelectorGenerator& selector,unsigned int index,const BSFixedString& name)
{
    if(index>=static_cast<unsigned int>(selector.m_generators.getSize())) return false;
    const hkbGenerator* generator=selector.m_generators[static_cast<int>(index)];
    return generator && name==generator->getName();
}
// src: PC_PDB_2019 0x141730ac0
unsigned int GetManualSelectorIndexFromIndexAndName(const hkbManualSelectorGenerator& arManualSelector,unsigned int aIndex,const BSFixedString& arGeneratorName)
{
    const unsigned int count=arManualSelector.m_generators.getSize();
    unsigned int result=aIndex;
    if(!GeneratorMatchesName(arManualSelector,aIndex,arGeneratorName)) result=0xffffffff;
    unsigned int index=0;
    if(result==0xffffffff) {
        while(result==0xffffffff) {
            if(index>=count) break;
            const hkbGenerator* generator=arManualSelector.m_generators[static_cast<int>(index)];
            if(generator && arGeneratorName==generator->getName()) result=index;
            ++index;
        }
    }
    return result;
}
