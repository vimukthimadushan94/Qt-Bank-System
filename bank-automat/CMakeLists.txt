cmake_minimum_required(VERSION 3.16)

project(bank-automat VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets SerialPort Network)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        numberpad.cpp
        numberpad.h
        numberpad.ui
        loginpage.cpp
        loginpage.h
        loginpage.ui
)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(bank-automat
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        homepage.h homepage.cpp homepage.ui
        resources.qrc
        resources.qrc
        reader.h reader.cpp
        card.h card.cpp
        dashboard.h dashboard.cpp dashboard.ui
        sessionmanager.h sessionmanager.cpp
        multicarddashboardpage.h multicarddashboardpage.cpp multicarddashboardpage.ui
        createcustomerPage.h createcustomerPage.cpp createcustomerPage.ui
        createaccount.h createaccount.cpp createaccount.ui
        registerdashboard.h registerdashboard.cpp registerdashboard.ui
        createcardpage.h createcardpage.cpp createcardpage.ui
        activityfilter.h activityfilter.cpp
        transferpage.h transferpage.cpp transferpage.ui
        withdrawpage.h withdrawpage.cpp withdrawpage.ui
        depositpage.h depositpage.cpp depositpage.ui
        environment.h environment.cpp
        transactionpage.h transactionpage.cpp transactionpage.ui
    )
else()
    if(ANDROID)
        add_library(bank-automat SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(bank-automat
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(bank-automat PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt6::SerialPort Qt6::Network)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.bank-automat)
endif()
set_target_properties(bank-automat PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS bank-automat
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(bank-automat)
endif()
