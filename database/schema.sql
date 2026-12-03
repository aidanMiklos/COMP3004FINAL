-- DragonEndPOS database schema (SQLite)
--
-- One table per entity class in the Model subsystem. User subclasses use one
-- table per subclass: every user has a row in users, customers add a row in
-- customers, staff add a row in staff. The role column decides which class
-- is created when the row is loaded.
--
-- Dates are stored as text in the format YYYY-MM-DD:HH:MM. [D2 Database
-- Requirements]

PRAGMA foreign_keys = ON;

CREATE TABLE ingredients (
    id             INTEGER PRIMARY KEY,
    name           TEXT    NOT NULL UNIQUE,
    stock_quantity INTEGER NOT NULL DEFAULT 0
);

CREATE TABLE menu_items (
    id          INTEGER PRIMARY KEY,
    name        TEXT    NOT NULL UNIQUE,
    category    TEXT    NOT NULL,
    price_cents INTEGER NOT NULL CHECK (price_cents >= 0),
    available   INTEGER NOT NULL DEFAULT 1
);

-- The ingredients and quantity needed for one serving of each menu item.
CREATE TABLE menu_item_ingredients (
    menu_item_id  INTEGER NOT NULL REFERENCES menu_items(id),
    ingredient_id INTEGER NOT NULL REFERENCES ingredients(id),
    quantity      INTEGER NOT NULL CHECK (quantity > 0),
    PRIMARY KEY (menu_item_id, ingredient_id)
);

CREATE TABLE users (
    username TEXT PRIMARY KEY,
    name     TEXT NOT NULL,
    role     TEXT NOT NULL CHECK (role IN ('Customer', 'Kitchen Staff', 'Cashier',
                                           'Manager', 'System Administrator'))
);

CREATE TABLE customers (
    username       TEXT    PRIMARY KEY REFERENCES users(username),
    loyalty_number TEXT    NOT NULL UNIQUE,
    email          TEXT    NOT NULL,
    home_address   TEXT    NOT NULL,
    loyalty_points INTEGER NOT NULL DEFAULT 0 CHECK (loyalty_points >= 0),
    credit_cents   INTEGER NOT NULL DEFAULT 0 CHECK (credit_cents >= 0)
);

CREATE TABLE staff (
    username TEXT PRIMARY KEY REFERENCES users(username),
    staff_id TEXT NOT NULL UNIQUE
);

CREATE TABLE orders (
    order_id             INTEGER PRIMARY KEY,
    customer_username    TEXT    NOT NULL REFERENCES customers(username),
    order_type           TEXT    NOT NULL,
    status               TEXT    NOT NULL,
    placed_at            TEXT    NOT NULL,
    points_used          INTEGER NOT NULL DEFAULT 0,
    credit_used_cents    INTEGER NOT NULL DEFAULT 0,
    amount_charged_cents INTEGER NOT NULL DEFAULT 0,
    points_earned        INTEGER NOT NULL DEFAULT 0,
    picked_up_at         TEXT,
    cancelled_at         TEXT
);

-- unit_price_cents is the price when the order was placed, so later price
-- changes don't affect past orders.
CREATE TABLE order_items (
    order_id         INTEGER NOT NULL REFERENCES orders(order_id),
    line_number      INTEGER NOT NULL,
    menu_item_id     INTEGER NOT NULL REFERENCES menu_items(id),
    quantity         INTEGER NOT NULL CHECK (quantity > 0),
    unit_price_cents INTEGER NOT NULL CHECK (unit_price_cents >= 0),
    PRIMARY KEY (order_id, line_number)
);

-- The kitchen queue, oldest first.
CREATE TABLE order_queue (
    position INTEGER PRIMARY KEY,
    order_id INTEGER NOT NULL UNIQUE REFERENCES orders(order_id)
);

-- Completed orders waiting for the cashier, oldest first.
CREATE TABLE pickup_list (
    position INTEGER PRIMARY KEY,
    order_id INTEGER NOT NULL UNIQUE REFERENCES orders(order_id)
);
