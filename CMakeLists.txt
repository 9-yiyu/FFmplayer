cmake_minimum_required(VERSION 3.27)
project(FFmplayer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_PREFIX_PATH "E:/QT/6.10.0/msvc2022_64")
set(PROJECT_NAME "FFmplayer")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        OpenGLWidgets
        OpenGL
        REQUIRED)

# 添加spdlog库
set(SPDLOG_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/trd/spdlog/include)
add_library(spdlog INTERFACE)
target_include_directories(spdlog INTERFACE ${SPDLOG_INCLUDE_DIR})

# 添加tinyxml2库
set(TINYXML2_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/trd/tinyxml2/include)
set(TINYXML2_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/trd/tinyxml2/lib)
add_library(tinyxml2 STATIC IMPORTED)
set_target_properties(tinyxml2 PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES ${TINYXML2_INCLUDE_DIR}
        IMPORTED_LOCATION ${TINYXML2_LIB_DIR}/tinyxml2.lib)

# 添加ElaWidgetTools库
set(ELAWIDGETTOOLS_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/trd/ElaWidgetTools/include)
set(ELAWIDGETTOOLS_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/trd/ElaWidgetTools/lib)
add_library(ElaWidgetTools STATIC IMPORTED
        src/FFmplayer/Camera.cpp
        src/Base/BaseStructures.h
)
set_target_properties(ElaWidgetTools PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES ${ELAWIDGETTOOLS_INCLUDE_DIR}
        IMPORTED_LOCATION ${ELAWIDGETTOOLS_LIB_DIR}/ElaWidgetTools.lib)

# 添加FFmpeg库
set(FFMPEG_ROOT_DIR "C:/ffmpeg/ffmpeg-7.1.2")
set(FFMPEG_INCLUDE_DIR ${FFMPEG_ROOT_DIR}/include)
set(FFMPEG_LIBRARY_DIR ${FFMPEG_ROOT_DIR}/lib)

# 定义FFmpeg库列表
set(FFMPEG_LIBRARIES
    avformat
    avcodec
    avutil
    swscale
    swresample
    avdevice
    avfilter
    postproc
)

# 为每个FFmpeg库创建导入目标
foreach(lib ${FFMPEG_LIBRARIES})
    add_library(ffmpeg_${lib} SHARED IMPORTED)
    set_target_properties(ffmpeg_${lib} PROPERTIES
        IMPORTED_IMPLIB "${FFMPEG_LIBRARY_DIR}/${lib}.lib"
        IMPORTED_LOCATION "${FFMPEG_LIBRARY_DIR}/${lib}-71.dll"
        INTERFACE_INCLUDE_DIRECTORIES "${FFMPEG_INCLUDE_DIR}"
    )
endforeach()

# 收集src目录下的所有源文件
file(GLOB_RECURSE SRC_SOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cxx"
)

# 创建可执行文件
add_executable(FFmplayer main.cpp
        ${SRC_SOURCES}
        resource.qrc
        src/FFmplayer/CameraDetectorAdapter.cpp
        src/FFmplayer/CameraDetectorAdapter.h
        src/FFmplayer/FFmplayerCameraProcessor.cpp
        src/FFmplayer/FFmplayerCameraProcessor.h
        src/FFmplayer/FFmplayerCameraParamManager.cpp
        src/FFmplayer/FFmplayerCameraParamManager.h
        src/FFmplayer/FFmplayerCameraEventManager.cpp
        src/FFmplayer/FFmplayerCameraEventManager.h
        src/FFmplayer/FFmplayerCameraErrorHandler.cpp
        src/FFmplayer/FFmplayerCameraErrorHandler.h
        src/FFmplayer/FFmplayerManager.cpp
        src/FFmplayer/FFmplayerManager.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
        ${FFMPEG_INCLUDE_DIR}
)
target_link_directories(${PROJECT_NAME} PUBLIC
        ${FFMPEG_LIBRARY_DIR})

# 链接所有库
target_link_libraries(FFmplayer
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt::OpenGLWidgets
        Qt::OpenGL
        spdlog
        tinyxml2
        ElaWidgetTools
        ffmpeg_avformat
        ffmpeg_avcodec
        ffmpeg_avutil
        ffmpeg_swscale
        ffmpeg_swresample
        ffmpeg_avdevice
        ffmpeg_avfilter
        ffmpeg_postproc
        strmiids.lib    # DirectShow GUID定义库
        winmm.lib       # Windows多媒体库
        ole32.lib       # COM库
        oleaut32.lib    # COM自动化库
        uuid.lib        # UUID库
        setupapi.lib    # 设备安装API库
)