#include "f4_common.h"

namespace Scaleform
{
	namespace GFx
	{
		class Resource
		{
		public:
			void Release();
		};
	}

	template <class C> class Ptr
	{
	public:
		~Ptr()
		{
			if (pObject)
				pObject->Release();
		}
		C* pObject;
	};

	namespace GFx
	{
		class MovieImpl
		{
		public:
			struct FontDesc
			{
				Ptr<Resource> pFont;     // 00
				Ptr<Resource> pMovieDef; // 08
			};
		};
	}

	template <class T>
	struct ConstructorMov
	{
		static void DestructArray(T* p, size_t count);
	};

	// src: PC_PDB_2019 0x1420ff5f0
	template <>
	void ConstructorMov<GFx::MovieImpl::FontDesc>::DestructArray(GFx::MovieImpl::FontDesc* p, size_t count)
	{
		p += count - 1;
		for (size_t i = 0; i < count; ++i, --p)
			p->~FontDesc();
	}
}
