#include "f4_common.h"
#include <string.h>
#include <vector>
#include <string>
#include "MemoryManager.h"

inline void* operator new(size_t size)
{
	return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void operator delete(void* memory)
{
	MemoryManager::Instance().Deallocate(memory, false);
}

template <class T>
class FR2MatrixVTC
{
public:
	std::vector<T> data;
	unsigned int nrows;
	unsigned int ncols;

	unsigned int numRows() const { return nrows; }
	unsigned int numCols() const { return ncols; }
	const T& rc(size_t row, size_t col) const { return data[row * ncols + col]; }

	// row view; layout (p, n) as in the symbols of the unit
	class RowConstT
	{
	public:
		RowConstT(const T* p_, size_t n_) : p(p_), n(n_) {}
		const T& operator[](size_t i) const { return p[i]; }
	private:
		const T* p;
		const size_t n;
	};
	RowConstT operator[](size_t row) const { return RowConstT(data.data() + row * ncols, ncols); }
};

struct FanFgResidualS
{
	float resOffset;
	float resScale;
	FR2MatrixVTC<float> resMode[2][2];
};

struct FanFgFileDataS
{
	unsigned int egmKey;
	unsigned int egtKey;
	FR2MatrixVTC<float> coord[2][2];
	std::vector<FanFgResidualS> residualCtrls;
	std::vector<unsigned char> detailTexJpeg;
};

enum FutErrorCodeE
{
	futErrorFileFormat = 6
};

void futSetLastError(FutErrorCodeE code, std::string message);

// @f4-second-body 0x142931fc0
void appendToBuffer(std::vector<char>& buffer, const void* data, unsigned int elemSize, unsigned int numElems)
{
	const char* bytes = (const char*)data;
	for (unsigned int i = 0; i < numElems; ++i)
	{
		for (unsigned int j = 0; j < elemSize; ++j)
			buffer.push_back(bytes[j]);
		bytes += elemSize;
	}
}

// Q14: rounding helper of the unit (scale to fixed point, round half up)
inline short fanCoordToShort(float val)
{
	const double scale = 1000.0;
	double scaled = val * scale + 0.5;
	int result = (int)scaled;
	if (!(scaled > 0.0) && (double)result != scaled)
		--result;
	return (short)result;
}

inline void fanCoordToShort(float val, short& out)
{
	out = fanCoordToShort(val);
}

static const char* const fanFgFileId = "FRFG0001";

// src: PC_PDB_2019 0x142930d00
bool fanWriteFgToBuffer(std::vector<char>& buffer, const FanFgFileDataS& fgData)
{
	buffer.resize(8);
	memcpy(&buffer[0], fanFgFileId, 8);

	unsigned int numResiduals = (unsigned int)fgData.residualCtrls.size();
	unsigned int hasDetailImg = fgData.detailTexJpeg.size() > 0;
	unsigned int numGs = fgData.coord[0][0].numRows();
	unsigned int numGa = fgData.coord[0][1].numRows();
	unsigned int numTs = fgData.coord[1][0].numRows();
	unsigned int numTa = fgData.coord[1][1].numRows();

	appendToBuffer(buffer, &fgData.egmKey, 4, 1);
	appendToBuffer(buffer, &fgData.egtKey, 4, 1);
	appendToBuffer(buffer, &numGs, 4, 1);
	appendToBuffer(buffer, &numGa, 4, 1);
	appendToBuffer(buffer, &numTs, 4, 1);
	appendToBuffer(buffer, &numTa, 4, 1);
	appendToBuffer(buffer, &numResiduals, 4, 1);
	appendToBuffer(buffer, &hasDetailImg, 4, 1);

	unsigned int bufferSize = 40;

	if (numGs > 0)
	{
		std::vector<short> tmpVect;
		tmpVect.resize(numGs);
		for (unsigned int i = 0; i < numGs; ++i)
			tmpVect[i] = fanCoordToShort(fgData.coord[0][0].rc(i, 0));
		appendToBuffer(buffer, &tmpVect[0], 2, numGs);
		bufferSize += numGs * 2;
	}
	if (numGa > 0)
	{
		std::vector<short> tmpVect;
		tmpVect.resize(numGa);
		for (unsigned int i = 0; i < numGa; ++i)
			tmpVect[i] = fanCoordToShort(fgData.coord[0][1].rc(i, 0));
		appendToBuffer(buffer, &tmpVect[0], 2, numGa);
		bufferSize += numGa * 2;
	}
	if (numTs > 0)
	{
		std::vector<short> tmpVect;
		tmpVect.resize(numTs);
		for (unsigned int i = 0; i < numTs; ++i)
			tmpVect[i] = fanCoordToShort(fgData.coord[1][0].rc(i, 0));
		appendToBuffer(buffer, &tmpVect[0], 2, numTs);
		bufferSize += numTs * 2;
	}
	if (numTa > 0)
	{
		std::vector<short> tmpVect;
		tmpVect.resize(numTa);
		for (unsigned int i = 0; i < numTa; ++i)
			tmpVect[i] = fanCoordToShort(fgData.coord[1][1].rc(i, 0));
		appendToBuffer(buffer, &tmpVect[0], 2, numTa);
		bufferSize += numTa * 2;
	}

	if (numResiduals > 0)
	{
		std::vector<short> tmpVect;
		for (unsigned int i = 0; i < numResiduals; ++i)
		{
			for (int a = 0; a < 2; ++a)
			{
				for (int b = 0; b < 2; ++b)
				{
					unsigned int numElems = fgData.residualCtrls[i].resMode[a][b].numCols();
					if (numElems != fgData.coord[a][b].numRows())
					{
						futSetLastError(futErrorFileFormat, "string buffer");
						return false;
					}
					tmpVect.resize(numElems);
					for (unsigned int j = 0; j < numElems; ++j)
					{
						fanCoordToShort(fgData.residualCtrls[i].resMode[a][b][0][j], *(tmpVect.begin() + j));
					}
					appendToBuffer(buffer, &tmpVect[0], 2, numElems);
					bufferSize += numElems * 2;
				}
			}
			appendToBuffer(buffer, &fgData.residualCtrls[i].resOffset, 4, 1);
			bufferSize += 4;
		}
	}

	if (hasDetailImg)
	{
		unsigned int imgSize = (unsigned int)fgData.detailTexJpeg.size();
		appendToBuffer(buffer, &imgSize, 4, 1);
		appendToBuffer(buffer, &fgData.detailTexJpeg[0], 1, imgSize);
		bufferSize += 4 + imgSize;
	}

	return bufferSize == buffer.size();
}
