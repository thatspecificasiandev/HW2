#include "mydatastore.h"
#include "util.h"

using namespace std;

MyDataStore::MyDataStore()
{
}

MyDataStore::~MyDataStore()
{
    for (vector<Product*>::iterator it = products_.begin(); it != products_.end(); ++it) {
        delete *it;
    }
    for (map<string, User*>::iterator it = users_.begin(); it != users_.end(); ++it) {
        delete it->second;
    }
}

void MyDataStore::addProduct(Product* p)
{
    products_.push_back(p);
    set<string> keys = p->keywords();
    for (set<string>::iterator it = keys.begin(); it != keys.end(); ++it) {
        keywordIndex_[*it].insert(p);
    }
}

void MyDataStore::addUser(User* u)
{
    users_.insert(make_pair(convToLower(u->getName()), u));
}

vector<Product*> MyDataStore::search(vector<string>& terms, int type)
{
    vector<Product*> results;
    if (terms.empty()) {
        return results;
    }

    if (type == 0) {
        set<Product*> resultSet;
        bool first = true;
        for (vector<string>::iterator it = terms.begin(); it != terms.end(); ++it) {
            map<string, set<Product*> >::iterator findIt = keywordIndex_.find(*it);
            if (findIt == keywordIndex_.end()) {
                return results;
            }
            if (first) {
                resultSet = findIt->second;
                first = false;
            } else {
                resultSet = setIntersection(resultSet, findIt->second);
            }
        }
        for (set<Product*>::iterator it = resultSet.begin(); it != resultSet.end(); ++it) {
            results.push_back(*it);
        }
    } else {
        set<Product*> resultSet;
        for (vector<string>::iterator it = terms.begin(); it != terms.end(); ++it) {
            map<string, set<Product*> >::iterator findIt = keywordIndex_.find(*it);
            if (findIt != keywordIndex_.end()) {
                resultSet = setUnion(resultSet, findIt->second);
            }
        }
        for (set<Product*>::iterator it = resultSet.begin(); it != resultSet.end(); ++it) {
            results.push_back(*it);
        }
    }
    return results;
}

void MyDataStore::dump(ostream& ofile)
{
    ofile << "<products>" << endl;
    for (vector<Product*>::iterator it = products_.begin(); it != products_.end(); ++it) {
        (*it)->dump(ofile);
    }
    ofile << "</products>" << endl;
    ofile << "<users>" << endl;
    for (map<string, User*>::iterator it = users_.begin(); it != users_.end(); ++it) {
        it->second->dump(ofile);
    }
    ofile << "</users>" << endl;
}

bool MyDataStore::userExists(const string& username) const
{
    return users_.find(convToLower(username)) != users_.end();
}

void MyDataStore::addToCart(const string& username, Product* p)
{
    string key = convToLower(username);
    carts_[key].push_back(p);
}

vector<Product*> MyDataStore::getCart(const string& username)
{
    string key = convToLower(username);
    return carts_[key];
}

void MyDataStore::buyCart(const string& username)
{
    string key = convToLower(username);
    User* user = users_[key];
    vector<Product*> remaining;
    vector<Product*>& cart = carts_[key];

    for (vector<Product*>::iterator it = cart.begin(); it != cart.end(); ++it) {
        Product* p = *it;
        if (p->getQty() > 0 && user->getBalance() >= p->getPrice()) {
            p->subtractQty(1);
            user->deductAmount(p->getPrice());
        } else {
            remaining.push_back(p);
        }
    }
    cart = remaining;
}
