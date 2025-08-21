cmake_minimum_required(VERSION 3.28)
project(xdma_test)

set(CMAKE_CXX_STANDARD 17)

if (WIN32)
    add_definitions(-D_WIN32_WINNT=0x0601) # Windows 7 or later
    # 添加对 setupapi.lib 的链接
    set(LINK_LIBS setupapi)

    # 设置静态链接
    set(CMAKE_FIND_LIBRARY_SUFFIXES .a .lib)
    set(CMAKE_EXE_LINKER_FLAGS "-static")
    set(CMAKE_SHARED_LIBRARY_LINK_C_FLAGS "")
    set(CMAKE_SHARED_LIBRARY_LINK_CXX_FLAGS "")
endif()

add_executable(xdma_test src/main.cpp
        src/xdma_device.cpp
        include/xdma_device.h
        src/xdma_service.cpp
        include/xdma_service.h
        include/CommonDefine.h
        include/xdma_public.h
        src/LotOperation.cpp
        include/LotOperation.h)

# 链接 setupapi 库
target_link_libraries(xdma_test ${LINK_LIBS})
