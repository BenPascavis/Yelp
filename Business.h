#ifndef BUSINESS__H_
#define BUSINESS__H_
#include <string>


class Business{
    public:
    Business(); //default constructor
    Business(std::string& n, std::string& pc, double s, int rc, std::string& c, int p, std::string& ci); //constructor
    //getters
    std::string getName() const;
    std::string getPostalCode() const;
    std::string getCategories() const;
    double getStars() const;
    int getPrice() const;
    int getReviewCount() const;
    std::string getCity() const;
    //sorting operator
    bool operator<(const Business& a);

    private: //private member variables
    std::string name;
    std::string postalCode;
    std::string city;
    double stars;
    int price;
    int reviewCount;
    std::string categories;
};


#endif