add_library(naval_core STATIC components.cpp)

target_include_directories(naval_core PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(naval_core PUBLIC 
    Eigen3::Eigen 
    spdlog::spdlog
)
