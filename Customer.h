#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "User.h"
#include <iostream>
#include <vector>
#include "Product.h"

class Customer : public User {
 private:
  std::vector<std::string> orderHistory;

 public:
  Customer(const std::string& username, const std::string& password);

  void DisplayMenu(const std::string& productsFile,
                   const std::string& categoriesFile);
  // two options of changing our cart: one adding method(update cart) and one removing
  // method(removeFromCart)
  void addToCart(const Product& product, int quantity);
  void updateCart(const std::string& productTitle, int newQuantity);
  void removeFromCart(const std::string& productTitle);
  void printCart() const;
  void checkout(const std::string& productsFile);
  void saveOrderHistory(const std::string& orderDetails, double totalCost);
  void viewOrderHistory() const;

};

#endif  // CUSTOMER_H