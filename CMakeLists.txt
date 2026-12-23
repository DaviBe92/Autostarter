cmake_minimum_required(VERSION 3.24...3.26)

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/common/bootstrap.cmake" NO_POLICY_SCOPE)

project(${_name} VERSION ${_version})

# Display version for the Plug-in Manager and installer; the numeric version above is needed for the DLL resource.
string(JSON PLUGIN_VERSION_LABEL ERROR_VARIABLE _label_error GET ${buildspec} versionLabel)
if(_label_error OR NOT PLUGIN_VERSION_LABEL)
  set(PLUGIN_VERSION_LABEL ${PROJECT_VERSION})
endif()

include(compilerconfig)
include(defaults)
include(helpers)

add_library(${CMAKE_PROJECT_NAME} MODULE)
target_compile_features(${CMAKE_PROJECT_NAME} PRIVATE cxx_std_20)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE PLUGIN_VERSION_LABEL="${PLUGIN_VERSION_LABEL}")
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE shell32 ole32 uuid)

find_package(libobs REQUIRED)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE OBS::libobs)

find_package(obs-frontend-api REQUIRED)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE OBS::obs-frontend-api)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE Qt6::Core Qt6::Widgets)
set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES AUTOMOC ON)

target_sources(
  ${CMAKE_PROJECT_NAME}
  PRIVATE src/plugin-main.cpp
          src/launch-widget.cpp
          src/launch-widget.hpp
          src/settings-widget.cpp
          src/settings-widget.hpp
          src/config.cpp
          src/config-json.cpp
          src/config.hpp
          src/autostart.cpp
          src/autostart.hpp)

set_target_properties_plugin(${CMAKE_PROJECT_NAME} PROPERTIES OUTPUT_NAME ${_name})

enable_testing()
add_executable(config-test tests/config-test.cpp src/config-json.cpp src/config.hpp)
target_compile_features(config-test PRIVATE cxx_std_20)
target_include_directories(config-test PRIVATE src)
target_link_libraries(config-test PRIVATE Qt6::Core)
add_test(NAME config-test COMMAND config-test)
set_tests_properties(config-test PROPERTIES ENVIRONMENT_MODIFICATION
                                            "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>")
