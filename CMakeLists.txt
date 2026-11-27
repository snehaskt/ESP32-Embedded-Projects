cmake_minimum_required(VERSION 3.16)

set(EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_LIST_DIR}/05_wifi_application/main")
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/05_wifi_application/sdkconfig")
    set(SDKCONFIG_DEFAULTS "${CMAKE_CURRENT_LIST_DIR}/05_wifi_application/sdkconfig")
endif()

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(05_wifi_application)
