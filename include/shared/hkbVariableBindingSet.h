#pragma once
#include "f4_common.h"

class hkbVariableBindingSet
{
public:
    struct Binding;

    const Binding* findBindingByMemberPath(const char* memberPath) const;  // src: PC_PDB_2019 0x1419b65e0
};
