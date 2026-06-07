#include <sstream>
#include <iomanip>
#include "movie.h"
#include "util.h"

using namespace std;

Movie::Movie(const std::string category, const std::string name, double price, int qty,
             const std::string genre, const std::string rating) :
    Product(category, name, price, qty),
    genre_(genre),
    rating_(rating)
{
}

Movie::~Movie()
{
}

set<string> Movie::keywords() const
{
    set<string> keys = parseStringToWords(name_);
    keys.insert(convToLower(genre_));
    return keys;
}

string Movie::displayString() const
{
    stringstream ss;
    ss << name_ << "         \n";
    ss << "Genre: " << genre_ << " Rating: " << rating_ << "\n";
    ss << fixed << setprecision(2) << price_ << " " << setw(2) << qty_ << " left.\n";
    return ss.str();
}

void Movie::dump(ostream& os) const
{
    os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << endl;
    os << genre_ << endl;
    os << rating_ << endl;
}
