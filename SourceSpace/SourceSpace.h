// SourceSpace.h : Include file for standard system include files,
// or project specific include files.

#pragma once



#include <iostream>
#include<vector>
#include <fstream>
//#include "defines.h"
#include "core/assertions.h"
//#include "core/logger.h"
//#include "core/rapidjson/document.h"
//#include "core/rapidjson/writer.h"
//#include "core/rapidjson/stringbuffer.h"
//#include "core/rapidjson/prettywriter.h"
//using namespace rapidjson;
#include "core/debuger.h"

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>
//#include <vulkan/vulkan_win32.h>
//#include "platform/platform_win32.h"
#ifdef _WIN64
//#include <Windows.h>
//#include <windowsx.h>
//#include "platform/platform_win32.h"

#elif defined(_WIN32)
//#include <Windows.h>
//#include <windowsx.h>
//#include "platform/platform_win32.h"
#elif defined(_LINUX_)
#else

#endif
// TODO: Reference additional headers your program requires here.
