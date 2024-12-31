#ifndef PRODUCT_H
#define PRODUCT_H
#include <fstream>
#include <iostream>
#include <locale>
#include <map>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

/**
 * @class Product
 * @brief Represents a product with various attributes such as title, description, category, subcategory, price, unit, and remaining quantity.
 *
 * The Product class provides methods to access and manipulate product information.
 */

/**
 * @brief Default constructor that initializes price to 0.0 and remain to 0.
 */
 
/**
 * @brief Parameterized constructor to initialize a Product with given attributes.
 * @param title The title of the product.
 * @param description The description of the product.
 * @param category The category of the product.
 * @param subcategory The subcategory of the product.
 * @param price The price of the product.
 * @param unit The unit of the product.
 * @param remain The remaining quantity of the product.
 */

/**
 * @brief Prints the product details to the standard output.
 */

/**
 * @brief Gets the title of the product.
 * @return The title of the product.
 */

/**
 * @brief Gets the description of the product.
 * @return The description of the product.
 */

/**
 * @brief Gets the category of the product.
 * @return The category of the product.
 */

/**
 * @brief Gets the subcategory of the product.
 * @return The subcategory of the product.
 */

/**
 * @brief Gets the price of the product.
 * @return The price of the product.
 */

/**
 * @brief Gets the unit of the product.
 * @return The unit of the product.
 */

/**
 * @brief Gets the remaining quantity of the product.
 * @return The remaining quantity of the product.
 */

/**
 * @brief Trims leading and trailing spaces from a string.
 * @param str The string to be trimmed.
 * @return The trimmed string.
 */

/**
 * @brief Searches for products based on title, category, and subcategory.
 * @param searchTitle The title to search for (optional).
 * @param searchCategory The category to search for (optional).
 * @param searchSubcategory The subcategory to search for (optional).
 * @param filename The filename containing product data (default is "files/products.txt").
 * @return A vector of products matching the search criteria.
 */

/**
 * @brief Checks if the given category and subcategory are valid.
 * @param searchCategory The category to validate.
 * @param searchSubcategory The subcategory to validate.
 * @param filename The filename containing category data.
 * @return An integer indicating the validity of the category and subcategory.
 */
class Product {
 private:
  string title;
  string description;
  string category;
  string subcategory;
  double price;
  string unit;
  int remain;

 public:
  Product() : price(0.0), remain(0) {}
  Product(const string& title, const string& description, const string& category,
          const string& subcategory, const double& price, const string& unit, const int& remain)
      : title(title),
        description(description),
        category(category),
        subcategory(subcategory),
        price(price),
        unit(unit),
        remain(remain) {}

  void Print() const {
    std::cout << "----- " << title << " -----\n"
              << "Description: " << description << "\n"
              << "Category: " << category << "\n"
              << "Subcategory: " << subcategory << "\n"
              << "Price per unit: " << price << " \u20AC\n"  // Unicode for €
              << "Total units available: " << remain << "\n";
  }
  void setDiscount(double discountedPrice) { price = discountedPrice; }
  string getTitle() const { return title; }
  string getDescription() const { return description; }
  string getCategory() const { return category; }
  string getSubCategory() const { return subcategory; }
  double getPrice() const { return price; }
  string getUnit() const { return unit; }
  int getRemain() const { return remain; }
  void reduceStock(const std::string& productTitle, const int& newValue, const std::string& filename);

    vector<Product> searchProducts(const string& searchTitle = "", const string& searchCategory = "",
                                 const string& searchSubcategory = "",
                                 const string& Productsfile = "files/products.txt",
                                 const string& Categoriesfile = "files/categories.txt") const;

  int isCategoryValid(const string& searchCategory, const string& searchSubcategory,
                      const string& filename) const;
  vector<string> printSubcategories(const string& searchCategory, const string& filename) const;
};

static inline std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(' ');
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(' ');
    return str.substr(first, last - first + 1);
  }
#endif  // PRODUCT_H