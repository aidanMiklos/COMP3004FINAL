#ifndef PICKUPVIEW_H
#define PICKUPVIEW_H

#include "viewtype.h"
#include <QWidget>

namespace Ui {
class PickupView;
}

class PickupView : public QWidget
{
    Q_OBJECT

public:
    explicit PickupView(QWidget *parent = nullptr);
    ~PickupView();
    void visualUpdateUserType(const QString &userType);

signals:

    // Signal for MainWindow to request the view be swapped
    void requestViewChange(ViewType requestedView);

protected:
    void showEvent(QShowEvent *event) override;

private:
    Ui::PickupView *ui;

    void displayCompetedOrders();

private slots:
    void dashboardBtnClicked();
    void signoutBtnClicked();

};

#endif // PICKUPVIEW_H
