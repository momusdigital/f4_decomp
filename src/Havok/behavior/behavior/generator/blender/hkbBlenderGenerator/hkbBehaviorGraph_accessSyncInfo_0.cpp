#include "f4_common.h"
#include "havok_base.h"

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index



class hkbGeneratorSyncInfo
{
public:
    hkbGeneratorSyncInfo() throw();
    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char pad00[0xa8];
};

class hkbNode
{
public:
    char pad00[0x78];
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char pad80[8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbNode* getNodeClone(hkbNode* node) const throw();

    template <int N>
    hkbGeneratorSyncInfo& accessSyncInfo(const hkbGenerator* gen);

    char pad88[0x1b0 - 0x88];
};

// src: PC_PDB_2019 0x1418cd5c0
template <>
hkbGeneratorSyncInfo& hkbBehaviorGraph::accessSyncInfo<0>(const hkbGenerator* gen)
{
    hkbGenerator* clone = static_cast<hkbGenerator*>(getNodeClone(const_cast<hkbGenerator*>(gen)));
    if (!clone->m_syncInfo)
        clone->m_syncInfo = new hkbGeneratorSyncInfo();
    return *clone->m_syncInfo;
}
