TARGET = QT_CRUD

CONFIG += c++11

QT += core gui sql
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

# Si vous utilisez ODBC sur Windows, décommentez la ligne suivante:
# LIBS += -lodbc32

HEADERS += \
    connection.h \
    mainwindow.h

SOURCES += \
    connection.cpp \
    main.cpp \
    mainwindow.cpp  # <-- ATTENTION: connection.cpp est retiré ici

FORMS += \
    mainwindow.ui
