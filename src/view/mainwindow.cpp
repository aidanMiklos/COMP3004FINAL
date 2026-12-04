/*
 * MainWindow -- implementation
 *
 * TODO:
 *   - Put the pages in a QStackedWidget with LoginView first.
 *   - After login: header shows '<role>: <name>', and only the Customer or
 *     Kitchen menu is visible (neither for cashier, manager or
 *     administrator). [D1 p.3 Feature 1]
 *   - Log out: tell AccountController, clear every page, switch back to
 *     LoginView. [D1 p.3 Feature 1]
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "dashboardview.h"
#include "loginview.h"
#include "makeorderview.h"
#include "menuview.h"
#include "orderqueueview.h"
#include <QStackedWidget>
#include "viewtype.h"
#include "accountcontroller.h"
#include "managermenuview.h"
#include "pickupview.h"

MainWindow::MainWindow(AccountController *accounts, MenuController *menu,
                       OrderController *orders, DashboardController *dashboard,
                       KitchenController *kitchen, CashierController *cashier,
                       ManagerController *manager, QWidget *parent)
    : QMainWindow(parent),
      accountController(accounts),
      loginView(new LoginView(accounts, this)),
      menuView(new MenuView(menu, this)),
      makeOrderView(new MakeOrderView(orders, menu, this)),
      dashboardView(new DashboardView(dashboard, orders, this)),
      orderQueueView(new OrderQueueView(kitchen, this)),
      managerMenuView(new ManagerMenuView(manager,this)),
      pickupView(new PickupView(cashier,this)),
      ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("DragonEndPOS");
    // TODO: stack the pages, add the header label, the role menus and File > Log out.

    widgetStack = ui->stackedWidget;

    widgetStack->addWidget(loginView);
    widgetStack->addWidget(dashboardView);
    widgetStack->addWidget(makeOrderView);
    widgetStack->addWidget(orderQueueView);
    widgetStack->addWidget(menuView);
    widgetStack->addWidget(managerMenuView);
    widgetStack->addWidget(pickupView);

    widgetStack->setCurrentWidget(loginView);

    // Connections

    // View Change Connections
    connect(loginView, &LoginView::requestViewChange, this, &MainWindow::handleViewSwap);
    connect(dashboardView, &DashboardView::requestViewChange, this, &MainWindow::handleViewSwap);
    connect(orderQueueView, &OrderQueueView::requestViewChange, this, &MainWindow::handleViewSwap);
    connect(makeOrderView, &MakeOrderView::requestViewChange, this, &MainWindow::handleViewSwap);
    connect(managerMenuView, &ManagerMenuView::requestViewChange, this, &MainWindow::handleViewSwap);
    connect(pickupView, &PickupView::requestViewChange, this, &MainWindow::handleViewSwap);

}

// ----------------- PRIVATE SLOTS -----------------

void MainWindow::handleViewSwap(ViewType requestedType)
{
    // We setCurrentWidget depending on the requested ViewType

    switch(requestedType)
    {

        case ViewType::DashboardView:
            ui->stackedWidget->setCurrentWidget(dashboardView);
            dashboardView->visualUpdateUserType(accountController->currentRole(), accountController->currentName());
            break;

        case ViewType::LoginView:
            accountController->logout();
            ui->stackedWidget->setCurrentWidget(loginView);
            break;

        case ViewType::MakeOrderView:
            ui->stackedWidget->setCurrentWidget(makeOrderView);
            makeOrderView->visualUpdateUserType(accountController->currentRole());
            break;

        case ViewType::MenuView:
            ui->stackedWidget->setCurrentWidget(menuView);
            break;

            // Temp
        case ViewType::OrderDetailsView:
            ui->stackedWidget->setCurrentWidget(dashboardView);
            break;

        case ViewType::OrderQueueView:
            ui->stackedWidget->setCurrentWidget(orderQueueView);
            orderQueueView->visualUpdateUserType(accountController->currentRole());
            break;

        case ViewType::ManagerMenuView:
            ui->stackedWidget->setCurrentWidget(managerMenuView);
            managerMenuView->visualUpdateUserType(accountController->currentRole());
            break;

        case ViewType::PickupView:
            ui->stackedWidget->setCurrentWidget(pickupView);
            pickupView->visualUpdateUserType(accountController->currentRole());
            break;

    }
}

QString MainWindow::retrieveUsername(){

    // Retrieve username from account controller, for now just return "Henri"

    QString test = "Henri";

    return test;

}
