#ifndef CART_H
#define CART_H

#include <iomanip>
#include <iostream>
#include <map>
#include <string>

#include "Product.h"

class Cart {
private:
    std::map<std::string, std::pair<Product, int>> items; // Map of product title to product and quantity

public:
    void addItem(const Product& product, int quantity);
    void removeItem(const std::string& productTitle);
    void updateItemQuantity(const std::string& productTitle, int newQuantity);
    void printCart() const;
    // double checkout();
    const std::map<std::string, std::pair<Product, int>>& getItems() const;
    bool isEmpty() const { return items.empty(); } // Check if the cart is empty
    void clear() { items.clear(); } // Clear the cart
};


#endif  // CART_H
