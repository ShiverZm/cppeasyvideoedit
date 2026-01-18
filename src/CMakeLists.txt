# 子项目CMakeLists.txt
# 当前目录: src

if(WIN32)
    enable_language(RC)
endif()

# 启用Qt5的MOC、UIC、RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 设置源文件目录（相对于当前CMakeLists.txt的位置）
set(SOURCES_DIR ${CMAKE_CURRENT_SOURCE_DIR})

# 源文件
set(SOURCES
    ${SOURCES_DIR}/main.cpp
    ${SOURCES_DIR}/CppEasyVideoEditFilter.cpp
    ${SOURCES_DIR}/CppEasyVideoEditImagePro.cpp
    ${SOURCES_DIR}/CppEasyVideoEditThread.cpp
    ${SOURCES_DIR}/CppEasyVideoEditWidget.cpp
    ${SOURCES_DIR}/CppEasyVideoEditUI.cpp
)

# 头文件
set(HEADERS
    ${SOURCES_DIR}/CppEasyVideoEditFilter.h
    ${SOURCES_DIR}/CppEasyVideoEditImagePro.h
    ${SOURCES_DIR}/CppEasyVideoEditThread.h
    ${SOURCES_DIR}/CppEasyVideoEditWidget.h
    ${SOURCES_DIR}/CppEasyVideoEditUI.h
)

# UI文件
set(UI_FORMS
    ${SOURCES_DIR}/CppEasyVideoEditUI.ui
)

# 资源文件
set(RESOURCES
    ${SOURCES_DIR}/CppEasyVideoEditUI.qrc
)

# 创建可执行文件
add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
    ${UI_FORMS}
    ${RESOURCES}
)


# 设置 OpenCV 路径
set(OpenCV_INCLUDE_DIRS "${CMAKE_SOURCE_DIR}/lib/OpenCV/include")

# 添加源文件目录到包含路径（用于UI生成的文件找到头文件）
target_include_directories(${PROJECT_NAME} PRIVATE 
    ${SOURCES_DIR}
    ${CMAKE_SOURCE_DIR}/include
    ${OpenCV_INCLUDE_DIRS}
)

# 查找 Qt5
find_package(Qt5 REQUIRED COMPONENTS Core Widgets OpenGL)




# 设置 OpenCV 路径
# 添加库目录（根据构建配置）
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(OpenCV_LIBS 
    "${OpenCV_DIR}/x64/vc15/lib/opencv_world341.lib"
)
else()
    set(OpenCV_LIBS 
    "${OpenCV_DIR}/x64/vc15/lib/opencv_world341d.lib"
    )
endif()


# 链接Qt5库
target_link_libraries(${PROJECT_NAME}
    Qt5::Core
    Qt5::Widgets
    Qt5::OpenGL
    ${OpenCV_LIBS}
)

# OpenCV库配置
if(WIN32)
    # Windows平台 - 根据架构选择32位或64位库
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(OPENCV_PLATFORM_DIR "x64")
        if(MSVC_VERSION GREATER_EQUAL 1910)
            set(OPENCV_RUNTIME "vc15")
        else()
            set(OPENCV_RUNTIME "vc14")
        endif()
    else()
        set(OPENCV_PLATFORM_DIR "x86")
        if(MSVC_VERSION GREATER_EQUAL 1910)
            set(OPENCV_RUNTIME "vc15")
        else()
            set(OPENCV_RUNTIME "vc14")
        endif()
    endif()
    
    set(OPENCV_BIN_DIR "${CMAKE_SOURCE_DIR}/lib/OpenCV/${OPENCV_PLATFORM_DIR}/${OPENCV_RUNTIME}/bin")
    
    # 复制 OpenCV DLL 文件到输出目录
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${OPENCV_BIN_DIR}/opencv_world341d.dll"
            "${OPENCV_BIN_DIR}/opencv_ffmpeg341_64.dll"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
        )
    else()
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${OPENCV_BIN_DIR}/opencv_world341.dll"
            "${OPENCV_BIN_DIR}/opencv_ffmpeg341_64.dll"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
        )
    endif()
elseif(UNIX AND NOT APPLE)
    # Linux平台
    set(OPENCV_BIN_DIR "${CMAKE_SOURCE_DIR}/lib/OpenCV/bin/linux64")
elseif(APPLE)
    # macOS平台
    set(OPENCV_BIN_DIR "${CMAKE_SOURCE_DIR}/lib/OpenCV/bin/mac64")
endif()

# 设置预处理器定义
target_compile_definitions(${PROJECT_NAME} PRIVATE
    QT_WIDGETS_LIB
    QT_OPENGL_LIB
)

# 设置编译器选项
if(MSVC)
    # 处理UTF-8编码，消除C4819警告
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
    
    # x86特定选项
    if(CMAKE_SIZEOF_VOID_P EQUAL 4)
        # 32位编译选项
        target_compile_options(${PROJECT_NAME} PRIVATE 
            /arch:SSE2  # 启用SSE2指令集支持
        )
    endif()
endif()

# 设置msvc调试环境变量
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )

    # 添加 OpenCV DLL 路径（根据平台动态设置）
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(OPENCV_DLL_PATH "${CMAKE_SOURCE_DIR}/lib/OpenCV/x64/${OPENCV_RUNTIME}/bin")
    else()
        set(OPENCV_DLL_PATH "${CMAKE_SOURCE_DIR}/lib/OpenCV/x86/${OPENCV_RUNTIME}/bin")
    endif()

    # 添加QT5 DLL 路径
    if(DEFINED QT_DIR)
        set(QT_DLL_PATH "${QT_DIR}/bin")
        set(VS_DBG_ENV_PATH "PATH=%PATH%;${QT_DLL_PATH};${OPENCV_DLL_PATH};")
    else()
        set(VS_DBG_ENV_PATH "PATH=%PATH%;${OPENCV_DLL_PATH};")
    endif()
    
    set_property(TARGET ${PROJECT_NAME} PROPERTY VS_DEBUGGER_ENVIRONMENT ${VS_DBG_ENV_PATH})
endif()

# 设置生成文件输出目录
set(CMAKE_AUTOMOC_OUTPUT_DIR ${SOURCES_DIR}/GeneratedFiles)
set(CMAKE_AUTOUIC_OUTPUT_DIR ${SOURCES_DIR}/GeneratedFiles)
set(CMAKE_AUTORCC_OUTPUT_DIR ${SOURCES_DIR}/GeneratedFiles)
