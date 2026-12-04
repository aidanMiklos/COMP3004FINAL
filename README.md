# DragonEndPOS: Deliverable 2

COMP 3004 Fall 2026 
Team 57 
Aidan Miklos, Kishaan Gidda, Henri Linkletter, Yuxuan Han

Vertical prototype of the Dragon's End Café Point of Sales System, with all data stored in SQLite. Customers view the menu, place an online order, view their dashboard, update their personal information and cancel their current order. Kitchen staff view the order queue and complete orders. Cashiers view the orders ready for pickup and mark them as picked up. Managers view the menu items with their ingredients and change prices. Written in C++ with Qt Widgets, built with qmake, and organised as Model-View-Controller (Part 1 document: `team_57_D2.pdf`).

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

On the startup form, enter either the username or the ID number (loyalty number for customers, staff ID for staff). The system does not use passwords.

| Role | Name | Username | ID number |
|---|---|---|---|
| Customer | Samuel Tarley | starley | DE-10001 |
| Customer | Mira Reed | mreed | DE-10002 |
| Customer | David Seaworth | dseaworth | DE-10003 |
| Customer | Peter Payne | ppayne | DE-10004 |
| Customer | Leanne Mormont | lmormont | DE-10005 |
| Kitchen Staff | Timmy Tortoise | ttortoise | STF-001 |
| Kitchen Staff | Gerald Waters | gwaters | STF-002 |
| Cashier | Harold the Hare | hhare | STF-003 |
| Cashier | Rosie Hill | rhill | STF-004 |
| Manager | Walter Manderley | wmanderley | STF-005 |
| System Administrator | Ellis Luwin | eluwin | STF-006 |

## Not implemented or partly implemented

All required D2 features are implemented. The features the D2 outline excludes from this prototype (payment system, in-person orders, inventory deduction, administrator features, reports, accessibility compliance) are not included.

## Files

Each source file opens with a comment listing the spec requirements it covers, with the page (`D2` = `D2-Outline.pdf`) or section (`Overview` = the Project Overview) they come from. Most classes have a `.h` and a `.cpp`.

```
DragonEndPOS.pro              qmake project: Qt modules, include paths, every source file, database copy rule
dragonEndPOS.sqlite3          Default database (copied into the build directory on the first build)
database/schema.sql           Table definitions for dragonEndPOS.sqlite3
team_57_D2.pdf                Part 1: system decomposition diagram and explanation
src/main.cpp                  Creates the controllers and MainWindow, starts the app

src/view/                     View subsystem (Qt widgets)
  mainwindow                  The one window: page stack, role header, role menus, Log out
  loginview                   Startup form: enter a username or ID number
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
  sqlitestorage               D2 storage: loads every table into objects at launch, saves each change to SQLite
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
