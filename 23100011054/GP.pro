#23100011054-ZEYNEP SUDE BOREKCI
QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    kitislem.cpp \
    main.cpp \
    mainwindow.cpp\
    oduncalma.cpp \
    oduncteslim.cpp \
    uyeislem.cpp

HEADERS += \
    kitislem.h \
    mainwindow.h \
    oduncalma.h \
    oduncteslim.h \
    uyeislem.h


FORMS += \
    kitislem.ui \
    mainwindow.ui \
    oduncalma.ui \
    oduncteslim.ui \
    uyeislem.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES +=

RESOURCES += \
    images.qrc \
    images.qrc
