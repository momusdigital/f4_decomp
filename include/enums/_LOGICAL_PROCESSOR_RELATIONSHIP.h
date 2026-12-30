// _LOGICAL_PROCESSOR_RELATIONSHIP
// src: PC_PDB_2019
#pragma once

enum _LOGICAL_PROCESSOR_RELATIONSHIP
{
    RelationProcessorCore,
    RelationNumaNode,
    RelationCache,
    RelationProcessorPackage,
    RelationGroup,
    RelationAll = 0xffff,
};
