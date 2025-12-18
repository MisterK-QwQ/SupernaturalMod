#pragma once
#include "../Utils/Utils.h"

#define INRANGE(x, a, b) (x >= a && x <= b)
#define GET_BYTE(x) (GET_BITS(x[0]) << 4 | GET_BITS(x[1]))
#define GET_BITS(x) (INRANGE((x & (~0x20)), 'A', 'F') ? ((x & (~0x20)) - 'A' + 0xa) : (INRANGE(x, '0', '9') ? x - '0' : 0))


namespace MemUtils
{
	 uintptr_t ModuleBase(const char* ModuleName);

	 ULONG64 GetExport(ULONG64 hDll, const char* Name);

	 bool IsValidCheck(void* m_pPointer);

	 uintptr_t SignatureScan(uintptr_t _module, const char* pattern);
	 uintptr_t SignatureScan(const char* _module, const char* pattern);

	uintptr_t getOffsetSignatureScan(uintptr_t _module, const char* szSignature, int offset, int instructionLength);
	uintptr_t getOffsetSignatureScan(const char* _module, const char* szSignature, int offset, int instructionLength);

};

