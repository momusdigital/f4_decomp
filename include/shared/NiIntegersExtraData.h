#pragma once
#include "f4_common.h"

class NiCloningProcess;
class NiObject;
struct NiIntegersExtraData {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiIntegersExtraData *, NiCloningProcess &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    void SetArray(const unsigned int, const int *);
};
