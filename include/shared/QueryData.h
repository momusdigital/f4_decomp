#pragma once
#include "f4_common.h"

// Packs its arguments into a query record and hands the visitor a pointer to a pointer to it.
struct QueryData
{
    void* first;
    void* second;
    float radius;
    float radiusSquared;
    bool flagA;
    bool flagB;
};
