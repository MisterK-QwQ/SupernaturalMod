#include "Utils.h"
#include <iomanip>
#include <chrono>
#include <string>

#include <Windows.h>
#include <Psapi.h>
#include "HMath.h"
#include <sys\stat.h>
#include <iostream>
#include <direct.h>
#include <conio.h>
#include <sstream>
#include <stdio.h>
#include<TlHelp32.h>
#include <tchar.h> 
#include <vector>
#include <thread>
#include <wtsapi32.h>
#include <math.h>
#include <algorithm> 
#include <playsoundapi.h>
#include <filesystem>
#include <urlmon.h>
#include <wininet.h>
#include <system_error>
#include <memory>

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "urlmon.lib")
#pragma comment(lib, "wininet.lib")


void Utils::ApplySystemTime(std::stringstream* ss) {
	using namespace std::chrono;
#ifdef _DEBUG
	const std::chrono::system_clock::time_point systemNow = system_clock::now();
	auto ms = duration_cast<milliseconds>(systemNow.time_since_epoch()) % 10000;
	time_t now_c = system_clock::to_time_t(systemNow);
	tm timeInfo{};
	localtime_s(&timeInfo, &now_c);  // using localtime_s as std::localtime is not thread-safe.
	*ss << "[" << std::put_time(&timeInfo, "%T") << "." << std::setfill('0') << std::setw(4) << ms.count() << "] ";
#endif
}

uintptr_t cachedBase = 0;

uintptr_t Utils::getBase() {
	if (cachedBase == 0) cachedBase = (uintptr_t)GetModuleHandleA("Minecraft.Windows.exe");
	return cachedBase;
}

void Utils::GetCurrentSystemTime(tm& timeInfo) {
	const std::chrono::system_clock::time_point systemNow = std::chrono::system_clock::now();
	std::time_t now_c = std::chrono::system_clock::to_time_t(systemNow);
	localtime_s(&timeInfo, &now_c);  // using localtime_s as std::localtime is not thread-safe.
}

bool invalidChar(char c) {
	return !(c >= 0 && *reinterpret_cast<unsigned char*>(&c) < 128);
}

std::string Utils::sanitize(std::string text) {
	std::string out;
	bool wasValid = true;
	for (char c : text) {
		bool isValid = !invalidChar(c);
		if (wasValid) {
			if (!isValid) {
				wasValid = false;
			} else {
				out += c;
			}
		} else {
			wasValid = isValid;
		}
	}
	return out;
}

std::wstring Utils::stringToWstring(std::string txt) {
	int wchars_num = MultiByteToWideChar(CP_UTF8, 0, txt.c_str(), -1, NULL, 0);
	wchar_t* wstr = new wchar_t[wchars_num];
	MultiByteToWideChar(CP_UTF8, 0, txt.c_str(), -1, wstr, wchars_num);
	// do whatever with wstr
	std::wstring gamer(wstr);
	delete[] wstr;
	return gamer;
}

std::string Utils::getRttiBaseClassName(void* ptr) {
#define retIfBad(m, c) \
	if (IsBadReadPtr(reinterpret_cast<void*>(m), c)) DebugBreak();

	retIfBad(ptr, 8);

	__int64 vtable = *reinterpret_cast<__int64*>(ptr);
	retIfBad(vtable - sizeof(uintptr_t), 8);

	uintptr_t moduleBase;
	if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<char*>(vtable), reinterpret_cast<HMODULE*>(&moduleBase)))
		return std::string("invalid handle");

	auto objLocator = *reinterpret_cast<__int64*>(vtable - sizeof(uintptr_t));
	retIfBad(objLocator + 0x10, 8);
	auto classHierachyDescriptorOffset = *reinterpret_cast<int*>(objLocator + 0x10);
	auto classHierachy = moduleBase + classHierachyDescriptorOffset;
	retIfBad(classHierachy + 0x8, sizeof(unsigned int));
	int numBaseClasses = *reinterpret_cast<int*>(classHierachy + 0x8);
	if (numBaseClasses < 0 || numBaseClasses > 25)
		numBaseClasses = 0;
	retIfBad(classHierachy + 0xC, sizeof(uintptr_t));
	auto baseClassArrayOffset = *reinterpret_cast<int*>(classHierachy + 0xC);
	auto baseClassArray = moduleBase + baseClassArrayOffset;
	retIfBad(baseClassArray, sizeof(unsigned int));


	// We could iterate over all base classes here, but we just return the first
	auto classDescriptorOffset = *reinterpret_cast<unsigned int*>(baseClassArray);
	auto classDescriptor = moduleBase + classDescriptorOffset;
	retIfBad(classDescriptor, sizeof(int));
	auto typeDescripterOffset = *reinterpret_cast<int*>(classDescriptor);
	auto typeDescriptor = moduleBase + typeDescripterOffset;
	retIfBad(typeDescriptor, 0x10 + 512);

	size_t rttiLength = strnlen_s(reinterpret_cast<char*>(typeDescriptor + 0x11), 512);
	if (rttiLength > 5 && rttiLength < 512) {
		auto name = std::string(reinterpret_cast<char*>(typeDescriptor + 0x10 + 1));
		if (name.substr(0, 3) == "?AV")
			name = name.substr(3);
		if (name.substr(name.size() - 2, 2) == "@@")
			name = name.substr(0, name.size() - 2);
		return name;
	}

	return std::string("invalid");
}


std::string Utils::Get(const std::string& url) {
	auto deleter = [](HINTERNET h) { if (h) InternetCloseHandle(h); };
	using InternetHandle = std::unique_ptr<void, decltype(deleter)>;

	// Convert URL to wide characters
	const int url_len = MultiByteToWideChar(CP_UTF8, 0, url.c_str(), -1, nullptr, 0);
	std::vector<wchar_t> wurl(url_len);
	MultiByteToWideChar(CP_UTF8, 0, url.c_str(), -1, wurl.data(), url_len);

	// Initialize WinInet
	InternetHandle hInternet(InternetOpenW(
		L"WinInetSample/1.0",
		INTERNET_OPEN_TYPE_PRECONFIG,
		nullptr,
		nullptr,
		0
	), deleter);

	if (!hInternet) {
		std::cerr << "InternetOpen failed (" << GetLastError() << ")\n";
		return "";
	}

	// Set timeouts
	DWORD timeout = 20000; // 20 seconds
	InternetSetOptionW(hInternet.get(), INTERNET_OPTION_CONNECT_TIMEOUT, &timeout, sizeof(timeout));
	InternetSetOptionW(hInternet.get(), INTERNET_OPTION_RECEIVE_TIMEOUT, &timeout, sizeof(timeout));

	// Parse URL components to determine scheme
	URL_COMPONENTS urlComp = {};
	urlComp.dwStructSize = sizeof(urlComp);
	urlComp.dwHostNameLength = 0;
	urlComp.dwUrlPathLength = 0;
	urlComp.lpszHostName = nullptr;
	urlComp.lpszUrlPath = nullptr;

	if (InternetCrackUrlW(wurl.data(), 0, 0, (LPURL_COMPONENTSW)&urlComp)) {
		// Only use the scheme if parsing succeeded
	}
	else {
		// If parsing fails, fall back to string check for HTTPS
		if (url.rfind("https", 0) == 0) {
			urlComp.nScheme = INTERNET_SCHEME_HTTPS;
		}
		else {
			urlComp.nScheme = INTERNET_SCHEME_HTTP;
		}
	}

	// Set flags based on URL scheme
	DWORD flags = INTERNET_FLAG_RELOAD;
	if (urlComp.nScheme == INTERNET_SCHEME_HTTPS) {
		flags |= INTERNET_FLAG_SECURE;
	}

	// Open URL
	InternetHandle hConnect(InternetOpenUrlW(
		hInternet.get(),
		wurl.data(),
		nullptr,
		0,
		flags,
		0
	), deleter);

	if (!hConnect) {
		std::cerr << "InternetOpenUrl failed (" << GetLastError() << ")\n";
		return "";
	}

	std::string response;
	std::vector<char> buffer(4096);
	DWORD bytesRead = 0;

	do {
		bytesRead = 0;
		if (!InternetReadFile(hConnect.get(), buffer.data(), buffer.size(), &bytesRead)) {
			DWORD error = GetLastError();
			std::cerr << "InternetReadFile failed (" << error << ")\n";
			break;
		}
		if (bytesRead > 0) {
			response.append(buffer.data(), bytesRead);
		}
	} while (bytesRead > 0);

	return response;
}


void Utils::DownloadFile(const std::string& url, const std::string& local_path) {
	std::filesystem::path localPath(local_path);
	if (std::filesystem::exists(localPath)) {
		LOG(INFO) << "File already exists: " << local_path << std::endl;
		return;
	}
	std::filesystem::path dir = localPath.parent_path();
	if (!dir.empty() && !std::filesystem::exists(dir)) {
		try {
			std::filesystem::create_directories(dir);
			LOG(INFO) << "Created directory: " << dir.string() << std::endl;
		}
		catch (const std::filesystem::filesystem_error& e) {
			LOG(ERROR) << "Failed to create directory: " << e.what() << std::endl;
			return;
		}
	}
	HRESULT hr = URLDownloadToFileA(
		NULL,
		url.c_str(),
		local_path.c_str(),
		0,
		NULL);

	if (SUCCEEDED(hr)) {
		LOG(INFO) << "\rDownloaded: " << local_path << std::endl;
	}
	else {
		char errMsg[256] = { 0 };
		FormatMessageA(
			FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
			NULL,
			hr,
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
			errMsg,
			sizeof(errMsg),
			NULL);
		LOG(ERROR) << "Failed to download file. Error: " << hr
			<< " (" << errMsg << ")" << std::endl;
	}
}


std::string Utils::WStringToString(const wchar_t* wstr){
	if (!wstr) return "";

	int size = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, nullptr, 0, nullptr, nullptr);
	if (size == 0) return "";

	std::string result(size - 1, 0);
	WideCharToMultiByte(CP_UTF8, 0, wstr, -1, result.data(), size, nullptr, nullptr);
	return result;
}

size_t Utils::posToHash(const Vec3i& pos) {
	return rotBy(pos.x, 0) | rotBy(pos.z, 24) | (static_cast<unsigned __int64>(pos.y) << 48u);
}
std::string Utils::getClipboardText() {
	if (!OpenClipboard(nullptr)) {
		return "";
	} else {
		HANDLE hData = GetClipboardData(CF_TEXT);
		char* pszText = static_cast<char*>(GlobalLock(hData));
		if (pszText == nullptr)
			return "";
		CloseClipboard();
		return std::string(pszText);
	}
}
void Utils::setClipboardText(std::string& text) {
	if (!OpenClipboard(nullptr))
		return;
	EmptyClipboard();
	HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, text.size() + 1);
	if (!hg) {
		CloseClipboard();
		return;
	}
	memcpy(GlobalLock(hg), text.c_str(), text.size() + 1);
	GlobalUnlock(hg);
	SetClipboardData(CF_TEXT, hg);
	CloseClipboard();
	GlobalFree(hg);
}

void Utils::nopBytes(void* dst, unsigned int size) {
	DWORD oldprotect;
	VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldprotect);
	memset(dst, 0x90, size);
	VirtualProtect(dst, size, oldprotect, &oldprotect);
}
void Utils::copyBytes(void* src, void* dst, unsigned int size) {
	DWORD oldprotect;
	VirtualProtect(src, size, PAGE_EXECUTE_READWRITE, &oldprotect);
	memcpy(dst, src, size);
	VirtualProtect(src, size, oldprotect, &oldprotect);
}
void Utils::patchBytes(void* dst, void* src, unsigned int size) {
	DWORD oldprotect;
	VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldprotect);
	memcpy(dst, src, size);
	VirtualProtect(dst, size, oldprotect, &oldprotect);
}
