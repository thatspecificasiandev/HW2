#include <sstream>
#include <iomanip>
#include "book.h"
#include "util.h"

using namespace std;

Book::Book(const std::string category, const std::string name, double price, int qty,
           const std::string isbn, const std::string author) :
    Product(category, name, price, qty),
    isbn_(isbn),
    author_(author)
{
}

Book::~Book()
{
}

set<string> Book::keywords() const
{
    set<string> keys = parseStringToWords(name_);
    set<string> authorWords = parseStringToWords(author_);
    keys = setUnion(keys, authorWords);
    keys.insert(convToLower(isbn_));
    return keys;
}

string Book::displayString() const
{
    stringstream ss;
    ss << name_ << "         \n";
    ss << "Author: " << author_ << " ISBN: " << isbn_ << "\n";
    ss << fixed << setprecision(2) << price_ << " " << setw(2) << qty_ << " left.\n";
    return ss.str();
}

void Book::dump(ostream& os) const
{
    os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << endl;
    os << isbn_ << endl;
    os << author_ << endl;
}
