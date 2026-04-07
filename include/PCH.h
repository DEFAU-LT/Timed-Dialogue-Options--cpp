#pragma once

#include "RE/Skyrim.h"
#include "REL/Relocation.h"
#include "SKSE/SKSE.h"
#include "SKSE/API.h"
#include "RE/Offsets_VTABLE.h"
#include <SKSE/Impl/Stubs.h>

#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/msvc_sink.h>

#include <Windows.h>
#include <filesystem>
#include <vector>   
#include <thread> 
#include <chrono>
#include <shlobj.h>
#include <mutex>
#include <map>
#include <cstdint>
#include <codecvt>
#include <locale>
#include <set>
#include <unordered_set>
#include <time.h>

#include <d3d11.h> 
#include <wrl/client.h> 

#include <format>        

#include <unordered_map>
#include <memory>
#include <sstream>
#include <fstream>
#include <string>           
#include <utility>          
#include <mutex> 
#include <streambuf>
#include <optional>
#include <vector>    
#include <algorithm> 


using namespace std::literals; 
using namespace std::string_view_literals;


#ifdef SKYRIM_AE
#	define REL_ID(se, ae) REL::ID(ae)
#	define OFFSET(se, ae) ae
#	define OFFSET_3(se, ae, vr) ae
#elif SKYRIMVR
#	define REL_ID(se, ae) REL::ID(se)
#	define OFFSET(se, ae) se
#	define OFFSET_3(se, ae, vr) vr
#else
#	define REL_ID(se, ae) REL::ID(se)
#	define OFFSET(se, ae) se
#	define OFFSET_3(se, ae, vr) se
#endif

#define DLLEXPORT __declspec(dllexport)
