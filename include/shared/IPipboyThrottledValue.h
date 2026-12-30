#pragma once
#include "f4_common.h"

class IPipboyThrottledValue
{
public:
	virtual ~IPipboyThrottledValue();
	virtual void Update() = 0;
};
