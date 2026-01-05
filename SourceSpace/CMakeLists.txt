# CMakeList.txt : CMake project for SourceSpace, include source and define
# project specific logic here.
#

# Add source to this project's executable.
project (SourceSpace)
cmake_minimum_required (VERSION 3.12)
set(VULKAN_SDK_DIR "C:/Users/Max/source/repos/SourceSpace/SourceSpace/VulkanSDK")
set(GLFW_DIR "C:/Users/Max/source/repos/SourceSpace/SourceSpace/glfw-3.4.bin.WIN64")
set(GLAD_DIR "C:/Users/Max/source/repos/SourceSpace/SourceSpace/glad")
#find_package(OpenGL REQUIRED)
include_directories("${VULKAN_SDK_DIR}/Include")
include_directories("${GLFW_DIR}/include")
include_directories("${GLAD_DIR}/include")
if (CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64")
  # Директивы для Win64
  add_definitions(-D_WIN64)
elseif (CMAKE_SYSTEM_PROCESSOR STREQUAL "x86")
  # Директивы для Win32
  add_definitions(-D_WIN32)
endif()
add_executable(SourceSpace "SourceSpace.cpp" "SourceSpace.h" "core/logger.h" "core/logger.cpp" "core/debuger.h" "defines.h" "core/date.h" "core/assertions.h" "core/debuger.cpp" "platform/platform.h" "platform/platform_win32.cpp" "platform/platform_win32.h" "${GLAD_DIR}/src/glad.c")
target_link_libraries(SourceSpace
  "${VULKAN_SDK_DIR}/Lib/vulkan-1.lib"
  "${VULKAN_SDK_DIR}/Lib/vulkan-1.lib"
  "${GLFW_DIR}/lib-vc2022/glfw3.lib"
  "${GLFW_DIR}/lib-vc2022/glfw3dll.lib"
  "${GLFW_DIR}/lib-vc2022/glfw3_mt.lib"
  
  #"${GLFW_DIR}/lib-vc2022/glfw3.dll"
  #"${VULKAN_SDK_DIR}/Lib/glfw3dll.lib"
  #"${VULKAN_SDK_DIR}/Lib/glfw3.lib"
  #"${VULKAN_SDK_DIR}/Lib/glfw3dll.lib"
)
target_link_directories(SourceSpace
  PRIVATE
  "${VULKAN_SDK_DIR}/Lib"
  "${GLFW_DIR}/lib-vc2022"

)
#set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SUBSYSTEM:WINDOWS")
if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET SourceSpace PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
