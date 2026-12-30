#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "shared/BSEventFlag.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
	MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (namespace and enumeration names and enumerators of the stand-in types)
namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1,
		SkipChildren = 2
	};
}

// src: PDB 1.10.155 (the constructors, the destructor, its parameters, QString and the member)
class BSFixedStringCS
{
public:
	BSFixedStringCS(BSFixedStringCS&& aRhs);
	BSFixedStringCS(const BSFixedStringCS& aRhs);
	BSFixedStringCS(const char* apString);
	BSFixedStringCS();
	~BSFixedStringCS();
	BSFixedStringCS& operator=(const BSFixedStringCS& aRhs);
	BSFixedStringCS& operator<<(const char* apString);

	const char* QString() const;

	BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class template BSTArray over the kit allocator and base: the constructor, the destructor, the
// subscript, AddUninitialized, Add, Clear and InitialReserve)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
	BSTArray() {}
	~BSTArray() { Clear(true); }

	T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
	const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

	bool InitialReserve(unsigned int auiCount)
	{
		return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), auiCount, sizeof(T));
	}

	unsigned int AddUninitialized()
	{
		return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
	}

	unsigned int Add(T&& arItem)
	{
		const unsigned int uiIndex = AddUninitialized();
		T* pItem = &(*this)[uiIndex];
		new (pItem) T(static_cast<T&&>(arItem));
		return uiIndex;
	}

	void Clear(bool abFreeMemory)
	{
		T* pElement = static_cast<T*>(this->QBuffer());
		if (pElement)
		{
			const unsigned int uiCount = size;
			for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
			{
				pElement->~T();
				++pElement;
			}
			if (abFreeMemory) this->Deallocate();
			size = 0;
		}
	}
};

// src: PDB 1.10.155 (base; the compiler-generated destructor)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
	BSScrapArray() {}
};

namespace BSResource
{
	class Stream;
	class Location;

	// src: PDB 1.10.155 (the enumerators)
	enum ErrorCode
	{
		EC_NONE = 0,
		EC_NOT_EXIST = 1,
		EC_INVALID_PATH = 2,
		EC_FILE_ERROR = 3,
		EC_INVALID_TYPE = 4,
		EC_MEMORY_ERROR = 5,
		EC_BUSY = 6,
		EC_INVALID_PARAM = 7,
		EC_UNSUPPORTED = 8
	};

	struct Info;
	enum SeekMode;
	class AsyncStream;
	class ICacheDriveOp;
}


// src: PDB 1.10.155 (members, Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
	static T* Acquire(T* apPtr)
	{
		if (apPtr) apPtr->IncRef();
		return apPtr;
	}

	static void Release(T* apPtr)
	{
		if (apPtr && apPtr->DecRef() == 0) delete apPtr;
	}
};

// src: PDB 1.10.155 (members, the constructor, the destructor, GetPtr and the dereference)
template <class T, template <class> class TRefPolicy>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer() { TRefPolicy<T>::Release(pPtr); }

	T* operator->() const { return pPtr; }
	T* GetPtr() const { return pPtr; }

	T* pPtr;
};

namespace BSResource
{
	// src: PDB 1.10.155 (the destructor, virtual slots 1 to 4, the constructors, methods IncRef, DecRef, Open, Close, QWritable, OrUserFlags,
	// AndUserFlags, QFlags and QTotalSize with their parameters, the members at their offsets, the size, 0x10)
	class StreamBase
	{
	public:
		StreamBase(const StreamBase& arRhs);
		StreamBase(unsigned int auiTotalSize, bool abWritable);
		StreamBase();
		const StreamBase& operator=(const StreamBase& arRhs);

		virtual ~StreamBase();
		virtual ErrorCode DoOpen() = 0;
		virtual void DoClose() = 0;
		virtual unsigned __int64 DoGetKey() const;
		virtual ErrorCode DoGetInfo(Info& arInfo);

		unsigned int QTotalSize() const { return uiTotalSize; }
		unsigned int QFlags() const { return uiFlags; }

		unsigned int IncRef();

		unsigned int QWritable() const { return uiFlags & 1; }

		void OrUserFlags(unsigned int auiFlags)
		{
			unsigned int uiCurrentFlags;
			do
			{
				uiCurrentFlags = uiFlags;
			} while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), static_cast<long>(uiCurrentFlags | auiFlags), static_cast<long>(uiCurrentFlags)) != static_cast<long>(uiCurrentFlags));
		}

		unsigned int DecRef()
		{
			unsigned int uiSeenFlags = uiFlags;
			unsigned int uiOldFlags;
			unsigned int uiNewFlags;
			do
			{
				uiOldFlags = uiSeenFlags;
				uiNewFlags = uiOldFlags - 0x1000;
				uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), static_cast<long>(uiNewFlags), static_cast<long>(uiOldFlags));
			} while (uiSeenFlags != uiOldFlags);
			return uiNewFlags & 0xfffff000;
		}

		void AndUserFlags(unsigned int auiFlags)
		{
			unsigned int uiCurrentFlags;
			do
			{
				uiCurrentFlags = uiFlags;
			} while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), static_cast<long>(uiCurrentFlags & auiFlags), static_cast<long>(uiCurrentFlags)) != static_cast<long>(uiCurrentFlags));
		}

		ErrorCode Open(bool abBuffered, bool abFullReadHint)
		{
			unsigned int uiMask = abBuffered ? 0xa : 8;
			if (abFullReadHint) uiMask |= 6;
			OrUserFlags(uiMask);
			return DoOpen();
		}

		void Close()
		{
			AndUserFlags(0xfffffff1);
			DoClose();
		}

		unsigned int uiTotalSize;
		unsigned int uiFlags;
	};

	// src: PDB 1.10.155 (base, the destructor, the constructors, virtual slots 5 to 19, methods Open and Read with their
	// parameters, the size, 0x10)
	class Stream : public StreamBase
	{
	public:
		Stream(const Stream& arRhs);
		Stream(unsigned int auiTotalSize, bool abWritable);
		Stream();
		const Stream& operator=(const Stream& arRhs);

		virtual ~Stream();
		virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arpStream) const = 0;
		virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const = 0;
		virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, unsigned __int64& auiRead) const;
		virtual ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten) const = 0;
		virtual ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& auiPosition) const = 0;
		virtual ErrorCode DoSetEndOfStream();
		virtual ErrorCode DoPrefetchAt(unsigned __int64 auiOffset, unsigned __int64 auiBytes, unsigned int auiPriority) const;
		virtual ErrorCode DoStartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset,
		                                              unsigned int auiPriority, volatile unsigned int* apuiFlags, unsigned int& auiTag, BSEventFlag* apEvent) const;
		virtual ErrorCode DoWaitTags(volatile unsigned int* apuiFlags, unsigned int auiCount, BSEventFlag* apEvent) const;
		virtual ErrorCode DoPrefetchAll(unsigned int auiPriority) const;
		virtual bool DoGetName(BSFixedString& arResult) const;
		virtual ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arpStream) const;
		virtual bool DoQTaggedPrioritizedReadSupported() const;
		virtual ErrorCode DoCreateOp(BSTSmartPointer<ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>& arpOp, const char* apName) const;
		virtual bool DoGetIsFromArchive() const;

		ErrorCode Open(bool abBuffered, bool abFullReadHint) { return StreamBase::Open(abBuffered, abFullReadHint); }

		ErrorCode Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const
		{
			if (QWritable())
				return EC_UNSUPPORTED;
			return DoRead(apBuffer, auiBytes, auiRead);
		}
	};

	// src: PC_PDB_2019 0x141b7d440 (function and parameter names)
	ErrorCode GetOrCreateStream(const char* apNameText, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arpResult, bool abWriteable,
	                            Location* apOptionalStart);
}

namespace BSStringUtilities
{
	// src: PC_PDB_2019 0x1406273e0 (function and parameter names)
	template <class T, class TAllocator>
	void Split(const char* apString, const char* apSplitOn, BSTArray<T, TAllocator>& arSplitStrings, bool abAllowEmptyFields);
}

// src: PDB 1.10.155 (the player address settings)
extern SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMale;
extern SettingT<GameSettingCollection> sDefaultPlayerAddressFileMale;
extern SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayFemale;
extern SettingT<GameSettingCollection> sDefaultPlayerAddressFileFemale;

namespace
{
	// src: PC_PDB_2019 0x14062f080 (class, the virtual function in slot 0 and the function name and locals)
	// src: PDB 1.10.155 (class and virtual slot)
	class PADataVisitor
	{
	public:
		virtual BSContainer::ForEachResult VisitStringsImpl(const BSFixedString& arName, const BSFixedStringCS& arDisplay, const BSFixedString& arFile) = 0;

		void VisitEachPlayerAddress();
	};

	void PADataVisitor::VisitEachPlayerAddress()
	{
		char pfilename[260];
		strcpy_s(pfilename, sizeof(pfilename), "MISC\\PA.DAT");

		BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spstream;
		BSResource::GetOrCreateStream(pfilename, spstream, false, 0);

		BSContainer::ForEachResult eResult = BSContainer::Continue;
		if (spstream.GetPtr() != 0 && spstream->Open(true, true) == BSResource::EC_NONE)
		{
			if (spstream->QTotalSize() != 0)
			{
				unsigned int uiSize = spstream->QTotalSize();
				MemoryManager::AutoScrapBuffer buff(uiSize, 8);
				char* pText = static_cast<char*>(buff.pPtr);
				unsigned __int64 uiread = 0;
				spstream->Read(pText, uiSize, uiread);
				if (uiread == uiSize)
				{
					BSScrapArray<BSFixedStringCS> linesA;
					linesA.InitialReserve(512);
					{
						unsigned int uiTextSize = static_cast<unsigned int>(strlen(pText) + 1);
						MemoryManager::AutoScrapBuffer tokenBuffer(uiTextSize, 8);
						char* pTokens = static_cast<char*>(tokenBuffer.pPtr);
						strcpy_s(pTokens, uiTextSize, pText);
						linesA.Clear(true);

						char* pContext = 0;
						for (char* pToken = strtok_s(pTokens, "\r\n", &pContext); pToken;
						     pToken = strtok_s(0, "\r\n", &pContext))
						{
							linesA.Add(BSFixedStringCS(pToken));
						}
					}

					for (unsigned int uiLine = 0; uiLine < linesA.size && eResult == BSContainer::Continue; ++uiLine)
					{
						BSScrapArray<BSFixedStringCS> linedataA;
						linedataA.InitialReserve(3);
						BSStringUtilities::Split(linesA[uiLine].QString(), "\t", linedataA, true);
						if (linedataA.size == 3)
							eResult = VisitStringsImpl(BSFixedString(linedataA[0]), linedataA[1], BSFixedString(linedataA[2]));
					}
				}
			}
			spstream->Close();
		}

		if (eResult == BSContainer::Continue)
		{
			BSFixedString defaultname;
			BSFixedStringCS defaultdisplay;
			BSFixedString defaultfile;
			defaultdisplay << sDefaultPlayerAddressDisplayMale.uValue.str;
			defaultfile << sDefaultPlayerAddressFileMale.uValue.str;
			VisitStringsImpl(defaultname, defaultdisplay, defaultfile);
			defaultdisplay << sDefaultPlayerAddressDisplayFemale.uValue.str;
			defaultfile << sDefaultPlayerAddressFileFemale.uValue.str;
			VisitStringsImpl(defaultname, defaultdisplay, defaultfile);
		}
	}


}
