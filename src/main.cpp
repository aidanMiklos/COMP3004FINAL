/*
 * main.cpp -- program entry point
 *
 * Creates one of each controller for the whole run and the MainWindow, then
 * starts the Qt event loop. The data is loaded from the database the first
 * time CafeDataStore is used.
 *
 * Spec notes:
 *   - The system runs on a single host. [D1 p.4 Implementation Requirements]
 *   - The TA extracts the zip, opens the .pro file in Qt Creator, and builds
 *     and runs it on the course VM in under three minutes without changing
 *     paths or settings. [D1 p.4 Submission Requirements]
 *   - All data is loaded from the copy of dragonEndPOS.sqlite3 in the build
 *     directory (Option A in the .pro). The program stops with a message if
 *     it is missing. [D2 Persistent Data Storage Requirements]
 */

#include <QApplication>
#include <QFile>
#include <QMessageBox>

#include "accountcontroller.h"
#include "cafedatastore.h"
#include "dashboardcontroller.h"
#include "kitchencontroller.h"
#include "mainwindow.h"
#include "menucontroller.h"
#include "ordercontroller.h"
#include "cashiercontroller.h"
#include "managercontroller.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    if (!QFile::exists(CafeDataStore::databasePath())) {
        QMessageBox::critical(nullptr, "DragonEndPOS",
                              "The database file dragonEndPOS.sqlite3 was not found in the build "
                              "directory. Build the project again to copy the default database "
                              "into it.");
        return 1;
    }

    // One of each controller for the whole run; each reaches the data only
    // through CafeDataStore (Figure 1).
    AccountController accounts;
    MenuController menu;
    OrderController orders(accounts);
    DashboardController dashboard(accounts);
    KitchenController kitchen;
    CashierController cashier;
    ManagerController manager;

    MainWindow window(&accounts, &menu, &orders, &dashboard, &kitchen, &cashier, &manager);
    window.show();

    return app.exec();
}
