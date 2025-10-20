#include "Business.h"

Business::Business(std::string& n, std::string& pc, double s, int rc, std::string& c, int p, std::string& ci){ //constructor
    name = n;
    postalCode = pc;
    stars = s;
    reviewCount = rc;
    categories = c;
    price = p;
    city = ci;
}

//getters
std::string Business::getName() const{
    return name;
}
std::string Business::getPostalCode() const{
    return postalCode;
}
std::string Business::getCategories() const{
    return categories;
}
double Business::getStars() const{
    return stars;
}
int Business::getPrice() const{
    return price;
}
int Business::getReviewCount() const{
    return reviewCount;
}
std::string Business::getCity() const{
    return city;
}
//sorting overload
bool Business::operator<(const Business& a){
    return (stars > a.getStars()); //checks if the rating is higher on one object compared to another
}
