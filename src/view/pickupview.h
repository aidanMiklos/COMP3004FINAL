#ifndef PICKUPVIEW_H
#define PICKUPVIEW_H

#include "viewtype.h"
#include <QWidget>

namespace Ui {
class PickupView;
}

class CashierController;

class PickupView : public QWidget
{
    Q_OBJECT

public:
    explicit PickupView(CashierController *controller, QWidget *parent = nullptr);
    ~PickupView();
    void visualUpdateUserType(const QString &userType);

signals:

    // Signal for MainWindow to request the view be swapped
    void requestViewChange(ViewType requestedView);

protected:
    void showEvent(QShowEvent *event) override;

private:
    CashierController *controller;
    Ui::PickupView *ui;

    void displayCompetedOrders();

private slots:
    void dashboardBtnClicked();
    void signoutBtnClicked();
    void pickupBtnClicked(int orderId);

};

#endif // PICKUPVIEW_H
