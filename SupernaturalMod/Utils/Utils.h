#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <glm/glm/ext/matrix_clip_space.hpp>
#include <glm/glm/ext/matrix_relational.hpp>
#include <glm/glm/ext/matrix_transform.hpp>
#include <glm/glm/gtc/constants.hpp>
#include <glm/glm/mat4x4.hpp>
#include <glm/glm/trigonometric.hpp>
#include <Windows.h>
#include <cwctype> 
#include <filesystem>
#include <type_traits>
#include <format>
#include <string>
#include <algorithm>
#include <ctime>
#include <fstream>
#include <random>
#include <sstream>
#include <vector>
#include "easylogging++.h"
#include "xorstr.h"
#define LOGF(level, fmt, ...) LOG(level) << std::format(fmt, ##__VA_ARGS__)
#include "TimerUtil.h"

struct Vec3i;

class Utils {
public:
	static std::string toLower(std::string str) {
		std::transform(str.begin(), str.end(), str.begin(), [](unsigned char c) { return std::tolower(c); });
		return str;
	}
	static bool equalsIgnoreCase(const std::string& str1, const std::string& str2) {
		return toLower(str1) == toLower(str2);
	}
	static std::string Get(const std::string& url);
	static void DownloadFile(const std::string& url, const std::string& local_path);

	template <typename T>
	static T GetModuleptr(const char* szModule, const char* funname) {
		return reinterpret_cast<T>(GetProcAddress(GetModuleHandleA(szModule), funname));
	}

	template<typename CharT>
	static inline constexpr auto ToLower(CharT c) {
		if constexpr (std::is_same_v<CharT, wchar_t>) {
			return towlower(c);
		}
		else {
			return tolower(static_cast<unsigned char>(c));
		}
	}

	template <typename StrType, typename StrType2>
	static inline bool StrCmp(StrType Str, StrType2 InStr, bool Two)
	{
		if (!Str || !InStr) return false;
		wchar_t c1, c2;
		do
		{
			c1 = *Str++; c2 = *InStr++;
			c1 = ToLower(c1); c2 = ToLower(c2);
			if (!c1 && (Two ? !c2 : 1))
				return true;
		} while (c1 == c2); return false;
	}

	static inline unsigned long CustomStrtoul(const char* str, char** endptr, int base)
	{
		unsigned long result = 0;
		const char* current = str;

		// Skip leading whitespace
		while (*current == ' ' || *current == '\t' || *current == '\n' || *current == '\r')
			++current;

		// Process characters in the string
		while (*current)
		{
			char c = *current;
			int value = 0;

			if (c >= '0' && c <= '9')
				value = c - '0';
			else if (c >= 'a' && c <= 'f' && base == 16)
				value = c - 'a' + 10;
			else if (c >= 'A' && c <= 'F' && base == 16)
				value = c - 'A' + 10;
			else
				break; // Invalid character for the base

			if (value >= base)
				break; // Character out of range for the base

			result = result * base + value;
			++current;
		}

		if (endptr)
			*endptr = const_cast<char*>(current);

		return result;
	}

	static inline unsigned int m_wcslen(const wchar_t* str)
	{
		int cnt = 0;
		if (!str)
			return 0;
		for (; *str != '\0'; ++str)
			++cnt;
		return cnt;
	}

	static std::string WStringToString(const wchar_t* wstr);


	static __forceinline unsigned __int64 rotBy(int in, unsigned int by) {
		auto mut = static_cast<unsigned __int64>(in);
		return ((mut & 0x7FFFFFui64) | ((static_cast<unsigned int>(in) >> 8u) & 0x800000u) /*copy sign bit*/) << by;
	}

	static size_t posToHash(const Vec3i& pos);

	template <typename type>
	static inline auto lerp(type a, type b, float t) -> type {
		return a + t * (b - a);
	};

	static inline unsigned int getCrcHash(const char* str, int seed = 0) {
		static unsigned int crc32_lut[256] = {0};
		if (!crc32_lut[1]) {
			const unsigned int polynomial = 0xEDB88320;
			for (unsigned int i = 0; i < 256; i++) {
				unsigned int crc = i;
				for (unsigned int j = 0; j < 8; j++)
					crc = (crc >> 1) ^ (((unsigned int)(-((int)(crc & 1)))) & polynomial);
				crc32_lut[i] = crc;
			}
		}

		seed = ~seed;
		unsigned int crc = seed;
		const unsigned char* current = (const unsigned char*)str;
		{
			// Zero-terminated string
			while (unsigned char c = *current++) {
				// We support a syntax of "label###id" where only "###id" is included in the hash, and only "label" gets displayed.
				// Because this syntax is rarely used we are optimizing for the common case.
				// - If we reach ### in the string we discard the hash so far and reset to the seed.
				// - We don't do 'current += 2; continue;' after handling ### to keep the code smaller.
				if (c == '#' && current[0] == '#' && current[1] == '#')
					crc = seed;
				crc = (crc >> 8) ^ crc32_lut[(crc & 0xFF) ^ c];
			}
		}
		return ~crc;
	}

	
	template <unsigned int IIdx, typename TRet, typename... TArgs>
	static inline auto CallVFunc(void* thisptr, TArgs... argList) -> TRet {
		//if (thisptr == nullptr)
		//return nullptr;
		using Fn = TRet(__thiscall*)(void*, decltype(argList)...);
		return (*static_cast<Fn**>(thisptr))[IIdx](thisptr, argList...);
	}

	template < typename ret>
	static inline auto FuncFromSigOffset(uintptr_t sig, int offset) -> ret {
		return reinterpret_cast<ret>(sig + offset + 4 + *reinterpret_cast<int*>(sig + offset));
	}

	// https://stackoverflow.com/a/34571089
	static std::string base64_encode(const std::string& in) {
		std::string out;

		int val = 0, valb = -6;
		for (unsigned char c : in) {
			val = (val << 8) + c;
			valb += 8;
			while (valb >= 0) {
				out.push_back("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(val >> valb) & 0x3F]);
				valb -= 6;
			}
		}
		if (valb > -6) out.push_back("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[((val << 8) >> (valb + 8)) & 0x3F]);
		while (out.size() % 4) out.push_back('=');
		return out;
	}

	static std::string base64_decode(const std::string& in) {
		std::string out;

		std::vector<int> T(256, -1);
		for (int i = 0; i < 64; i++) T["ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[i]] = i;

		int val = 0, valb = -8;
		for (unsigned char c : in) {
			if (T[c] == -1) break;
			val = (val << 6) + T[c];
			valb += 6;
			if (valb >= 0) {
				out.push_back(char((val >> valb) & 0xFF));
				valb -= 8;
			}
		}
		return out;
	}

	static inline std::string randomString(const int size) {
		std::string str("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz");
		std::random_device rd;
		std::mt19937 generator(rd());
		std::shuffle(str.begin(), str.end(), generator);
		return str.substr(0, size);
	}

	static std::string getClipboardText();

	static void setClipboardText(std::string& text);

	static std::string readFileContents(std::wstring filePath) {
		std::ifstream fileStr(filePath, std::ios::in | std::ios::binary);
		if (fileStr) {
			std::string contents;
			fileStr.seekg(0, std::ios::end);
			contents.resize(fileStr.tellg());
			fileStr.seekg(0, std::ios::beg);
			fileStr.read(&contents[0], contents.size());
			fileStr.close();
			return contents;
		}
		return "";
	}

	static std::wstring wreadFileContents(std::wstring filePath) {
		std::wifstream fileStr(filePath, std::ios::in | std::ios::binary);
		if (fileStr) {
			std::wstring contents;
			fileStr.seekg(0, std::ios::end);
			contents.resize(fileStr.tellg());
			fileStr.seekg(0, std::ios::beg);
			fileStr.read(&contents[0], contents.size());
			fileStr.close();
			return contents;
		}
		return L"";
	}

	static void GetCurrentSystemTime(tm& timeInfo);

	static void ApplySystemTime(std::stringstream* ss);

	static uintptr_t getBase();

	static std::string sanitize(std::string text);

	static std::wstring stringToWstring(std::string txt);

	static bool endsWith(std::wstring const& fullString, std::wstring const& ending) {
		if (fullString.length() >= ending.length()) {
			return (0 == fullString.compare(fullString.length() - ending.length(), ending.length(), ending));
		} else {
			return false;
		}
	}

	static std::string getRttiBaseClassName(void* ptr);

	static void nopBytes(void* dst, unsigned int size);
	
	static void copyBytes(void* src, void* dst, unsigned int size);
	
	static void patchBytes(void* dst, void* src, unsigned int size);
};

template <typename F>
auto IIFE(F f) { return f(); }

template <class T>
struct remove_cvref {
	typedef std::remove_cv_t<std::remove_reference_t<T>> type;
};

template <class T>
using remove_cvref_t = typename remove_cvref<T>::type;

template <typename Ret, typename Type>
Ret& direct_access(Type* type, size_t offset) {
	union {
		size_t raw;
		Type* source;
		Ret* target;
	} u;
	u.source = type;
	u.raw += offset;
	return *u.target;
}

#define AS_FIELD(type, name, fn) __declspec(property(get = fn, put = set##name)) type name
#define DEF_FIELD_RW(type, name) __declspec(property(get = get##name, put = set##name)) type name

#define FAKE_FIELD(type, name)       \
	AS_FIELD(type, name, get##name); \
	type get##name()

#define BUILD_ACCESS(ptr, type, name, offset)                           \
	AS_FIELD(type, name, get##name);                                    \
	type get##name() const { return direct_access<type>(ptr, offset); } \
	void set##name(type v) const { direct_access<type>(ptr, offset) = v; }

#define CLASS_FIELD(type, name, offset)                                  \
	AS_FIELD(type, name, get##name);                                     \
	type get##name() const { return direct_access<type>(this, offset); } \
	void set##name(type v) const { direct_access<type>(this, offset) = v; }