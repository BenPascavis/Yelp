#include <iostream>
#include <fstream>
#include <list>
#include <string>
#include <algorithm>
#include "Business.h"

//provided functions lines 6-84
std::string getName(std::string& line){
    int start = 0;
    // starting from the position start, and search the string variable line,
    // to find the first name string.
    int key_start = line.find("name", start);
    int value_start = key_start + 7;
    // remember to use escape.
    int value_end = line.find("\"", value_start);
    int len = value_end - value_start;
    // go from start to end, but exclude the character at end.
    // when we use the substr(start, length) function on a std::string,
    // the substring includes the character at the start position,
    // and the length of the substring is length.
    // It does not include the character at the position start + length.
    std::string name = line.substr(value_start, len);
    return name;
}

std::string getCategories(std::string& line){
    int start = 0;
    // starting from the position start, and search the string variable line,
    // to find the first categories string.
    int key_start = line.find("categories", start);
    int value_start = key_start + 13;
    // remember to use escape.
    int value_end = line.find("\"", value_start);
    int len = value_end - value_start;
    // go from start to end, but exclude the character at end.
    // when we use the substr(start, length) function on a std::string,
    // the substring includes the character at the start position,
    // and the length of the substring is length.
    // It does not include the character at the position start + length.
    std::string categories = line.substr(value_start, len);
    return categories;
}

double getRating(std::string& line){
    int start = 0;
    // starting from the position start, and search the string variable line,
    // to find the first stars string.
    int key_start = line.find("stars", start);
    int value_start = key_start + 7;
    // remember to use escape.
    int value_end = line.find("\"", value_start);
    // -1 here because this is not a string.
    int len = value_end - value_start - 1;
    // go from start to end, but exclude the character at end.
    // when we use the substr(start, length) function on a std::string,
    // the substring includes the character at the start position,
    // and the length of the substring is length.
    // It does not include the character at the position start + length.
    // convert this string to a double
    double stars = stod(line.substr(value_start, len));
    return stars;
}

int getPrice(std::string& line){
    int start = 0;
    // starting from the position start, and search the string variable line,
    // to find the first RestaurantsPriceRange2 string.
    int key_start = line.find("RestaurantsPriceRange2", start);
    // if not found, return now
    if(key_start == std::string::npos){
            return -1;
    }
    int value_start = key_start + 25;
    // remember to use escape.
    int value_end = line.find("\"", value_start);
    if (value_end == std::string::npos) {
        return -1;
    }
    // -1 here because this is not a string.
    int len = value_end - value_start;
    // go from start to end, but exclude the character at end.
    // when we use the substr(start, length) function on a std::string,
    // the substring includes the character at the start position,
    // and the length of the substring is length.
    // It does not include the character at the position start + length.
    // convert this string to an integer
    std::string priceString = line.substr(value_start, len);
    try {
        return std::stoi(priceString);  // Convert to integer safely
    } catch (const std::exception& e) {
        return -1;  // Return -1 if stoi fails 
    }
    int price = stoi(priceString);
    return price;
}
 

int main(int argc, char* argv[]){
    //assigns input argumnets to variables
    std::string input = argv[1];
    std::string output = argv[2];
    std::string zipcode = argv[3];
    std::list<Business> businessList; //list of business objects
    std::ifstream inputFile(input); //opens input stream
    std::ofstream outputFile(output); //opens output stream
    //helper variables
    std::string line;
    int data;
    int temp;
    std::list<std::string> categoriesInput; //list of input categories
    for(int i = 4; i < argc; i++){ //loops through input categories and assigns them to the list
        categoriesInput.push_back(argv[i]);
    }
	while(getline(inputFile, line)){ //loop to iterate through the entire input file
        std::string name = getName(line);
        std::string categories = getCategories(line);
        double rating = getRating(line);
        int price = getPrice(line);
        data = line.find("postal_code")+14;
        std::string postalCode = line.substr(data,5);
        data = line.find("review_count");
        if(data == std::string::npos){ //error checking
            std::cerr << "error" << std::endl;
        }
        data+= 14;
        temp = line.find("is_open");
        if(temp == std::string::npos){ //error checking
            std::cerr << "error" << std::endl;
        }
        temp-=2;
        int reviewCount = std::stoi(line.substr(data,temp-data));
        data = line.find("city", 0)+7;
        temp = line.find("state", 0)-3;
        std::string city = line.substr(data, temp - data);
        Business b1(name, postalCode, rating, reviewCount, categories, price, city); //creates new business variable
        businessList.push_back(b1); //assign business object to list
	}
    std::list<Business>::iterator itr = businessList.begin();
    std::list<Business> match; //list to handle business objects that match the arguments
    std::list<std::string>::iterator categoriesitr;
    bool check = false; //helper variable
    for(; itr != businessList.end(); itr++){ //loops through the business list
        if((*itr).getPostalCode() == zipcode){ //checks if the current business object matches the provided zipcode
            bool check2 = true; //helper variable to prevent double assignments
            for(categoriesitr = categoriesInput.begin(); categoriesitr != categoriesInput.end(); categoriesitr++){ //loop to iterate through input categories
                if(((*itr).getCategories().find(*categoriesitr) != std::string::npos) && (check2)){ //checks if the input category is in the business objects categories and if the object has already been assigned
                    match.push_back(*itr); //adds object to match list
                    check = true; //update helper variables
                    check2 = false; //update helper variables
                }
            }
        }
    }
    match.sort(); //sort the match list
    int count = 1; //counter numbering output
    if(check){ //checks if the match list contains anything
        outputFile << "=====================\n";
        for(itr = match.begin(); itr != match.end(); itr++){ //loops through each element in the match list
            // the following is all formatting for the specified output
            outputFile << count << ". " << (*itr).getName() << "\n"; 
            count++;
            for(int i = 0; i < (int)(*itr).getStars(); i++){
                outputFile << "\u2605";
            }
            int temporary = (int)(*itr).getStars();
            double t2 = temporary;
            if((*itr).getStars() != t2){ 
                outputFile << "\u00BD ";
            } else{
                outputFile << " ";
            }
            outputFile << (*itr).getStars() << " (" << (*itr).getReviewCount() << " reviews)\n" << (*itr).getCity() << " ";
            for(int i = 0; i < (*itr).getPrice(); i++){
                outputFile << "$";
            }
            outputFile << "\n" << (*itr).getCategories() << "\n=====================" << std::endl;
        }
    } else{ //if the match list is empty prints the following
        outputFile << "Sorry, we couldn't find any results" << std::endl;
    }
}