#define _VARIADIC_MAX 10
#include <functional>
#include "MemoryManager.h"

namespace BSPlatform
{
	enum BNetResult
	{
		BNetResult_None = 0
	};
	class BSUserContent { public: int x; };
	class BSModsManager
	{
	public:
		void call(BNetResult, unsigned __int64, class BSPlatform::BSUserContent const &, BNetResult*, BSModsManager*);
	};
};

typedef void (__cdecl BSPlatform::BSModsManager::*PmfType)(BSPlatform::BNetResult, unsigned __int64, class BSPlatform::BSUserContent const &, BSPlatform::BNetResult*, BSPlatform::BSUserContent*);

typedef std::_Pmf_wrap<PmfType, void, BSPlatform::BSModsManager,
	BSPlatform::BNetResult, unsigned __int64, class BSPlatform::BSUserContent const &, BSPlatform::BNetResult*, BSPlatform::BSUserContent*,
	std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> MyPmf;

typedef std::_Bind<1, void, MyPmf,
	BSPlatform::BSModsManager* const, std::_Ph<1>&, std::_Ph<2>&, std::_Ph<3>&, BSPlatform::BNetResult*, BSPlatform::BSUserContent*,
	std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> MyBind;

typedef void FnType(BSPlatform::BNetResult, unsigned __int64, class BSPlatform::BSUserContent const &);

struct MMHelper : MemoryManager
{
	static void upd(char* a, unsigned int* b) { UpdateInitState(a, b); }
};

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

namespace std
{
	__declspec(dllimport, noreturn) void _Xbad_alloc();
}

__forceinline void* __cdecl operator new(unsigned __int64 n)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MMHelper::upd((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* p = MemoryManager_Instance_cbuffer.Allocate(n, 0, false);
	if (!p)
		std::_Xbad_alloc();
	return p;
}

// src: PC_PDB_2019 0x142585a60
template std::function<FnType>::function(MyBind&&);
