cmake_minimum_required(VERSION 3.19)
project(DigitalLogicSimulator LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

qt_standard_project_setup()
qt_add_executable(DigitalLogicSimulator
    WIN32
    MACOSX_BUNDLE

    main.cpp

    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    logic/pin.h
    logic/gate.h
    logic/andgate.h
    logic/orgate.h
    logic/notgate.h
    logic/connection.h
    logic/simulator.h

    graphics/graphicsview.h
    graphics/graphicsview.cpp

    graphics/gateitem.h
    graphics/gateitem.cpp

    graphics/wireitem.h
    graphics/wireitem.cpp

    graphics/gatepalette.h
    graphics/gatepalette.cpp
    logic/inputnode.h
    logic/outputnode.h
    logic/norgate.h
    logic/nandgate.h
    logic/xnorgate.h
    logic/xorgate.h
)
qt_add_translations(
    TARGETS DigitalLogicSimulator
    TS_FILES DigitalLogicSimulator_en_IN.ts
)

target_link_libraries(DigitalLogicSimulator
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS DigitalLogicSimulator
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET DigitalLogicSimulator
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
