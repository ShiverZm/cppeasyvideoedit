cmake_minimum_required(VERSION 3.10)
project(cppeasyvideoedit VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(PLATFORM_DIR "win64")
        # 64位Qt路径
        set(QT_DIR "D:/dev_tool/Qt/Qt5.14.2/5.14.2/msvc2017_64")
    endif()
    #set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/${PLATFORM_DIR})

    # 设置 OpenCV 路径
    set(OpenCV_DIR "${CMAKE_SOURCE_DIR}/lib/OpenCV")
    
    set(CMAKE_PREFIX_PATH "${QT_DIR};${OpenCV_DIR};${CMAKE_PREFIX_PATH}")
elseif(UNIX AND NOT APPLE)
    set(PLATFORM_DIR "linux64")
    #set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/${PLATFORM_DIR})
elseif(APPLE)
    set(PLATFORM_DIR "mac64")
    #set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/${PLATFORM_DIR})
endif()

# 添加 src 子目录（在子目录中查找 Qt5 和 OpenCV）
add_subdirectory(src)
