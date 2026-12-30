#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>

// src: PC_PDB_2019 0x1425b4490

namespace BSPlatform
{
	enum BNetResult
	{
		BNET_RESULT_OK = 0,
		BNET_RESULT_FAILED = 1,
		BNET_RESULT_ABORTED = 2,
		BNET_RESULT_TIMED_OUT = 3,
		BNET_RESULT_PENDING = 4,
		BNET_RESULT_INVALID_ARGUMENT = 5,
		BNET_RESULT_SERVICE_UNAVAILABLE = 6,
		BNET_RESULT_NOT_LOGGED_IN = 7,
	};

	class BSBethesdaPlatform;

	class BSBNetAccountManager
	{
	public:
		BNetResult UnlinkSteam(char const* apPassword);

	private:
		void UnlinkSyncCallback(BNetResult aeResult, unsigned long long auiRequestId, BNetResult* apResult);

		BSBethesdaPlatform* pParent;
		int iEntitlementsProductId;
	};
}

extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(char* apMemoryManager, int* apInitFence);
void* MemoryManager_Allocate(char* apMemoryManager, unsigned long long auiSize, int aiAlignment, bool abAligned);
bool BSPlatform_BSBNetAccountManager_IsLoggedIn(BSPlatform::BSBNetAccountManager const* apThis, bool abCheckService);
unsigned long long BSPlatform_BSBNetAccountManager_UnlinkSteamAsync(BSPlatform::BSBNetAccountManager* apThis, char const* apPassword,
	std::function<void(BSPlatform::BNetResult, unsigned long long)> aCallback);
BSPlatform::BNetResult BSPlatform_BSBethesdaPlatform_FlushRequest(BSPlatform::BSBethesdaPlatform* apThis, unsigned long long auiRequestId);

inline void* operator new(size_t auiSize)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

	void* pMemory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
	if (!pMemory)
		std::_Xbad_alloc();
	return pMemory;
}

BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::UnlinkSteam(char const* apPassword)
{
	BNetResult eresult = BNET_RESULT_PENDING;

	if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, false))
	{
		unsigned long long uiRequestId = BSPlatform_BSBNetAccountManager_UnlinkSteamAsync(this, apPassword,
			std::bind(&BSBNetAccountManager::UnlinkSyncCallback, this,
				std::placeholders::_1, std::placeholders::_2, &eresult));
		BSPlatform_BSBethesdaPlatform_FlushRequest(pParent, uiRequestId);
		return eresult;
	}
	return BNET_RESULT_NOT_LOGGED_IN;
}
