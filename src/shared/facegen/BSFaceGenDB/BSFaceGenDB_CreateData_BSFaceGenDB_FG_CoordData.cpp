#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <string>

// src: PC_PDB_2019 0x14066dc80
// Shared/FaceGen/BSFaceGenDB.cpp: BSFaceGenDB::`anonymous namespace'::CreateData<BSFaceGenDB::FG::CoordData>

inline void __cdecl operator delete(void* apMemory) throw() { MemoryManager::Instance().Deallocate(apMemory, false); }

extern __declspec(thread) int etMemContextS;   // current memory context

struct AutoMemContext
{
	AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
	~AutoMemContext() { etMemContextS = iOld; }
	int iOld;
};

namespace BSResource
{
	class Stream;
}

template <class T, class RefCount>
class BSTSmartPointer
{
public:
	T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

class FutBinaryFileC
{
public:
	virtual ~FutBinaryFileC();

	std::string m_name;    // 08
	char m_pad28[0x38];    // 28
};

class BSResourceFaceGenBinaryFile : public FutBinaryFileC
{
public:
	virtual ~BSResourceFaceGenBinaryFile() { close(); }

	bool openForRead(const std::string& arName, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream);
	virtual void close();
};

// 0x140669dd0: constructs a BSResourceFaceGenBinaryFile in place
unsigned char* InitializeBSResourceFaceGenBinaryFile(unsigned char* apFile, const void* apID);

void BSFixedString_ctor_char(BSFixedString* apString, const char* apText);   // BSFixedString::BSFixedString(const char*)

// BSFixedString member constructed from a C string
struct FixedName
{
	FixedName(const char* apText) { BSFixedString_ctor_char(&sName, apText); }
	BSFixedString sName;
};

struct FanFgFileDataS
{
	FanFgFileDataS();
	char m_data[0xb8];
};

bool fanReadFgFile(FutBinaryFileC& arFile, FanFgFileDataS& arData);

namespace BSFaceGenDB
{
	namespace FG
	{
		struct CoordData
		{
			__forceinline CoordData(FutBinaryFileC& arFile) : uiVersion(0), sName(arFile.m_name.c_str()) { fanReadFgFile(arFile, kData); }

			static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

			unsigned int uiVersion;   // 00
			FixedName sName;          // 08
			FanFgFileDataS kData;     // 10
		};
	}
}

BSFaceGenDB::FG::CoordData* BSFaceGenDB_CreateData_BSFaceGenDB_FG_CoordData(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream,
	const char* apNameText, const std::string& arID)
{
	AutoMemContext kMemContext(0x4d);
	BSFaceGenDB::FG::CoordData* pData = 0;
	// The local BSResourceFaceGenBinaryFile: constructed in place by 0x140669dd0 (bound in the symbol map as
	// InitializeBSResourceFaceGenBinaryFile) and destroyed with the class's inline destructor.
	union
	{
		unsigned char acBuffer[sizeof(BSResourceFaceGenBinaryFile)];
		void* pAlign;
	} facegenFile;
	InitializeBSResourceFaceGenBinaryFile(facegenFile.acBuffer, &arID);
	BSResourceFaceGenBinaryFile& kFile = *reinterpret_cast<BSResourceFaceGenBinaryFile*>(facegenFile.acBuffer);
	if (kFile.openForRead(std::string(apNameText), arspStream))
	{
		pData = new BSFaceGenDB::FG::CoordData(kFile);
	}
	kFile.BSResourceFaceGenBinaryFile::~BSResourceFaceGenBinaryFile();
	return pData;
}
