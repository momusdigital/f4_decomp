// Functions of bnet/UgcPreviewUploadRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <string.h>

// @f4 0x14263ddc0
struct Object;

struct Object
{
	void** pVtable;
};

extern char str_ugc_content_upload_preview[];
extern void* bnet_UgcPreviewUploadRequest_vftable[];
void bnet_UgcUploadRequest_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* bnet_UgcPreviewUploadRequest_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	bnet_UgcUploadRequest_ctor(apThis, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5, auiArg6, str_ugc_content_upload_preview, auiArg7);
	apThis->pVtable = bnet_UgcPreviewUploadRequest_vftable;
	return apThis;
}
