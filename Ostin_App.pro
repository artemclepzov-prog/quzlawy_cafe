QT       += core gui sql network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    addeditproductframe.cpp \
    authorizationwindow.cpp \
    global.cpp \
    main.cpp \
    productframe.cpp \
    productpreview.cpp

HEADERS += \
    addeditproductframe.h \
    authorizationwindow.h \
    global.h \
    productframe.h \
    productpreview.h

FORMS += \
    addeditproductframe.ui \
    authorizationwindow.ui \
    productframe.ui \
    productpreview.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    pic.qrc
