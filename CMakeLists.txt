cmake_minimum_required(VERSION 3.16)

project(Proyecto_Gamificacion VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Multimedia)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Proyecto_Gamificacion
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        Resources.qrc
        Jugador.h Jugador.cpp
        VistaJuego.h VistaJuego.cpp
        MenuPrincipal.h MenuPrincipal.cpp
        JuegoCiencia.h JuegoCiencia.cpp
        ColaPreguntasCiencia.h ColaPreguntasCiencia.cpp
        JuegoPolitica.h JuegoPolitica.cpp
        ColaPreguntasPolitica.h ColaPreguntasPolitica.cpp
        ColaPreguntasArte.h ColaPreguntasArte.cpp
        JuegoArte.h JuegoArte.cpp
        ColaPreguntasHistoria.h ColaPreguntasHistoria.cpp
        JuegoHistoria.h JuegoHistoria.cpp
        JuegoCambioBandos.h JuegoCambioBandos.cpp
        JuegoBatallaFinal.h JuegoBatallaFinal.cpp
        JuegoAulaKant.h JuegoAulaKant.cpp
        JuegoLabRene.h JuegoLabRene.cpp
        NivelVideo.h NivelVideo.cpp

        GestorUsuarios.h GestorUsuarios.cpp
        Usuario.h
        RegistroUsuario.h RegistroUsuario.cpp
        LoginUsuario.h LoginUsuario.cpp
        GestorLogros.h GestorLogros.cpp
        VentanaLogros.h VentanaLogros.cpp
        QuickSort.h QuickSort.cpp
        VentanaTablero.h VentanaTablero.cpp
        GrafoLobby.h GrafoLobby.cpp

    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET Proyecto_Gamificacion APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(Proyecto_Gamificacion SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(Proyecto_Gamificacion
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(Proyecto_Gamificacion
    PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Multimedia
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Proyecto_Gamificacion)
endif()
set_target_properties(Proyecto_Gamificacion PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Proyecto_Gamificacion
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Proyecto_Gamificacion)
endif()
