#ifndef PICKUPVIEW_H
#define PICKUPVIEW_H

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

protected:
    void showEvent(QShowEvent *event) override;

private:
    Ui::PickupView *ui;

    void displayCompetedOrders();
};

#endif // PICKUPVIEW_H
