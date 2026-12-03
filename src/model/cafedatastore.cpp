#include "cafedatastore.h"
#include "datastorage.h"
#include <QCoreApplication>

#include "sqlitestorage.h"

CafeDataStore&CafeDataStore::instance()
{
    static CafeDataStore store;
    return store;
}

CafeDataStore::CafeDataStore():
//    storage(new SQLiteStorage(databasePath()))
      storage(nullptr)
{
}

// The copy in the build directory, next to the program (Option A in the .pro).
QString CafeDataStore::databasePath(){
    return QCoreApplication::applicationDirPath() + "/dragonEndPOS.sqlite3";
}

CafeDataStore::~CafeDataStore(){
    delete storage;
}

User* CafeDataStore::findUser(const QString &nameOrUsername){
    return storage->findUser(nameOrUsername);
}

QList<MenuItem*> CafeDataStore::menuItems()const{
    return storage->menuItems();
}

const OrderQueue& CafeDataStore::orderQueue() const{
    return storage->orderQueue();
}

bool CafeDataStore::enqueueOrder(Order *order){
    return storage->enqueueOrder(order);
}

bool CafeDataStore::dequeueOrder(int orderId){
    return storage->dequeueOrder(orderId);
}

const PickupList& CafeDataStore::pickupList() const{
    return storage->pickupList();
}

bool CafeDataStore::addToPickupList(Order *order){
    return storage->addToPickupList(order);
}

bool CafeDataStore::removeFromPickupList(int orderId){
    return storage->removeFromPickupList(orderId);
}

Order* CafeDataStore::addOrder(std::unique_ptr<Order> order){
    return storage->addOrder(std::move(order));
}

int CafeDataStore::nextOrderId() const{
    return storage->nextOrderId();
}

bool CafeDataStore::saveOrder(const Order *order){
    return storage->saveOrder(order);
}

bool CafeDataStore::saveCustomer(const Customer *customer){
    return storage->saveCustomer(customer);
}

bool CafeDataStore::saveMenuItem(const MenuItem *item){
    return storage->saveMenuItem(item);
}
