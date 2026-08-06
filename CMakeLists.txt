cmake_minimum_required(VERSION 4.2)
project(CaplUtils)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

if (WIN32 AND MINGW AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(defFile include/CCL/CCL_Mingw_x86.def)
elseif (WIN32 AND MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(defFile include/CCL/CCL_VC_x86.def)
endif ()

# 自动发现所有 include 目录
file(GLOB_RECURSE INCLUDE_DIRS
        "include/*/"
)
list(APPEND INCLUDE_DIRS "include")

# 模块源文件: 后续可按功能继续扩展
set(GENERAL_COMP_SOURCES
        src/crypto/crypto_utils.cpp
        src/crypto/crypto_capl_exports.cpp
)

# 打包 OBJect 库，供后续链接使用,避免过多模块化导致的链接复杂度增加
add_library(general_comp OBJECT
        ${GENERAL_COMP_SOURCES}
)
target_include_directories(general_comp PUBLIC ${INCLUDE_DIRS})

# 生成最终的共享库
add_library(CaplUtils SHARED
        ${defFile}
        main.cpp
        $<TARGET_OBJECTS:general_comp>
        include/CCL/CCL.cpp
        src/utils/send_can_msg.cpp
        src/utils/capl_function_handle.cpp
        export_table.cpp
)
target_include_directories(CaplUtils PUBLIC ${INCLUDE_DIRS})

# 根据目标指针宽度选择对应架构的第三方库，避免同时链接 win32 和 x64 库
if (CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(ARCH_LIB_DIR "${CMAKE_SOURCE_DIR}/lib/x64")
    set(ARCH_NAME "x64")
elseif (CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(ARCH_LIB_DIR "${CMAKE_SOURCE_DIR}/lib/win32")
    set(ARCH_NAME "win32")
else ()
    message(FATAL_ERROR "Unsupported target architecture: ${CMAKE_SIZEOF_VOID_P}-byte pointers")
endif ()

set_target_properties(CaplUtils PROPERTIES
        OUTPUT_NAME "CaplUtils_${ARCH_NAME}"
)

file(GLOB_RECURSE LIB_FILES CONFIGURE_DEPENDS
        "${ARCH_LIB_DIR}/*.lib"
)
if (NOT LIB_FILES)
    message(FATAL_ERROR "No libraries found for target architecture in ${ARCH_LIB_DIR}")
endif ()

message(STATUS "Using ${ARCH_NAME} libraries from ${ARCH_LIB_DIR}")
if (MSVC)
    # 源文件使用 UTF-8 编码，避免中文注释导致 C4819 警告和解析失败
    add_compile_options(/utf-8)
    # 与 cryptlib_win32_mt.lib 对齐: Release=/MT, Debug=/MTd
    set_property(TARGET general_comp PROPERTY
            MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set_property(TARGET CaplUtils PROPERTY
            MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif ()

target_link_libraries(CaplUtils PRIVATE ${LIB_FILES})