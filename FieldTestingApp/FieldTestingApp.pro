QT += widgets

CONFIG += c++17

INCLUDEPATH += ../SoccerFieldLib

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ../SoccerFieldLib/Box2D/Collision/Shapes/b2ChainShape.cpp \
    ../SoccerFieldLib/Box2D/Collision/Shapes/b2CircleShape.cpp \
    ../SoccerFieldLib/Box2D/Collision/Shapes/b2EdgeShape.cpp \
    ../SoccerFieldLib/Box2D/Collision/Shapes/b2PolygonShape.cpp \
    ../SoccerFieldLib/Box2D/Collision/b2BroadPhase.cpp \
    ../SoccerFieldLib/Box2D/Collision/b2CollideCircle.cpp \
    ../SoccerFieldLib/Box2D/Collision/b2CollideEdge.cpp \
    ../SoccerFieldLib/Box2D/Collision/b2CollidePolygon.cpp \
    ../SoccerFieldLib/Box2D/Collision/b2Collision.cpp \
    ../SoccerFieldLib/Box2D/Collision/b2Distance.cpp \
    ../SoccerFieldLib/Box2D/Collision/b2DynamicTree.cpp \
    ../SoccerFieldLib/Box2D/Collision/b2TimeOfImpact.cpp \
    ../SoccerFieldLib/Box2D/Common/b2BlockAllocator.cpp \
    ../SoccerFieldLib/Box2D/Common/b2Draw.cpp \
    ../SoccerFieldLib/Box2D/Common/b2Math.cpp \
    ../SoccerFieldLib/Box2D/Common/b2Settings.cpp \
    ../SoccerFieldLib/Box2D/Common/b2StackAllocator.cpp \
    ../SoccerFieldLib/Box2D/Common/b2Timer.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2ChainAndCircleContact.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2ChainAndPolygonContact.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2CircleContact.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2Contact.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2ContactSolver.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2EdgeAndCircleContact.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2EdgeAndPolygonContact.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2PolygonAndCircleContact.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2PolygonContact.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2DistanceJoint.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2FrictionJoint.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2GearJoint.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2Joint.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2MotorJoint.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2MouseJoint.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2PrismaticJoint.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2PulleyJoint.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2RevoluteJoint.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2RopeJoint.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2WeldJoint.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2WheelJoint.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/b2Body.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/b2ContactManager.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/b2Fixture.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/b2Island.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/b2World.cpp \
    ../SoccerFieldLib/Box2D/Dynamics/b2WorldCallbacks.cpp \
    ../SoccerFieldLib/Box2D/Rope/b2Rope.cpp \
    ../SoccerFieldLib/soccerfield.cpp \
    ../SoccerFieldLib/soccerfieldwidget.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    ../SoccerFieldLib/Box2D/Box2D.h \
    ../SoccerFieldLib/Box2D/Collision/Shapes/b2ChainShape.h \
    ../SoccerFieldLib/Box2D/Collision/Shapes/b2CircleShape.h \
    ../SoccerFieldLib/Box2D/Collision/Shapes/b2EdgeShape.h \
    ../SoccerFieldLib/Box2D/Collision/Shapes/b2PolygonShape.h \
    ../SoccerFieldLib/Box2D/Collision/Shapes/b2Shape.h \
    ../SoccerFieldLib/Box2D/Collision/b2BroadPhase.h \
    ../SoccerFieldLib/Box2D/Collision/b2Collision.h \
    ../SoccerFieldLib/Box2D/Collision/b2Distance.h \
    ../SoccerFieldLib/Box2D/Collision/b2DynamicTree.h \
    ../SoccerFieldLib/Box2D/Collision/b2TimeOfImpact.h \
    ../SoccerFieldLib/Box2D/Common/b2BlockAllocator.h \
    ../SoccerFieldLib/Box2D/Common/b2Draw.h \
    ../SoccerFieldLib/Box2D/Common/b2GrowableStack.h \
    ../SoccerFieldLib/Box2D/Common/b2Math.h \
    ../SoccerFieldLib/Box2D/Common/b2Settings.h \
    ../SoccerFieldLib/Box2D/Common/b2StackAllocator.h \
    ../SoccerFieldLib/Box2D/Common/b2Timer.h \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2ChainAndCircleContact.h \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2ChainAndPolygonContact.h \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2CircleContact.h \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2Contact.h \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2ContactSolver.h \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2EdgeAndCircleContact.h \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2EdgeAndPolygonContact.h \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2PolygonAndCircleContact.h \
    ../SoccerFieldLib/Box2D/Dynamics/Contacts/b2PolygonContact.h \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2DistanceJoint.h \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2FrictionJoint.h \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2GearJoint.h \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2Joint.h \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2MotorJoint.h \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2MouseJoint.h \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2PrismaticJoint.h \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2PulleyJoint.h \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2RevoluteJoint.h \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2RopeJoint.h \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2WeldJoint.h \
    ../SoccerFieldLib/Box2D/Dynamics/Joints/b2WheelJoint.h \
    ../SoccerFieldLib/Box2D/Dynamics/b2Body.h \
    ../SoccerFieldLib/Box2D/Dynamics/b2ContactManager.h \
    ../SoccerFieldLib/Box2D/Dynamics/b2Fixture.h \
    ../SoccerFieldLib/Box2D/Dynamics/b2Island.h \
    ../SoccerFieldLib/Box2D/Dynamics/b2TimeStep.h \
    ../SoccerFieldLib/Box2D/Dynamics/b2World.h \
    ../SoccerFieldLib/Box2D/Dynamics/b2WorldCallbacks.h \
    ../SoccerFieldLib/Box2D/Rope/b2Rope.h \
    ../SoccerFieldLib/SoccerFieldLib_global.h \
    ../SoccerFieldLib/soccerfield.h \
    ../SoccerFieldLib/soccerfieldwidget.h \
    mainwindow.h

FORMS += \
    mainwindow.ui

RESOURCES += \
    ../SoccerFieldLib/images.qrc

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    scene_kick_demo.json
