#include "pickupview.h"
#include "ui_pickupview.h"
#include "viewtype.h"
#include "cashiercontroller.h"

#include <QLineEdit>

PickupView::PickupView(CashierController *controller, QWidget *parent) :
    QWidget(parent), controller(controller), ui(new Ui::PickupView)
{
    ui->setupUi(this);
    connect(ui->pickupDashboardBtn, &QPushButton::clicked, this, &PickupView::dashboardBtnClicked);
    connect(ui->pickupSignOutBtn, &QPushButton::clicked, this, &PickupView::signoutBtnClicked);
}

PickupView::~PickupView()
{
    delete ui;
}

void PickupView::visualUpdateUserType(const QString &userType) {

    if(userType == "System Administrator") {

        ui->pickupUserLbl->setText("System Admin");

    } else {

        ui->pickupUserLbl->setText(userType);

    }

}

void PickupView::showEvent(QShowEvent *event) {

    // Whenever the menu becomes visible, we need to refresh it to reflect the menu and its items, if they have been updated.
    displayCompetedOrders();

}

void PickupView::dashboardBtnClicked(){

    emit requestViewChange(ViewType::DashboardView);

}

void PickupView::signoutBtnClicked(){

    emit requestViewChange(ViewType::LoginView);

}

void PickupView::pickupBtnClicked(int orderId){

    // We tell the controller what to mark for pickup, and it if returns true, that means it was marked properly
    if (controller->markPickedUp(orderId)){

        // Knowing it has been marked properly, we need to re-render the completed orders to reflect the new list
        displayCompetedOrders();

    }

}

void PickupView::displayCompetedOrders() {

    // First we must delete the widgets that are on the menu
    while (QLayoutItem *entryLayout = ui->pickupScrollCont->takeAt(0)){

        // We then check if the returned item is a widget. We only really do this as to prevent calls to nullptr.
        if(QWidget *entryWidget = entryLayout->widget()){

            // Then delete it
            entryWidget->deleteLater();

        }

        delete entryLayout;

    }

    // Now we must construct each category on the menu, including its items
//    for (QString currentCategory : controller->categories()){
    for (int i = 0; i < 4; i++){

        // We add a label that will separate this category from the rest
//        QLabel *categoryLabel = new QLabel("Category: budda");
//        ui->pickupScrollCont->addWidget(categoryLabel);


        // Then we loop over each item in that category
//        for (MenuEntry currentEntry : controller->itemsIn(currentCategory)){
        for (int j = 0; j < 10; j++){



            // First we make a container for this entry
            QWidget *entryContainer = new QWidget;

            // Set it to a grid container
            QGridLayout *gridLayout = new QGridLayout(entryContainer);
            gridLayout->setContentsMargins(0,9,9,9);

            // Now we add labels about the given order's information
            gridLayout->addWidget(new QLabel("Order Number: 10000"), 0, 0);
            gridLayout->addWidget(new QLabel("Customer Name: burger"), 0, 1);
            gridLayout->addWidget(new QLabel("Items Purchased: 100000^2"), 1, 0);
            gridLayout->addWidget((new QLabel("Order Date and Time: today!")), 1, 1);

            // We also add a button to add the given menu item to the client's order
            QPushButton *addBtn = new QPushButton("Mark as Picked Up", this);
            // Link the button so that it can actually call a function
            int localId = /*currentEntry.name*/ 1;
            connect(addBtn, &QPushButton::clicked, this, [this, localId] ()
                {
                    PickupView::pickupBtnClicked(localId);
                }
            );

            addBtn->setMinimumWidth(200);
            addBtn->setMaximumWidth(200);
            gridLayout->addWidget(addBtn, 0, 3,Qt::AlignRight);

            // Then we add this entry to the menu
            ui->pickupScrollCont->addWidget(entryContainer);

            // As well as a nice little visual divider
            QFrame *divider = new QFrame;
            divider->setFixedHeight(1);
            divider->setStyleSheet("background-color: #DEDDDA;");
            divider->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            ui->pickupScrollCont->addWidget(divider);

        }

    }

}
