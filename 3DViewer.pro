QT       += core gui
QT       += openglwidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    animation.cpp \
    camera.cpp \
    cameraAnimator.cpp \
    cameraMouseCtrl.cpp \
    cameraPose.cpp \
    cameraProjection.cpp \
    light.cpp \
    main.cpp \
    mainwindow.cpp \
    mesh.cpp \
    meshBuffer.cpp \
    meshLoader.cpp \
    object.cpp \
    objectAnimator.cpp \
    render.cpp \
    shader.cpp \
    theopenglwidget.cpp

HEADERS += \
    animation.h \
    camera.h \
    cameraAnimator.h \
    cameraMouseCtrl.h \
    cameraPose.h \
    cameraProjection.h \
    light.h \
    mainwindow.h \
    mesh.h \
    meshBuffer.h \
    meshLoader.h \
    object.h \
    objectAnimator.h \
    render.h \
    shader.h \
    theopenglwidget.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc

INCLUDEPATH += E:/code/lib/libigl/libigl-2.6.1/include
INCLUDEPATH += E:/code/lib/eigen/eigen-3.4.1

RC_ICONS = icon/cubic.ico
