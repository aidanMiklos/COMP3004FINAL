# DragonEndPOS.pro -- qmake project file
#
# Spec notes:
#   - Build with qmake, not CMake; this file lists every .cpp, .h and .ui
#     file. [D1 p.4 Submission Requirements]
#   - No hardcoded absolute paths ($$PWD is relative to this file).
#     [D1 p.5 Submission Requirements]
#   - C++ with Qt Creator 6.0.2 on the course VM, using only libraries
#     already on the VM. [D1 p.4 Implementation Requirements]

QT += core gui widgets sql
CONFIG += c++17
TEMPLATE = app
TARGET = DragonEndPOS

# Database setup: Option A [D2 Submission Requirements, Appendix A]
# dragonEndPOS.sqlite3 next to this file holds the default data and is never
# changed by the program. On the first build it is copied into the build
# directory, and the program uses that copy. Deleting the copy and building
# again resets the data to the defaults.
copydb.commands = test -f $$OUT_PWD/dragonEndPOS.sqlite3 \
    || cp $$PWD/dragonEndPOS.sqlite3 $$OUT_PWD/
QMAKE_EXTRA_TARGETS += copydb
PRE_TARGETDEPS += copydb

# One folder per subsystem in Figure 1.
INCLUDEPATH += \
    $$PWD/src/model \
    $$PWD/src/controller \
    $$PWD/src/view

SOURCES += \
    src/main.cpp \
    src/model/cafedatastore.cpp \
    src/model/cashier.cpp \
    src/model/customer.cpp \
    src/model/ingredient.cpp \
    src/model/kitchenstaff.cpp \
    src/model/manager.cpp \
    src/model/menuitem.cpp \
    src/model/order.cpp \
    src/model/orderitem.cpp \
    src/model/orderqueue.cpp \
    src/model/pickuplist.cpp \
    src/model/recipeingredient.cpp \
    src/model/sqlitestorage.cpp \
    src/model/staff.cpp \
    src/model/systemadministrator.cpp \
    src/model/user.cpp \
    src/controller/accountcontroller.cpp \
    src/controller/cashiercontroller.cpp \
    src/controller/dashboardcontroller.cpp \
    src/controller/kitchencontroller.cpp \
    src/controller/managercontroller.cpp \
    src/controller/menucontroller.cpp \
    src/controller/ordercontroller.cpp \
    src/view/dashboardview.cpp \
    src/view/loginview.cpp \
    src/view/mainwindow.cpp \
    src/view/makeorderview.cpp \
    src/view/managermenuview.cpp \
    src/view/menuview.cpp \
    src/view/orderdetailsview.cpp \
    src/view/orderqueueview.cpp \
    src/view/pickupview.cpp

HEADERS += \
    src/model/cafedatastore.h \
    src/model/cashier.h \
    src/model/customer.h \
    src/model/datastorage.h \
    src/model/ingredient.h \
    src/model/kitchenstaff.h \
    src/model/manager.h \
    src/model/menuitem.h \
    src/model/order.h \
    src/model/orderitem.h \
    src/model/orderqueue.h \
    src/model/pickuplist.h \
    src/model/recipeingredient.h \
    src/model/sqlitestorage.h \
    src/model/staff.h \
    src/model/systemadministrator.h \
    src/model/user.h \
    src/controller/accountcontroller.h \
    src/controller/cashiercontroller.h \
    src/controller/dashboardcontroller.h \
    src/controller/kitchencontroller.h \
    src/controller/managercontroller.h \
    src/controller/menucontroller.h \
    src/controller/ordercontroller.h \
    src/view/dashboardview.h \
    src/view/loginview.h \
    src/view/mainwindow.h \
    src/view/makeorderview.h \
    src/view/managermenuview.h \
    src/view/menuview.h \
    src/view/orderdetailsview.h \
    src/view/orderqueueview.h \
    src/view/pickupview.h \
    src/view/viewtype.h

FORMS += \
    src/view/makeorderview.ui \
    src/view/managermenuview.ui \
    src/view/menuview.ui \
    src/view/orderdetailsview.ui \
    src/view/orderqueueview.ui \
    src/view/dashboardview.ui \
    src/view/loginview.ui \
    src/view/mainwindow.ui \
    src/view/pickupview.ui

# Shown in Qt Creator.
DISTFILES += \
    dragonEndPOS.sqlite3 \
    database/schema.sql
