#ifndef MYDATASTORE_H
#define MYDATASTORE_H

#include "datastore.h"
#include <map>
#include <vector>
#include <string>

class MyDataStore : public DataStore {
public:
    MyDataStore();
    virtual ~MyDataStore();

    virtual void addProduct(Product* p);
    virtual void addUser(User* u);
    virtual std::vector<Product*> search(std::vector<std::string>& terms, int type);
    virtual void dump(std::ostream& ofile);

    bool userExists(const std::string& username) const;
    void addToCart(const std::string& username, Product* p);
    std::vector<Product*> getCart(const std::string& username);
    void buyCart(const std::string& username);

private:
    std::vector<Product*> products_;
    std::map<std::string, User*> users_;
    std::map<std::string, std::set<Product*> > keywordIndex_;
    std::map<std::string, std::vector<Product*> > carts_;
};

#endif
