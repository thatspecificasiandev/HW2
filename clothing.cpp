#include <sstream>
#include <iomanip>
#include "clothing.h"
#include "util.h"

using namespace std;

Clothing::Clothing(const std::string category, const std::string name, double price, int qty,
                   const std::string size, const std::string brand) :
    Product(category, name, price, qty),
    size_(size),
    brand_(brand)
{
}

Clothing::~Clothing()
{
}

set<string> Clothing::keywords() const
{
    set<string> keys = parseStringToWords(name_);
    set<string> brandWords = parseStringToWords(brand_);
    keys = setUnion(keys, brandWords);
    return keys;
}

string Clothing::displayString() const
{
    stringstream ss;
    ss << name_ << "         \n";
    ss << "Size: " << size_ << " Brand: " << brand_ << "\n";
    ss << fixed << setprecision(2) << price_ << " " << setw(2) << qty_ << " left.\n";
    return ss.str();
}

void Clothing::dump(ostream& os) const
{
    os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << endl;
    os << size_ << endl;
    os << brand_ << endl;
}
