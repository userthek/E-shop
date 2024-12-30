#include "Cart.h"
#include "Product.h"


/**
 * @brief Adds a specified quantity of a product to the cart.
 *
 * If the product already exists in the cart, the quantity is increased by the specified amount.
 * Otherwise, the product is added to the cart with the specified quantity.
 *
 * @param product The product to be added to the cart.
 * @param quantity The quantity of the product to be added.
 */
void Cart::addItem(const Product& product, int quantity) {
    if (items.find(product.getTitle()) != items.end()) {
        items[product.getTitle()].second += quantity;
    } else {
        items[product.getTitle()] = {product, quantity};
    }
    std::cout << "Added " << quantity << " of " << product.getTitle() << " to the cart.\n";
}

void Cart::removeItem(const std::string& productTitle) {
    if (items.erase(productTitle)) {
        std::cout << "Removed " << productTitle << " from the cart.\n";
    } else {
        std::cout << "Product not found in the cart.\n";
    }
}

/**
 * @brief Updates the quantity of a specified item in the cart.
 * 
 * This function searches for the item with the given product title in the cart.
 * If the item is found, it updates its quantity to the specified new quantity.
 * If the new quantity is less than or equal to zero, the item is removed from the cart.
 * If the item is not found, a message is printed indicating that the product is not in the cart.
 * 
 * @param productTitle The title of the product to update.
 * @param newQuantity The new quantity to set for the product.
 */
void Cart::updateItemQuantity(const std::string& productTitle, int newQuantity) {
    auto it = items.find(productTitle);
    if (it != items.end()) {
        if (newQuantity <= 0) {
            items.erase(it);
            std::cout << "Removed " << productTitle << " from the cart (quantity set to 0).\n";
        } else {
            it->second.second = newQuantity;
            std::cout << "Updated " << productTitle << " quantity to " << newQuantity << ".\n";
        }
    } else {
        std::cout << "Product not found in the cart.\n";
    }
}

/**
 * @brief Prints the contents of the cart and the total cost.
 * 
 * This function iterates through all items in the cart, printing the quantity and title of each item.
 * It also calculates the total cost of all items in the cart and prints it at the end.
 * 
 * @note The output is formatted with a fixed-point notation and two decimal places for the total cost.
 */
void Cart::printCart() const {
    double totalCost = 0.0;
    std::cout << "---CART START---\n";
    for (const auto& [title, item] : items) {
        const Product& product = item.first;
        int quantity = item.second;
        std::cout << quantity << " " << title << "\n";
        totalCost += product.getPrice() * quantity;
    }
    std::cout << "---CART END---\n";
    std::cout << "Total Cost: " << std::fixed << std::setprecision(2) << totalCost << " €\n";
}

const std::map<std::string, std::pair<Product, int>>& Cart::getItems() const {
    return items;
}

