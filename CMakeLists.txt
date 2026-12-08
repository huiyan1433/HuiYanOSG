CMAKE_MINIMUM_REQUIRED(VERSION 3.16)

#设置编译器（可选）
#注意：必须在 PROJECT() 之前设置，PROJECT() 之后设置不会生效（CMake 在 PROJECT() 时锁定编译器）
#Windows 下 third_party 为 MSVC 库(*.lib/*.dll)时应使用 clang-cl，MinGW 库时才使用 clang/clang++
#用法示例：cmake -DAPP_CXX_COMPILER=clang-cl -DAPP_C_COMPILER=clang-cl ..
SET(APP_CXX_COMPILER "" CACHE STRING "C++ 编译器，留空则使用 CMake 默认")
SET(APP_C_COMPILER "" CACHE STRING "C 编译器，留空则使用 CMake 默认")
IF(APP_CXX_COMPILER)
    SET(CMAKE_CXX_COMPILER "${APP_CXX_COMPILER}")
ENDIF()
IF(APP_C_COMPILER)
    SET(CMAKE_C_COMPILER "${APP_C_COMPILER}")
ENDIF()


#显式声明只使用 C++，避免无谓的 C 编译器探测
PROJECT(AppS LANGUAGES CXX)

#设置图标资源

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
#开启共享库
option(BUILD_SHARED_LIBS  "Enable shared libraries"  ON)

#输出目录统一为工程上一层的 build 文件夹（可用 -DOUT_DIR=... 覆盖）
#使用 PROJECT_SOURCE_DIR 而非 CMAKE_SOURCE_DIR，保证被上层工程 ADD_SUBDIRECTORY 时路径依然正确
SET(OUT_DIR ${PROJECT_SOURCE_DIR}/../build CACHE PATH "统一输出目录")
SET(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${OUT_DIR})
SET(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${OUT_DIR})
SET(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${OUT_DIR})

SET(CMAKE_DEBUG_POSTFIX "d" CACHE STRING "add a postfix, usually d on windows")
SET(CMAKE_RELEASE_POSTFIX "" CACHE STRING "add a postfix, usually empty on windows")

#第三方库根目录
SET(THIRD_PARTY_DIR ${PROJECT_SOURCE_DIR}/third_party)

#设置*.cmake 所在目录
set(OpenSceneGraph_DIR ${THIRD_PARTY_DIR}/OpenSceneGraph/cmake)
set(osgEarth_DIR ${THIRD_PARTY_DIR}/osgEarth/share/cmake)
set(PROJ_DIR ${THIRD_PARTY_DIR}/proj/lib/cmake/proj)
set(GDAL_DIR ${THIRD_PARTY_DIR}/gdal/lib/cmake/gdal)
set(freetype_DIR ${THIRD_PARTY_DIR}/freetype/lib/cmake/freetype)
set(Tiff_DIR ${THIRD_PARTY_DIR}/tiff/lib/cmake/tiff)
set(ZLIB_DIR ${THIRD_PARTY_DIR}/zlib/lib/cmake/zlib)
set(CURL_DIR ${THIRD_PARTY_DIR}/curl/lib/cmake/CURL)
set(Protobuf_DIR ${THIRD_PARTY_DIR}/protobuf/cmake)

#设置ZLIB_library
set(ZLIB_LIBRARY ${ZLIB_DIR}/z.lib)
#设置 ZLIB_INCLUDE_DIR
set(ZLIB_INCLUDE_DIR ${THIRD_PARTY_DIR}/zlib/include)
set(GEOS_INCLUDE_DIR ${THIRD_PARTY_DIR}/geos/include)
set(libgeotiff_INCLUDE_DIR ${THIRD_PARTY_DIR}/libgeotiff/include)
set(spdlog_INCLUDE_DIR ${THIRD_PARTY_DIR}/spdlog/include)
set(libzip_INCLUDE_DIR ${THIRD_PARTY_DIR}/libzip/include)
set(PNG_INCLUDE_DIR ${THIRD_PARTY_DIR}/png/include)
set(lerc_INCLUDE_DIR ${THIRD_PARTY_DIR}/osgEarth/include)


#加载第三方库的 cmake 配置文件（CONFIG 模式强制使用 third_party 内的配置，避免误找系统库）
find_package(PROJ 8.0.0 CONFIG REQUIRED)
find_package(GDAL 3.6.0 CONFIG REQUIRED)
find_package(freetype 2.10.0 CONFIG REQUIRED)
find_package(Tiff 4.0 CONFIG REQUIRED)
find_package(ZLIB 1.3.2 CONFIG REQUIRED)
find_package(CURL CONFIG REQUIRED)
find_package(Protobuf 3.21.1.0 CONFIG REQUIRED)
find_package(OpenSceneGraph 3.7.0 CONFIG REQUIRED COMPONENTS osg osgDB osgGA osgManipulator osgShadow osgSim osgText osgUtil osgViewer OpenThreads)

include_directories(
    ${osgEarth_INCLUDE_DIRS}
    ${PROJ_INCLUDE_DIR}
    ${GDAL_INCLUDE_DIR}
    ${freetype_INCLUDE_DIR}
    ${Tiff_INCLUDE_DIR}
    ${ZLIB_INCLUDE_DIR}
    ${CURL_INCLUDE_DIR}
    ${Protobuf_INCLUDE_DIR}
    ${OpenSceneGraph_INCLUDE_DIRS}
    ${OpenSceneGraph_DIR}
    ${GEOS_INCLUDE_DIR}
    ${libgeotiff_INCLUDE_DIR}
    ${spdlog_INCLUDE_DIR}
    ${PNG_INCLUDE_DIR}
    ${lerc_INCLUDE_DIR}
    ${lerc_INCLUDE_DIR}
    ${libzip_INCLUDE_DIR})

#第三方库库搜索目录（osg.lib 等位于 OpenSceneGraph/lib）
LINK_DIRECTORIES(
    ${THIRD_PARTY_DIR}/OpenSceneGraph/lib
    ${THIRD_PARTY_DIR}/osgEarth/lib
    ${THIRD_PARTY_DIR}/proj/lib
    ${THIRD_PARTY_DIR}/gdal/lib
    ${THIRD_PARTY_DIR}/freetype/lib
    ${THIRD_PARTY_DIR}/tiff/lib
    ${THIRD_PARTY_DIR}/zlib/lib
    ${THIRD_PARTY_DIR}/curl/lib
    ${THIRD_PARTY_DIR}/protobuf/lib
    ${THIRD_PARTY_DIR}/geos/lib
    ${THIRD_PARTY_DIR}/lerc/lib
    ${THIRD_PARTY_DIR}/libgeotiff/lib
    ${THIRD_PARTY_DIR}/libzip/lib
    ${THIRD_PARTY_DIR}/spdlog/lib
    ${THIRD_PARTY_DIR}/sqlite/lib
    ${THIRD_PARTY_DIR}/png/lib
)

LINK_DIRECTORIES(${CMAKE_SOURCE_DIR}/build)

add_compile_options(/wd4819)

add_subdirectory(AppH)
add_subdirectory(LibM)
