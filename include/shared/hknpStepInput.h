#pragma once
#include "f4_common.h"

class hkBlockStreamAllocator;

class hkThreadPool;
struct hknpStepInput
{
	float m_deltaTime;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	int m_numCpuThreads;
	int m_numSpuThreads;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void calcNumberOfThreads(const hkThreadPool *);
};
