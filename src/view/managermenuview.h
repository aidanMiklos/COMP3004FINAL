#ifndef MANAGERMENUVIEW_H
#define MANAGERMENUVIEW_H

#include <QWidget>
#include "viewtype.h"

QT_BEGIN_NAMESPACE
namespace Ui { class ManagerMenuView; }
QT_END_NAMESPACE

class ManagerController;

class ManagerMenuView : public QWidget
{
    Q_OBJECT

public:
    explicit ManagerMenuView(ManagerController *controller, QWidget *parent = nullptr);
    void visualUpdateUserType(const QString &userType);

signals:
    // Signal for MainWindow to request the view be swapped
    void requestViewChange(ViewType requestedView);

protected:
    void showEvent(QShowEvent *event) override;

private:
    ManagerController *controller;
    Ui::ManagerMenuView *ui;
    void displayMenu();

private slots:
    void dashboardBtnClicked();
    void signoutBtnClicked();
    void updatePriceBtnClicked(const QString &menuItemName);

};

#endif // MANAGERMENUVIEW_H
