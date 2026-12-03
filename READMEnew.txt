# DragonEndPOS: Deliverable 2

COMP 3004 Fall 2026 
Team 57 
Aidan Miklos, Kishaan Gidda, Henri Linkletter, Yuxuan Han

SQLite version of the Dragon's End Café Point of Sales System. Customers view the menu, place an online order and view their dashboard, also being able to update their personal information, or cancel their current order. Kitchen staff view the order queue and complete orders. Cashier staff view the completed orders, and can mark them as picked up. Finally, managers can view the menu, and adjust prices of the items. Written in C++ with Qt Widgets, built with qmake, and organised as Model-View-Controller (docs/D2-system-decomposition.pdf).

## Setup, build and launch

Requires the course VM (Ubuntu) with Qt Creator 6.0.2 and the Qt version it ships with. No other libraries.

**Qt Creator**

1. Extract `team_57_D2.zip`.
2. Open `DragonEndPOS.pro` in Qt Creator (File > Open File or Project).
3. Keep the default kit and click **Configure Project**.
4. Build (Ctrl+B), then Run (Ctrl+R).

**Terminal**

```bash
mkdir build && cd build
qmake ../DragonEndPOS.pro
make
./DragonEndPOS
```

## Database

Database setup: **Option A**. `dragonEndPOS.sqlite3` next to `DragonEndPOS.pro` holds the default data with all tables created and populated. The first build copies it into the build directory automatically, and the program reads and saves data in that copy. No manual steps are needed.

- Data is kept between runs. Later builds don't overwrite the copy.
- To reset to the default data, delete `dragonEndPOS.sqlite3` from the build directory and build again.
- The table definitions are in `database/schema.sql`.

## Test users

| Role | Name | Username |
|---|---|---|
| Customer | Samuel Tarley | starley |
| Customer | Mira Reed | mreed |
| Customer | David Seaworth | dseaworth |
| Customer | Peter Payne | ppayne |
| Customer | Leanne Mormont | lmormont |
| Kitchen Staff | Timmy Tortoise | ttortoise |
| Kitchen Staff | Gerald Waters | gwaters |
| Cashier | Harold the Hare | hhare |
| Cashier | Rosie Hill | rhill |
| Manager | Walter Manderley | wmanderley |
| System Administrator | Ellis Luwin | eluwin |

## Not implemented or partly implemented

Everything has been fully implemented

## Files

Each source file opens with a comment listing the spec requirements it covers, with the page (`D2` = `D2-Outline.pdf`) or section (`Overview` = the Project Overview) they come from. Most classes have a `.h` and a `.cpp`.

```
DragonEndPOS.pro              qmake project: Qt modules, include paths, every source file
src/main.cpp                  Creates the controllers and MainWindow, starts the app

src/view/                     View subsystem (Qt widgets)
  mainwindow                  The one window: page stack, role header, role menus, Log out
  loginview                   Startup form: enter a name or username
  menuview                    Menu grouped by category (also embedded in makeorderview)
  makeorderview               Pick items, apply points/credit, price breakdown, submit
  dashboardview               Customer account details, current order, last 5 orders, request order cancellation, request information update
  orderqueueview              Kitchen queue: number, customer, date/time, oldest first
  orderdetailsview            Dialog: items with ingredients, Mark Completed
  pickupview                  Completed orders view: order number, customer, items purchased, date/time. Mark orders as picked up
  managermenuview             Menu grouped by category, adjust price of given menu item

src/controller/               Controller subsystem
  accountcontroller           Identify the user, remember who is logged in, log out
  menucontroller              Menu items grouped by category
  ordercontroller             Draft order, price breakdown, one-order rule, submit
  kitchencontroller           Queue, order details, complete an order
  dashboardcontroller         Data for the customer dashboard
  cashiercontroller           Identify completed orders, mark orders as picked up
  managercontroller           Menu grouped by category, adjust price of given menu item

src/model/                    Model subsystem
  cafedatastore               Singleton facade: the only Model class controllers use
  datastorage                 Abstract storage interface (Bridge), header only
  sqlitestorage               D2 storage: retrieves objects from storage at launch via SqLite
  user, staff                 Abstract bases for all users and for staff
  customer                    Customer account, current order, order history
  kitchenstaff, cashier,
  manager,
  systemadministrator         Staff roles
  menuitem                    Menu item and its recipe lines
  recipeingredient            One recipe line: ingredient and quantity
  ingredient                  An ingredient, shared between recipes
  order                       An order; holds the pricing and loyalty rules
  orderitem                   One order line: menu item and quantity
  orderqueue                  Kitchen queue of paid orders, oldest first
  pickuplist                  Cashier queue of completed orders, oldest first

```
