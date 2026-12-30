// Functions of bnet/TransportFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142647d80
struct OptionalStorage
{
    char storage[8];
    bool hasData;

    OptionalStorage() : hasData(false) {}
    OptionalStorage(const OptionalStorage& arOther) : hasData(arOther.hasData)
    {
        if (hasData)
            *storage = *arOther.storage;
    }
    ~OptionalStorage()
    {
        if (hasData)
            hasData = false;
    }
};

struct ValueArg
{
    void* pValue;
    ~ValueArg()
    {
        if (pValue)
            pValue = 0;
    }
};

struct OwnedResult
{
    void* pObject;
    void (*pDeleter)(void*);

    OwnedResult() : pObject(0), pDeleter(0) {}
    ~OwnedResult()
    {
        if (pDeleter)
            pDeleter(pObject);
    }
};

struct GlobalContext
{
    OptionalStorage bnet_Network_GetHttpRequestTimeout();
};

extern GlobalContext* bnet_g_bnet;

OwnedResult bnet_TransportFactory_Create_Optional(void* apSource, ValueArg aValue, const OptionalStorage& arOptional);

// src: reasoned (bnet wrapper forwarding optional context value to factory)
OwnedResult bnet_TransportFactory_Create(void* apSource, ValueArg aValue)
{
    OptionalStorage kOpt = bnet_g_bnet->bnet_Network_GetHttpRequestTimeout();
    return bnet_TransportFactory_Create_Optional(apSource, aValue, kOpt);
}
