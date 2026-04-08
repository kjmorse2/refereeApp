QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    model/course.cpp \
    model/explanation.cpp \
    model/module.cpp \
    model/question.cpp \
    model/topic.cpp \
    model/soccerfield.cpp \
    view/soccerfieldwidget.cpp \
    view/mainwindow.cpp \
    main.cpp \

HEADERS += \
    model/course.h \
    model/explanation.h \
    model/module.h \
    model/question.h \
    model/topic.h \
    model/soccerfield.h \
    view/soccerfieldwidget.h \
    view/mainwindow.h \

FORMS += \
    ui/mainwindow.ui \

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
