cmake_minimum_required(VERSION 3.15)
project(RecordManagerPro VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
include_directories(${CMAKE_SOURCE_DIR}/../../obs-studio/libobs ${CMAKE_SOURCE_DIR}/src)

set(SOURCES src/record-manager-pro.cpp src/file-splitter.cpp src/cloud-upload.cpp src/health-monitor.cpp)
set(HEADERS src/record-manager-pro.hpp src/file-splitter.hpp src/cloud-upload.hpp src/health-monitor.hpp)

add_library(${PROJECT_NAME} SHARED ${SOURCES} ${HEADERS})
target_link_libraries(${PROJECT_NAME} ${CMAKE_SOURCE_DIR}/../../obs-studio/build/libobs/libobs.so)

if(WIN32)
    target_link_libraries(${PROJECT_NAME} Ws2_32 Winmm)
    set_target_properties(${PROJECT_NAME} PROPERTIES PREFIX "" SUFFIX ".dll")
endif()

install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION obs-plugins/64bit)
