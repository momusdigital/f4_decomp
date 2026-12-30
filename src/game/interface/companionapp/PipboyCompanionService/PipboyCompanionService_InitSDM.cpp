#include "f4_common.h"

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class PipboyCompanionService;

inline void* operator new(size_t, void* p) throw() { return p; }

template <class T>
class BSCompanionService
{
public:
    void Initialize() throw();
};

class PipboyCompanionService : public BSCompanionService<PipboyCompanionService>
{
public:
    PipboyCompanionService() throw();
    static void InitSDM();
    char pad[0x1f8];
};

extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;   // pinstanceS
extern char BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer;                      // cBuffer

// src: PC_PDB_2019 0x1409fd0c0
void PipboyCompanionService::InitSDM()
{
    ScopedMemoryContext scope(0);
    PipboyCompanionService* instance = BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;
    if (!instance)
    {
        instance = new (&BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer) PipboyCompanionService();
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService = instance;
    }
    instance->Initialize();
}
