// Functions of Scaleform/kernel/SF_SysFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14235e790  Scaleform/kernel/SF_File.h:293
namespace ns_Scaleform_DelegatedFile_ctor {
namespace Scaleform {

class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore {};

template <class C, int S> class RefCountBase : public RefCountImpl {};

class File : public RefCountBase<File, 2> {};

}

void Scaleform_RefCountImpl_AddRef(Scaleform::File* apObject);

extern void* Scaleform_DelegatedFile_vftable[];

namespace Scaleform {

class DelegatedFile
{
public:
    DelegatedFile(File* pfile);

    RefCountImplCore kRefCount;
    File* pFile;
};

// src: PC_PDB_2019 0x14235e790
DelegatedFile::DelegatedFile(File* pfile)
{
    *reinterpret_cast<void***>(this) = Scaleform_DelegatedFile_vftable;
    if (pfile)
        Scaleform_RefCountImpl_AddRef(pfile);
    pFile = pfile;
}

}
}   // namespace ns_Scaleform_DelegatedFile_ctor

// @f4 0x14235e830  Scaleform/kernel/SF_SysFile.cpp:74
namespace ns_Scaleform_SysFile_ctor_SF_SysFile {
// src: PC_PDB_2019 0x14235e830

namespace Scaleform
{
	class MemoryHeap
	{
	public:
		virtual void Unk00();
		virtual void Unk01();
		virtual void Unk02();
		virtual void Unk03();
		virtual void Unk04();
		virtual void Unk05();
		virtual void Unk06();
		virtual void Unk07();
		virtual void Unk08();
		virtual void Unk09();
		virtual void* Alloc(size_t size, size_t align);
	};

	class RefCountImplCore
	{
	public:
		RefCountImplCore() : RefCount(1) {}
		virtual ~RefCountImplCore();

		volatile int RefCount;  // 08
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const void* Scaleform_SysFile_vftable[];  // SysFile vftable
extern const void* Scaleform_UnopenedFile_vftable[];  // UnopenedFile vftable

// RefCountImpl::Release
void Scaleform_RefCountImpl_Release(Scaleform::RefCountImplCore* object);

namespace Scaleform
{
	// A file object: the reference-counted core whose vftable is replaced by the concrete file class.
	struct FileObject
	{
		void SetVTable(const void* const* table) { *reinterpret_cast<const void* const**>(&core) = table; }

		RefCountImplCore core;  // 00
	};

	// Owning pointer: assigning a new object releases the old one without adding a reference.
	struct FilePtr
	{
		FilePtr& operator=(FileObject& src)
		{
			if (pObject)
				Scaleform_RefCountImpl_Release(&pObject->core);
			pObject = &src;
			return *this;
		}

		FileObject* pObject;
	};

	struct SysFile : FileObject
	{
		SysFile();

		FilePtr pFile;  // 10
	};

	inline FileObject* ConstructUnopenedFile(void* memory)
	{
		FileObject* file = static_cast<FileObject*>(memory);
		new (&file->core) RefCountImplCore;
		file->SetVTable(Scaleform_UnopenedFile_vftable);
		return file;
	}

	SysFile::SysFile()
	{
		pFile.pObject = 0;
		SetVTable(Scaleform_SysFile_vftable);

		void* memory = Scaleform_Memory_pGlobalHeap->Alloc(sizeof(FileObject), 0);
		pFile = *(memory ? ConstructUnopenedFile(memory) : 0);
	}
}
}   // namespace ns_Scaleform_SysFile_ctor_SF_SysFile
