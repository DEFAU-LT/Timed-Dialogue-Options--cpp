
#pragma once
#include "PCH.h"

extern std::unordered_map<std::wstring, std::wstring> g_dynamicBooks;

namespace logger = SKSE::log;
void SetupLog();
std::string trim(const std::string& str);
std::wstring string_to_wstring(const std::string& str);
std::string wstring_to_string(const std::wstring& wstr);
void LoadBookMappings();
std::optional<std::filesystem::path> GetDynamicBookPathByTitle(const std::string& bookTitle);
bool CreateNewBookFileAndMapping(const std::string& bookTitle);
std::string SanitizeFilename(const std::string& name);

