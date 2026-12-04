#include "managermenuview.h"
#include "ui_managermenuview.h"
#include "managercontroller.h"

#include <QLineEdit>
#include <QInputDialog>

ManagerMenuView::ManagerMenuView(ManagerController *controller, QWidget *parent)
    : QWidget(parent), controller(controller), ui(new Ui::ManagerMenuView)
{
    ui->setupUi(this);
    setWindowTitle("Manager Menu");
    connect(ui->managerMenuDashboardBtn, &QPushButton::clicked, this, &ManagerMenuView::dashboardBtnClicked);
    connect(ui->managerMenuSignOutBtn, &QPushButton::clicked, this, &ManagerMenuView::signoutBtnClicked);
}

void ManagerMenuView::visualUpdateUserType(const QString &userType) {

    if(userType == "System Administrator") {

        ui->dashboardUserLbl_2->setText("System Admin");

    } else {

        ui->dashboardUserLbl_2->setText(userType);

    }

}

void ManagerMenuView::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
//    resetVisuals();
    displayMenu();
}

void ManagerMenuView::updatePriceBtnClicked(const QString &menuItemName){

    // Quickly erase the warning box if there was a message there previously
    ui->managerMenuWarningLbl->setText("");

    // First we need to get the desired new price from the manager.
    bool ok;
    double newPrice = QInputDialog::getDouble(this, "Update Menu Item Price", "New Price:", 0.0, 0.0, std::numeric_limits<double>::max(), 2, &ok);

    // The bool var 'ok' records whether or not the user clicks ok, or closes the popup
    if (ok){

        // We inform the controller of the price adjustment
        PriceChangeResult result = controller->changePrice(menuItemName, QString::number(newPrice));

        // If the price adjustment wasn't accepted
        if (result.isSaved == false){

            // We inform the user
            ui->managerMenuWarningLbl->setText(result.message);

        // Otherwise
        } else {

            // We redraw the menu to reflect the new price
            displayMenu();

        }

    }

}

void ManagerMenuView::dashboardBtnClicked(){

    emit requestViewChange(ViewType::DashboardView);

}

void ManagerMenuView::signoutBtnClicked(){

    emit requestViewChange(ViewType::LoginView);

}


void ManagerMenuView::displayMenu() {

    // First we must delete the widgets that are on the menu
    while (QLayoutItem *entryLayout = ui->managerMenuScrollCont->takeAt(0)){

        // We then check if the returned item is a widget. We only really do this as to prevent calls to nullptr.
        if(QWidget *entryWidget = entryLayout->widget()){

            // Then delete it
            entryWidget->deleteLater();

        }

        delete entryLayout;

    }

    // Now we must construct each category on the menu, including its items
    for (QString currentCategory : controller->categories()){
//    for (int i = 0; i < 4; i++){

        // We add a label that will separate this category from the rest
        QLabel *categoryLabel = new QLabel("Category: " /*+ currentCategory*/);
        ui->managerMenuScrollCont->addWidget(categoryLabel);

        // As well as a nice little visual divider
        QFrame *divider = new QFrame;
        divider->setFixedHeight(1);
        divider->setStyleSheet("background-color: #DEDDDA;");
        divider->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        ui->managerMenuScrollCont->addWidget(divider);

        // Then we loop over each item in that category
        for (ManagerMenuEntry currentEntry : controller->itemsIn(currentCategory)){
//        for (int j = 0; j < 10; j++){

            // First we make a container for this entry
            QWidget *entryContainer = new QWidget;

            // Set it to a grid container
            QGridLayout *gridLayout = new QGridLayout(entryContainer);
            gridLayout->setContentsMargins(0,9,9,9);

            // Now we add labels about the given order's information
            gridLayout->addWidget(new QLabel("Item Name: " + currentEntry.name), 0, 0);
            gridLayout->addWidget(new QLabel("Price: " + QLocale().toCurrencyString(currentEntry.priceCents/100.0)), 0, 1);
            gridLayout->addWidget(new QLabel("Available"), 0, 2);
            gridLayout->addWidget((new QLabel("Ingredients: " + currentEntry.ingredients.join(", "))), 1, 0, 1, 2);

            // We also add a button to add the given menu item to the client's order
            QPushButton *addBtn = new QPushButton("Update Price", this);
            // Link the button so that it can actually call a function
            QString localEntryName = currentEntry.name;
            connect(addBtn, &QPushButton::clicked, this, [this, localEntryName] ()
                {
                    ManagerMenuView::updatePriceBtnClicked(localEntryName);
                }
            );

            addBtn->setMinimumWidth(200);
            addBtn->setMaximumWidth(200);
            gridLayout->addWidget(addBtn, 0, 3,Qt::AlignRight);

            // Then we add this entry to the menu
            ui->managerMenuScrollCont->addWidget(entryContainer);

        }

    }

}
