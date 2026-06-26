cmake_minimum_required(VERSION 3.16)

project(pong_ondrisek VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(apppong_ondrisek
    main.cpp
    playerpaddle.cpp
)

qt_add_qml_module(apppong_ondrisek
    URI pong_ondrisek
    VERSION 1.0
    QML_FILES
        Main.qml
        SOURCES
        SOURCES playerpaddle.h playerpaddle.cpp
        SOURCES ball.h ball.cpp
        SOURCES timer.h timer.cpp
        SOURCES scene.h scene.cpp
        SOURCES
        SOURCES engine.h engine.cpp

)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(apppong_ondrisek PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.apppong_ondrisek
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(apppong_ondrisek
    PRIVATE Qt6::Quick
)
target_link_libraries(apppong_ondrisek PRIVATE Qt6::Core)
target_link_libraries(apppong_ondrisek PRIVATE Qt6::Core)
target_link_libraries(apppong_ondrisek PRIVATE Qt6::Core)
target_link_libraries(apppong_ondrisek PRIVATE Qt6::Core)
target_link_libraries(apppong_ondrisek PRIVATE Qt6::Core)

include(GNUInstallDirs)
install(TARGETS apppong_ondrisek
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
