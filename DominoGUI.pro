QT += widgets

CONFIG += c++17

SOURCES += \
    boardwidget.cpp \
    gamesettingsdialog.cpp \
    handwidget.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    boardwidget.h \
    gamesettingsdialog.h \
    handwidget.h \
    mainwindow.h

FORMS += \
    gamesettingsdialog.ui \
    mainwindow.ui

INCLUDEPATH += $$PWD/include

# Указываем полный путь к библиотеке (скопированной в папку проекта)
LIBS += $$PWD/libDominoLogic.dll.a

# Копирование DLL в папку сборки
win32 {
    CONFIG(debug, debug|release) {
        DLL_DEST = $$OUT_PWD/debug
    } else {
        DLL_DEST = $$OUT_PWD/release
    }
}