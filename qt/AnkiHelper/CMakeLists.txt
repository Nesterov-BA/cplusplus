cmake_minimum_required(VERSION 3.16)

project(AnkiHelper VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ========== FIND OpenSSL ==========
find_package(OpenSSL REQUIRED)

if(OPENSSL_FOUND)
    message(STATUS "✅ OpenSSL found:")
    message(STATUS "  Include: ${OPENSSL_INCLUDE_DIR}")
    message(STATUS "  Libraries: ${OPENSSL_LIBRARIES}")
else()
    message(FATAL_ERROR "❌ OpenSSL not found! Install it: sudo pacman -S openssl")
endif()
# ===================================

# ========== FIND MeCab ==========
find_path(MECAB_INCLUDE_DIR
    NAMES mecab.h
    PATHS /usr/include
          /usr/local/include
          /opt/mecab/include
)

find_library(MECAB_LIBRARY
    NAMES mecab libmecab
    PATHS /usr/lib
          /usr/local/lib
          /opt/mecab/lib
          /usr/lib64
)

if(NOT MECAB_INCLUDE_DIR)
    message(FATAL_ERROR "❌ Header mecab.h not found! Install: yay -S mecab")
endif()

if(NOT MECAB_LIBRARY)
    message(FATAL_ERROR "❌ MeCab library not found! Install: yay -S mecab")
endif()

set(MECAB_INCLUDE_DIRS ${MECAB_INCLUDE_DIR})
set(MECAB_LIBRARIES ${MECAB_LIBRARY})

message(STATUS "✅ MeCab found:")
message(STATUS "  Include: ${MECAB_INCLUDE_DIR}")
message(STATUS "  Library: ${MECAB_LIBRARY}")
# ===================================

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
        src/main.cpp
        src/mainwindow.cpp
        src/rtkwidget.cpp
        src/wordsighlighter.cpp
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(AnkiHelper
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    if(ANDROID)
        add_library(AnkiHelper SHARED ${PROJECT_SOURCES})
    else()
        add_executable(AnkiHelper ${PROJECT_SOURCES})
    endif()
endif()

# ========== LINK LIBRARIES ==========
target_link_libraries(AnkiHelper PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    ${MECAB_LIBRARIES}
    ${OPENSSL_LIBRARIES}          # <-- ADD THIS: OpenSSL libraries
)

target_include_directories(AnkiHelper PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_include_directories(AnkiHelper PRIVATE
    ${MECAB_INCLUDE_DIRS}
    ${OPENSSL_INCLUDE_DIR}        # <-- ADD THIS: OpenSSL include dir
)
# ====================================

if(${QT_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.AnkiHelper)
endif()
set_target_properties(AnkiHelper PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS AnkiHelper
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(AnkiHelper)
endif()
