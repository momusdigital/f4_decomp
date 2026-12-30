#include "f4_common.h"
#include "hkPlanarPrelude.h"

class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
    hkArray<hkVector4f> quads;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetQuadVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b420
template<> bool BShkbAnimationGraph::GetQuadVariableImplHelper<hkVector4f>(const BSFixedString& arVarName, hkVector4f& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    arVal = set->quads[set->words[index]];
    return true;
}

