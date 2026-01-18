cmake_minimum_required(VERSION 3.16)

project(MiniWeatherClient VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- ExecutableIcon
if (WIN32)
    #target_sources(${PROJECT_NAME} PRIVATE resources/app_icon.rc)
    set(APP_ICON_RESOURCE_WINDOWS "${CMAKE_CURRENT_SOURCE_DIR}/resources/app_icon.rc")
endif()


find_package(Qt6 REQUIRED COMPONENTS Quick)
find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(appMiniWeatherClient
    main.cpp
    ${APP_ICON_RESOURCE_WINDOWS}
)

set(QT_QML_GENERATE_QMLTYPES ON)

qt_add_qml_module(appMiniWeatherClient
    URI MiniWeatherClient
    VERSION 1.0
    QML_FILES
        Main.qml
        qml/Title.qml
        SOURCES include/ApiManager.hpp src/ApiManager.cpp
        QML_FILES qml/TitleWithImages.qml
        QML_FILES assets/Cloud.qml assets/Rain.qml
)

target_include_directories(appMiniWeatherClient PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include)

qt_add_resources(QT_RCC_SOURCES resources/resources.qrc)
target_sources(appMiniWeatherClient PRIVATE ${QT_RCC_SOURCES})

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appMiniWeatherClient PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appMiniWeatherClient
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appMiniWeatherClient
    PRIVATE Qt6::Quick
)
target_link_libraries(appMiniWeatherClient PRIVATE Qt6::Core)

include(GNUInstallDirs)
install(TARGETS appMiniWeatherClient
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
