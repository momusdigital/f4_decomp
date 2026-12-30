#pragma once
#include "f4_common.h"
#include "shared/DeleterPtrStub.h"

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};
