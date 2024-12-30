#include "Customer.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>

#include "Cart.h"
#include "Product.h"
#include "User.h"

Cart cart;

Customer::Customer(const std::string& username, const std::string& password)
    : User(username, password, false) {};

/**
 * @brief Displays the customer menu and handles user interactions.
 *
 * This function presents a menu to the customer with various options such as searching for products,
 * adding products to the cart, updating the cart, removing products from the cart, completing an order,
 * viewing order history, and viewing the cart. It continuously prompts the user for input until the user
 * chooses to exit.
 *
 * @param productsFile The file path to the products data file.
 * @param categoriesFile The file path to the categories data file.
 */
void Customer::DisplayMenu(const std::string& productsFile,
                           const std::string& categoriesFile) {
  while (true) {
    std::cout << "\n---Customer Menu---\n";
    std::cout << "1. Search for a product\n";
    std::cout << "2. Add product to cart\n";
    std::cout << "3. Update product from cart\n";
    std::cout << "4. Remove product from cart\n";
    std::cout << "5. Complete order\n";
    std::cout << "6. View order history\n";
    std::cout << "7. View cart\n";
    std::cout << "8. Exit\n";

    int choice;
    std::cout << "Enter your choice: ";
    std::cin >> choice;

    switch (choice) {
      case 1: {
        std::cout << "Product Search Options:\n";
        std::cout << "1. Search for a specific product (by title).\n";
        std::cout << "2. View the products of a specific category.\n";
        std::cout << "3. Search for a specific product (by title and category).\n";
        std::cout << "4. Show all the available products.\n";

        int searchChoice;
        std::cout << "Enter your choice: ";
        std::cin >> searchChoice;
        Product product;

        if (searchChoice == 1) {
          std::string title;
          std::cout << "Enter product title to search: ";
          std::cin.ignore();
          std::getline(std::cin, title);

          auto results = product.searchProducts(title, "", "", productsFile, categoriesFile);
          if (!results.empty()) {
            std::cout << "Found the following product(s):\n";
            for (const auto& p : results) {
              p.Print();
            }
          } else {
            std::cout << "No product found with title: " << title << "\n";
          }
        } else if (searchChoice == 2) {
          std::string category;
          std::cout << "Give one of the following categories: ";              
          const std::string filename = "files/categories.txt";                
          std::ifstream file(filename);                
          if (!file.is_open()) {                    
            std::cerr << "Error: Could not open file " << filename << std::endl;                    
              return;               
          }                
            std::string line;               
            std::vector<std::string> categories;
            while(getline(file, line)) {                    
                std::stringstream ss(line);                    
                getline(ss, category, '(');   
                category = trim(category);
                categories.push_back(category);
                cout << category << " ";               
            }
            cout << endl;
            std::cin.ignore();
            std::getline(std::cin, category);
            // Check if 'category' is not found in the 'categories' vector
            // std::find returns an iterator to the first element that matches 'category'
            // If no such element is found, it returns an iterator to the end of the vector
            if (std::find(categories.begin(), categories.end(), category) == categories.end()) {
                std::cerr << "\n\033[31mError: Invalid category.\n\033[0m" << std::endl;
                break;
            }

          auto results = product.searchProducts("", category, "", productsFile, categoriesFile);
          if (!results.empty()) {
            std::cout << "Products in category " << category << ":\n";
            for (const auto& p : results) {
              p.Print();
            }
          } else {
            std::cout << "No products found in category: " << category << "\n";
          }
        } else if (searchChoice == 3) {
          std::string title, category;
          std::cout << "Enter product title to search: ";
          std::cin.ignore();
          std::getline(std::cin, title);
          std::cout << "Enter category to search: ";
          std::getline(std::cin, category);

          auto results = product.searchProducts(title, category, "", productsFile, categoriesFile);
          if (!results.empty()) {
            std::cout << "Found the following product(s):\n";
            for (const auto& p : results) {
              p.Print();
            }
          } else {
            std::cout << "No product found with title: " << title << " in category: " << category
                      << "\n";
          }
        } else if (searchChoice == 4) {
          auto results = product.searchProducts("", "", "", productsFile, categoriesFile);
          if (!results.empty()) {
            std::cout << "All available products:\n";
            for (const auto& p : results) {
              p.Print();
            }
          } else {
            std::cout << "No products available.\n";
          }
        } else {
          if (std::cin.fail()) {
            std::cin.clear();  // Clear the error flags
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                            '\n');  // Ignore the invalid input
          }
          std::cout << "Invalid choice. Please try again.\n";
          continue;  // Go back to the search options
        }
        break;
      }
      case 2: {
        Product product;
        std::string title;
        int quantity;

        std::cout << "Enter product title to add to cart: ";
        std::cin.ignore();
        std::getline(std::cin, title);

        auto results = product.searchProducts(title, "", "", productsFile, categoriesFile);
        if (!results.empty()) {
          const auto& selectedProduct = results[0];  // Assuming one product matches
          std::cout << "Enter quantity: ";
          std::cin >> quantity;

          if (quantity > 0 && quantity <= selectedProduct.getRemain()) {
            addToCart(selectedProduct, quantity);
            std::cout << "Added " << quantity << " of " << title << " to your cart.\n";
          } else {
            std::cout << "Invalid quantity or insufficient stock.\n";
          }
        } else {
          std::cout << "No product found with title: " << title << "\n";
        }
        break;
      }

      case 3: {
        std::string title;
        int newQuantity;

        std::cout << "Enter product title to update: ";
        std::cin.ignore();
        std::getline(std::cin, title);

        std::cout << "Enter new quantity: ";
        std::cin >> newQuantity;

        if (newQuantity >= 0) {
          updateCart(title, newQuantity);
          std::cout << "Updated " << title << " to " << newQuantity << " in the cart.\n";
        } else {
          std::cout << "Invalid quantity. Quantity must be 0 or greater.\n";
        }
        break;
      }

      case 4: {
        std::string title;

        std::cout << "Enter product title to remove from cart: ";
        std::cin.ignore();
        std::getline(std::cin, title);

        removeFromCart(title);
        std::cout << "Removed " << title << " from your cart (if it existed).\n";
        break;
      }

      case 5: {
        std::vector<Product> productList;  // Define productList
        checkout(productsFile);            // Pass both arguments
        std::cout << "Order completed and added to your order history.\n";
        break;
      }

      case 6: {
        viewOrderHistory();
        break;
      }

      case 7: {
        printCart();  // Prints all items in the cart along with total cost
        break;
      }

      case 8:
        std::cout << "Goodbye!" << std::endl;
        return;

      default:
        if (std::cin.fail()) {
          std::cin.clear();  // Clear the error flags
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                          '\n');  // Ignore the invalid input
        }
        std::cout << "Invalid choice. Try again." << std::endl;
        break;
    }
  }
}
/**
 * @brief Adds a specified quantity of a product to the customer's cart.
 * 
 * If the requested quantity exceeds the available stock, the maximum available quantity is added to the cart.
 * 
 * @param product The product to be added to the cart.
 * @param quantity The quantity of the product to be added to the cart.
 */
void Customer::addToCart(const Product& product, int quantity) {
  if (product.getRemain() < quantity) {
    std::cout << "Only " << product.getRemain() << " units available. Adding all to cart.\n";
    quantity = product.getRemain();
  }
  cart.addItem(product, quantity);
}

void Customer::updateCart(const std::string& productTitle, int newQuantity) {
  cart.updateItemQuantity(productTitle, newQuantity);
}

void Customer::removeFromCart(const std::string& productTitle) { cart.removeItem(productTitle); }

void Customer::printCart() const { cart.printCart(); }

/**
 * @brief Handles the checkout process for a customer.
 *
 * This function performs the following steps:
 * 1. Checks if the cart is empty and returns if it is.
 * 2. Creates an order history file path based on the customer's username.
 * 3. Writes the cart details to the order history file, including the total cost.
 * 4. Updates the product stock in memory based on the items in the cart.
 * 5. Saves the updated product stock to the specified products file.
 * 6. Clears the cart after checkout.
 * 7. Prints a confirmation message with the total cost and file paths.
 *
 * @param productList A reference to a vector of Product objects representing the available
 * products.
 * @param productsFile A string representing the file path to save the updated product stock.
 */
void Customer::checkout(const std::string& productsFile) {
  if (cart.isEmpty()) {
    std::cout << "Your cart is empty. Cannot complete the order.\n";
    return;
  }

  // Create the order history file path
  std::string historyFilename = "files/order_history/" + getUsername() + "_history.txt";
  std::ofstream historyFile(historyFilename, std::ios::app);  // Open in append mode
  if (!historyFile.is_open()) {
    std::cerr << "Error: Could not open file " << historyFilename << " for writing.\n";
    return;
  }

  // Variables for order details
  // static int cartCount = 1; // Incremental cart count
  std::string userDataFilename = "files/users_data/" + getUsername() + "_data.txt";
  std::fstream userDataFile;
  int cartCount = 0;
  if (!std::filesystem::exists(userDataFilename)) {
    userDataFile.open(userDataFilename, std::ios::out);  // Open in write mode to create the file
    userDataFile << "CartCount:1\n";
    cartCount = 1;
  } else {
    userDataFile.open(userDataFilename, std::ios::in | std::ios::out);  // Open in read/write mode
    std::string line;
    std::getline(userDataFile, line, ':');
    int pos = userDataFile.tellg();  // Get the current position of the file pointer
    std::getline(userDataFile, line);
    cartCount = std::stoi(trim(line));
    userDataFile.seekp(pos, std::ios::beg);  // Move the file pointer right after ':'
    cartCount += 1;
    userDataFile << cartCount;
  }
  double totalCost = 0.0;

  // Write cart details to order history file
  historyFile << "---CART " << cartCount << " START---\n";
  for (const auto& [title, item] : cart.getItems()) {
    Product& product = const_cast<Product&>(item.first);
    int quantity = item.second;

    // Write to order history
    historyFile << quantity << " " << title << "\n";

    // Update total cost
    totalCost += quantity * product.getPrice();

    // Update product stock in memory
    // use edit with 5 instead of reduceStock
    // for (auto& p : productList) {
    //     if (p.getTitle() == title) {
    //         p.reduceStock(quantity);
    //     }
    // }
    product.reduceStock(title, (product.getRemain() - quantity), productsFile);
  }
  historyFile << "---CART " << cartCount << " END---\n";
  historyFile << "Total Cost: " << totalCost << "\n";
  // Cartcount++; // Increment cart count for next order

  historyFile.close();
  userDataFile.close();
  // Clear the cart after checkout
  cart.clear();

  // Print confirmation message
  std::cout << "Order completed. Total cost: " << totalCost << "\n";
  std::cout << "Order history saved to " << historyFilename << "\n";
  std::cout << "Product stock updated in " << productsFile << "\n";
}

/**
 * @brief Saves the order history to a file.
 *
 * This function appends the provided order details and total cost to a file
 * named "<username>_history.txt" located in the "files/order_history/" directory.
 * Each order is marked with a CART number which increments with each call.
 *
 * @param orderDetails A string containing the details of the order.
 * @param totalCost The total cost of the order.
 */
void Customer::saveOrderHistory(const std::string& orderDetails, double totalCost) {
  std::string filename = "files/order_history/" + getUsername() + "_history.txt";
  std::ofstream file(filename, std::ios::app);  // Open file in append mode

  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << " for writing.\n";
    return;
  }

  static int cartCount = 1;  // To keep track of CART numbers for this user
  file << "---CART " << cartCount++ << " START---\n";
  file << orderDetails;
  file << "---CART " << cartCount - 1 << " END---\n";
  file << "Total Cost: " << std::fixed << std::setprecision(2) << totalCost << " €\n";
  file.close();

  std::cout << "Order history saved to " << filename << "\n";
}

/**
 * @brief Displays the order history of the customer.
 * 
 * This function reads the order history from a file named 
 * "files/order_history/<username>_history.txt" and prints it to the console.
 * If the file does not exist, it prints a message indicating that no order 
 * history was found for the customer.
 * 
 * @param None
 * @return void
 */
void Customer::viewOrderHistory() const {
  std::string filename = "files/order_history/" + getUsername() + "_history.txt";
  std::ifstream file(filename);

  if (!file.is_open()) {
    std::cout << "No order history found for " << getUsername() << ".\n";
    return;
  }

  std::cout << "---Order History---\n";
  std::string line;
  while (std::getline(file, line)) {
    std::cout << line << "\n";
  }
  file.close();
}