cmake_minimum_required(VERSION 3.16)

project(FluxBar VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick QuickEffects QmlModels)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(appFluxBar
    main.cpp
)

qt_add_qml_module(appFluxBar 
    URI FluxBar
    VERSION 1.0
    QML_FILES Main.qml
    SOURCES keyboardinput.h keyboardinput.cpp
    SOURCES icons.h icons.cpp
    RESOURCES resources.qrc
    SOURCES hotkey.h hotkey.cpp
    SOURCES utils.h utils.cpp
)

qt_add_resources(appFluxBar resources.qrc)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appFluxBar PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appFluxBar
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

find_package(rapidfuzz REQUIRED)

target_link_libraries(appFluxBar
    PRIVATE Qt6::Quick Qt6::QuickEffects Qt6::QmlModels
)
target_link_libraries(appFluxBar PRIVATE Qt6::Core)
target_link_libraries(appFluxBar PRIVATE Qt6::Core)
target_link_libraries(appFluxBar PRIVATE Qt6::Core)
target_link_libraries(appFluxBar PRIVATE Qt6::Core)
target_link_libraries(appFluxBar PRIVATE Qt6::Core)
target_link_libraries(appFluxBar PRIVATE Qt6::Core)
target_link_libraries(appFluxBar PRIVATE rapidfuzz::rapidfuzz)


include(GNUInstallDirs)
install(TARGETS appFluxBar 
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

