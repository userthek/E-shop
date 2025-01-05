#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "User.h"
#include <iostream>
#include <vector>
#include "Product.h"

/**
 * @class Customer
 * @brief Represents a customer who can interact with the system.
 * 
 * The Customer class inherits from the User class and provides functionalities
 * for managing a customer's order history, cart operations, and checkout process and other functionalities implemented inside DispayMenu function.
 */
class Customer : public User {
 private:
  std::vector<std::string> orderHistory;

 public:
  Customer(const std::string& username, const std::string& password);
  int DisplayMenu(const std::string& productsFile,
                   const std::string& categoriesFile, const std::string& usersFile);
  void addToCart(const Product& product, int quantity);
  void updateCart(const std::string& productTitle, int newQuantity);
  void removeFromCart(const std::string& productTitle);
  void printCart() const;
  void checkout(const std::string& productsFile);
  void saveOrderHistory(const std::string& orderDetails, double totalCost);
  void viewOrderHistory() const;
  bool deservesDiscount(const string& productCategory, int productQuantity);
  int countProductInHistory(const std::string& productTitle, const std::string& historyFilename) const;
  std::string getFavoriteProduct() const;
  bool isFaithful() const;
  void applyFaithfulDiscount(Product& product);
};

#endif  // CUSTOMER_H