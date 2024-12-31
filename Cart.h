#ifndef CART_H
#define CART_H

#include <iomanip>
#include <iostream>
#include <map>
#include <string>

#include "Product.h"

/**
 * @class Cart
 * @brief A class to manage a shopping cart containing products and their quantities.
 * 
 * The Cart class provides functionalities to add, remove, update, and print items in the cart.
 * It also allows checking if the cart is empty and clearing all items from the cart.
 */
void clear();
class Cart {
private:
    std::map<std::string, std::pair<Product, int>> items; // Map of product title to product and quantity

public:
    void addItem(const Product& product, int quantity);
    void removeItem(const std::string& productTitle);
    void updateItemQuantity(const std::string& productTitle, int newQuantity);
    void printCart() const;
    const std::map<std::string, std::pair<Product, int>>& getItems() const;
    bool isEmpty() const { return items.empty(); }
    void clear() { items.clear(); } 
};


#endif  // CART_H