#pragma once
#include "f4_common.h"

struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};
