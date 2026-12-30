#pragma once
#include "f4_common.h"
#include "shared/TreeBlock.h"

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};
