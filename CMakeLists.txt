cmake_minimum_required(VERSION 3.16)
project(ExoIDCpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Quick REQUIRED)

find_package(OpenCV REQUIRED)

qt_add_executable(ExoIDCpp
    src/main.cpp
    src/appcontroller.h
    src/appcontroller.cpp
    src/protocolconfig.h
    src/protocolconfig.cpp
    src/cameramodel.h
    src/cameramodel.cpp
    src/videoanalyzer.h
    src/videoanalyzer.cpp
)

qt_add_qml_module(ExoIDCpp
    URI ExoID
    VERSION 1.0
    QML_FILES
        qml/Main.qml
)

target_link_libraries(ExoIDCpp
    PRIVATE Qt6::Quick
    ${OpenCV_LIBS}    # 🔹 OpenCV 링크

)
