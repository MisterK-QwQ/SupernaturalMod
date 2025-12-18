#include "Memory.h"

#include <winternl.h> 

uintptr_t MemUtils::ModuleBase(const char* ModuleName)
{
	PPEB_LDR_DATA Ldr = ((PTEB)__readgsqword(FIELD_OFFSET(NT_TIB, Self)))->ProcessEnvironmentBlock->Ldr; void* ModBase = nullptr;
	for (PLIST_ENTRY CurEnt = Ldr->InMemoryOrderModuleList.Flink; CurEnt != &Ldr->InMemoryOrderModuleList; CurEnt = CurEnt->Flink) {
		LDR_DATA_TABLE_ENTRY* pEntry = CONTAINING_RECORD(CurEnt, LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks);
		PUNICODE_STRING BaseDllName = (PUNICODE_STRING)&pEntry->Reserved4[0];
		if (!ModuleName || Utils::StrCmp(ModuleName, BaseDllName->Buffer, false))
			return (uintptr_t)pEntry->DllBase;
	}
	return 0;
}

ULONG64 MemUtils::GetExport(ULONG64 hDll, const char* Name)
{
	PIMAGE_NT_HEADERS NT_Head = (PIMAGE_NT_HEADERS)(hDll + ((PIMAGE_DOS_HEADER)hDll)->e_lfanew);
	PIMAGE_EXPORT_DIRECTORY ExportDir = (PIMAGE_EXPORT_DIRECTORY)(hDll + NT_Head->OptionalHeader.DataDirectory[0].VirtualAddress);

	for (DWORD i = 0; i < ExportDir->NumberOfNames; i++)
	{
		USHORT Ordinal = ((USHORT*)(hDll + ExportDir->AddressOfNameOrdinals))[i];
		const char* ExpName = (const char*)hDll + ((DWORD*)(hDll + ExportDir->AddressOfNames))[i];

		for (int i = 0; ExpName[i] == Name[i]; i++) if (!ExpName[i])
			return hDll + ((DWORD*)(hDll + ExportDir->AddressOfFunctions))[Ordinal];
	} return 0;
}

bool MemUtils::IsValidCheck(void* m_pPointer)
{
	if (reinterpret_cast<DWORD64>(m_pPointer) <= 0x400000 || reinterpret_cast<DWORD64>(m_pPointer) >= 0x7fffffffffff)
		return false;

	return true;
}

uintptr_t MemUtils::SignatureScan(uintptr_t _module, const char* pattern)
{
	uintptr_t moduleAddress = _module;

	auto patternToByte = [](const char* pattern, int* outBytes, int& outSize)
		{
			outSize = 0;
			const char* current = pattern;

			while (*current)
			{
				if (*current == '?')
				{
					outBytes[outSize++] = -1;
					++current;
					if (*current == '?')
						++current;
				}
				else
				{
					char byteStr[3] = { 0 };
					byteStr[0] = *current;
					byteStr[1] = *(current + 1);
					outBytes[outSize++] = Utils::CustomStrtoul(byteStr, nullptr, 16);
					current += 2;
				}

				while (*current == ' ') ++current; // Skip spaces.
			}
		};

	const auto dosHeader = (PIMAGE_DOS_HEADER)moduleAddress;
	const auto ntHeaders = (PIMAGE_NT_HEADERS)((uint8_t*)moduleAddress + dosHeader->e_lfanew);

	const auto sizeOfImage = ntHeaders->OptionalHeader.SizeOfImage;
	auto scanBytes = reinterpret_cast<uint8_t*>(moduleAddress);

	int patternBytes[256]; // Fixed-size array for pattern.
	int patternSize = 0;

	patternToByte(pattern, patternBytes, patternSize);

	for (uintptr_t i = 0; i < sizeOfImage - patternSize; ++i)
	{
		bool found = true;
		for (int j = 0; j < patternSize; ++j)
		{
			if (scanBytes[i + j] != patternBytes[j] && patternBytes[j] != -1)
			{
				found = false;
				break;
			}
		}
		if (found)
		{
			return reinterpret_cast<uintptr_t>(&scanBytes[i]);
		}
	}
	return NULL;
}

uintptr_t MemUtils::SignatureScan(const char* _module, const char* pattern){
	uintptr_t moduleaddr = MemUtils::ModuleBase(_module);
	return SignatureScan(moduleaddr, pattern);
}

uintptr_t MemUtils::getOffsetSignatureScan(uintptr_t _module, const char* szSignature, int offset, int instructionLength)
{
	uintptr_t sigOffset = SignatureScan(_module, szSignature);
	if (!sigOffset) return 0;

	int32_t relativeOffset = *reinterpret_cast<int32_t*>(sigOffset + offset);
	return sigOffset + instructionLength + relativeOffset;
}

uintptr_t MemUtils::getOffsetSignatureScan(const char* _module, const char* szSignature, int offset, int instructionLength)
{
	uintptr_t moduleaddr = MemUtils::ModuleBase(_module);
	return getOffsetSignatureScan(moduleaddr, szSignature, offset, instructionLength);
}
