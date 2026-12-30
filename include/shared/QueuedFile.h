#pragma once
#include "f4_common.h"

// The QueuedFile base (vtable ??_7QueuedFile@@6B@ installed by its teardown QueuedFile_dtor): a reference-counted
// object at +0x48 and an owned allocation at +0x50 are the fields that teardown names.
class QueuedFile
{
public:
	virtual ~QueuedFile();

	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_object;   // 48
	void* m_buffer;   // 50
	void* m_unk58;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetChildCount() const;
    bool GetAllChildrenFinished() const;
    bool QQueueing() const;
    void QueueMe();
    void CheckFinished();
    void AddChild(QueuedFile *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void BeginQueuing();
    void SetParent(QueuedFile *);
    void NotifyChildFinished();
    unsigned int GetChildCountFinished() const;
};
