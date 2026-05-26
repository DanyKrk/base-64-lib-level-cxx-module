cmake_minimum_required(VERSION 3.4.1)
project(QuickBase64Mvp)

set (CMAKE_VERBOSE_MAKEFILE ON)

add_library(
    react-native-quick-base64-mvp    STATIC
    ../cpp/QuickBase64MvpImpl.cpp
)

set_target_properties(
    react-native-quick-base64-mvp PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_include_directories(
    react-native-quick-base64-mvp    PUBLIC
    ../cpp
)

target_link_libraries(
    react-native-quick-base64-mvp    jsi
    reactnative
    react_codegen_QuickBase64MvpSpec
)
