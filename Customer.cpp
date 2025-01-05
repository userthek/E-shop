#include "Customer.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <random>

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
 * viewing order history, viewing the cart, exiting, or logging out. It continuously prompts the user
 * for their choice and performs the corresponding action until the user chooses to exit or log out.
 *
 * The function handles the following cases:
 * 1. Search for a product: Allows the user to search for products by title, category, or both, or view all available products.
 * 2. Add product to cart: Prompts the user to enter a product title and quantity to add to the cart.
 * 3. Update product from cart: Prompts the user to enter a product title and new quantity to update the cart.
 * 4. Remove product from cart: Prompts the user to enter a product title to remove from the cart.
 * 5. Complete order: Completes the order by checking out the items in the cart.
 * 6. View order history: Displays the user's order history.
 * 7. View cart: Displays the current items in the cart along with the total cost.
 * 8. Exit: Exits the menu.
 * 9. Logout: Logs the user out.
 *
 * @param productsFile The file path to the products data file.
 * @param categoriesFile The file path to the categories data file.
 * @param usersFile The file path to the users data file.
 * @return int Returns 0 if the user chooses to exit, and 1 if the user chooses to log out.
 */
int Customer::DisplayMenu(const std::string& productsFile,
                           const std::string& categoriesFile, const std::string& usersFile) {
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
    std::cout << "9. Logout\n";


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
              return 0;               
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
          int remain = selectedProduct.getRemain();
          if (quantity > 0 && quantity <= remain) {
            
            addToCart(selectedProduct, quantity);
            std::cout << "Added " << quantity << " of " << title << " to your cart.\n";
          } else if (quantity > remain) {
            addToCart(selectedProduct, remain);
            std::cout << "Only " << remain << " units available. Adding all to cart.\n";
          }
        } else {
          std::cout << "No product found with title: " << title << "\n";
        }
        if (std::cin.fail()) {
            std::cin.clear();  // Clear the error flags
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                            '\n');  // Ignore the invalid input
          std::cout << "Invalid choice. Please try again.\n";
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
        } else {
          std::cout << "Invalid quantity. Quantity must be 0 or greater.\n";
        }
        if (std::cin.fail()) {
            std::cin.clear();  // Clear the error flags
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                            '\n');  // Ignore the invalid input
          std::cout << "Invalid choice. Please try again.\n";
        }
        break;
      }

      case 4: {
        std::string title;

        std::cout << "Enter product title to remove from cart: ";
        std::cin.ignore();
        std::getline(std::cin, title);

        removeFromCart(title);
        break;
      }

      case 5: {
        std::vector<Product> productList;  // Define productList
        checkout(productsFile);            // Pass both arguments
        break;
      }

      case 6: {
        viewOrderHistory();
        break;
      }

      case 7: 
        printCart();  // Prints all items in the cart along with total cost
        break;
      

      case 8:
        std::cout << "Goodbye!" << std::endl;
        return 0;
      case 9:
        std::cout << "Logged out successfully." << std::endl;
        return 1;
      default:
        if (std::cin.fail()) {
          std::cin.clear();  // Clear the error flags
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                          '\n');  // Ignore the invalid input
        std::cout << "Invalid choice. Try again." << std::endl;
        }
        break;
    }
  }
  return 0;
}

/**
 * @brief Adds a product to the customer's cart with the specified quantity.
 * 
 * If the requested quantity exceeds the available stock, only the available units are added to the cart.
 * If a discount file exists for the user and the product category matches the discount category,
 * a 30% discount is applied to the product price before adding it to the cart.
 * The discount file is then removed after applying the discount.
 * 
 * @param product The product to be added to the cart.
 * @param quantity The quantity of the product to be added to the cart.
 */
void Customer::addToCart(const Product& product, int quantity) {
  if (product.getRemain() < quantity) {
    std::cout << "Only " << product.getRemain() << " units available. Adding all to cart.\n";
    quantity = product.getRemain();
  }

  std::ifstream discountFile("files/users_data/" + getUsername() + "_discount.txt");
  if (std::filesystem::exists("files/users_data/" + getUsername() + "_discount.txt")) {
    if (discountFile.is_open()) {
      std::string discountCategory;
      std::getline(discountFile, discountCategory);
      discountFile.close();
      if (discountCategory == product.getCategory()) {
        double discountedPrice = product.getPrice() * 0.7;
        Product discountedProduct = product;
        discountedProduct.setDiscount(discountedPrice);
        std::cout << "Applying 30% discount to " << product.getTitle()
                  << ". New price: " << discountedPrice << "\n";

        cart.addItem(discountedProduct, quantity);

        // Remove the discount file after applying the discount
        std::remove(("files/users_data/" + getUsername() + "_discount.txt").c_str());
        return;
      }
    }
  }
  discountFile.close();
  cart.addItem(product, quantity);
}

void Customer::updateCart(const std::string& productTitle, int newQuantity) {
  cart.updateItemQuantity(productTitle, newQuantity);
}

void Customer::removeFromCart(const std::string& productTitle) { cart.removeItem(productTitle); }

void Customer::printCart() const { cart.printCart(); }


/**
 * @brief Counts the occurrences of a product title in the customer's history file.
 * 
 * @param productTitle The title of the product to search for in the history file.
 * @param historyFilename The name of the file containing the customer's purchase history.
 * @return int The number of times the product title appears in the history file.
 */
int Customer::countProductInHistory(const std::string& productTitle, const std::string& historyFilename) const {
    std::ifstream historyFile(historyFilename);
    if (!historyFile.is_open()) {
        std::cerr << "Error: Could not open file " << historyFilename << "\n";
        return 0;
    }
    int count = 0;
    std::string line;
    while (std::getline(historyFile, line)) {
        if (line.find(productTitle) != std::string::npos) {
            count++;
        }
    }
    return count;
}


/**
 * @brief Completes the checkout process for the customer.
 *
 * This function handles the checkout process for a customer, including applying discounts,
 * updating order history, and clearing the cart. It also updates the stock of products in the system.
 * 
 * @param productsFile The file path to the products file for updating stock.
 */
void Customer::checkout(const std::string& productsFile) {
    if (cart.isEmpty()) {
        std::cout << "Your cart is empty. Cannot complete the order.\n";
        return;
    }

    std::string historyFilename = "files/order_history/" + getUsername() + "_history.txt";
    std::string discountFilename = "files/discounts/" + getUsername() + "_discounts.txt";
    std::filesystem::create_directories("files/discounts/");
    std::map<std::string, bool> discountStatus;
    std::ifstream discountFileIn(discountFilename);
    if (discountFileIn.is_open()) {
        std::string productTitle;
        bool applied;
        while (discountFileIn >> productTitle >> applied) {
            discountStatus[productTitle] = applied;
        }
        discountFileIn.close();
    }

    std::ofstream historyFile(historyFilename, std::ios::app);
    if (!historyFile.is_open()) {
        std::cerr << "Error: Could not open file " << historyFilename << " for writing.\n";
        return;
    }

    // Read the last cart number from the order history file
    int cartCount = 1;
    std::ifstream historyFileIn(historyFilename);
    if (historyFileIn.is_open()) {
        std::string line;
        while (std::getline(historyFileIn, line)) {
            if (line.find("---CART") != std::string::npos) {
                size_t startPos = line.find("CART ") + 5;
                size_t endPos = line.find(" START");
                int currentCartNumber = std::stoi(line.substr(startPos, endPos - startPos));
                if (currentCartNumber >= cartCount) {
                    cartCount = currentCartNumber + 1;
                }
            }
        }
        historyFileIn.close();
    }

    double totalCost = 0.0;
    bool faithfulDiscountApplied = false;
    std::string favoriteProduct;

    if (cartCount > 5 && isFaithful()) {
        favoriteProduct = getFavoriteProduct();
        // Check if the faithful discount has already been used
        std::ifstream faithfulDiscountFile("files/users_data/" + getUsername() + "_faithful_discount.txt");
        if (faithfulDiscountFile.is_open()) {
            faithfulDiscountApplied = true;
            faithfulDiscountFile.close();
        }
    }

    historyFile << "---CART " << cartCount << " START---\n";
    for (const auto& [title, item] : cart.getItems()) {
        Product& product = const_cast<Product&>(item.first);
        int quantity = item.second;
        int productCount = countProductInHistory(title, historyFilename);
        if (productCount >= 3 && discountStatus[title] == false) {
            double discountedPrice = product.getPrice() * 0.8; 
            totalCost += discountedPrice * quantity;
            std::cout << "20% discount applied to " << product.getTitle() << "\n";
            discountStatus[title] = true;
        } else {
            if (!faithfulDiscountApplied && title == favoriteProduct) {
                double discountedPrice = product.getPrice() * 0.6;
                totalCost += discountedPrice * quantity;
                faithfulDiscountApplied = true;
                std::cout << "40% discount applied to your favorite product: " << favoriteProduct << "\n";
                //marking the faithful discount as used
                std::ofstream faithfulDiscountFileOut("files/users_data/" + getUsername() + "_faithful_discount.txt");
                faithfulDiscountFileOut << "used";
                faithfulDiscountFileOut.close();
            } else {
                totalCost += product.getPrice() * quantity;
            }
        }

        historyFile << quantity << " " << title << "\n";
        product.reduceStock(title, product.getRemain() - quantity, productsFile);
    }
    historyFile << "---CART " << cartCount << " END---\n";
    historyFile << "Total Cost: " << std::fixed << std::setprecision(2) << totalCost << "\n";
    historyFile.close();

    // Writing updated discount statuses back to user's file
    std::ofstream discountFileOut(discountFilename, std::ios::trunc);
    if (discountFileOut.is_open()) {
        for (const auto& [productTitle, applied] : discountStatus) {
            discountFileOut << productTitle << " " << applied << "\n";
        }
        discountFileOut.close();
    }

    // Check if the customer deserves a 30% discount on a random product in the category
    bool discountEarned = false;
    std::string discountCategory;
    for (const auto& [title, item] : cart.getItems()) {
        const Product& product = item.first;
        int quantity = item.second;
        if (deservesDiscount(product.getCategory(), quantity)) {
            discountEarned = true;
            discountCategory = product.getCategory();
            break;  // Assuming one discount per checkout
        }
    }

    if (discountEarned) {
        std::ofstream discountFile("files/users_data/" + getUsername() + "_discount.txt");
        if (discountFile.is_open()) {
            discountFile << discountCategory << "\n";
            discountFile.close();
            std::cout << "You qualify for a 30% discount on a random product in the " << discountCategory
                      << " category for your next purchase!\n";
        } else {
            std::cerr << "Error: Could not open discount file for writing.\n";
        }
    }

    cart.clear();
    std::cout << "Order completed. Total cost: " << totalCost << "\n";
    std::cout << "Order history saved to " << historyFilename << "\n";
    std::cout << "Discount status saved to " << discountFilename << "\n";
}

/**
 * @brief Saves the order history of the customer to a file.
 *
 * This function appends the order details and total cost to a file named 
 * "<username>_history.txt" located in the "files/order_history/" directory. 
 * Each order is marked with a CART number which increments with each call.
 *
 * @param orderDetails A string containing the details of the order.
 * @param totalCost The total cost of the order.
 *
 * @note The function will print an error message if the file cannot be opened.
 * @note The CART number is static and will persist across multiple calls to this function.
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
 * "files/order_history/<username>_history.txt" where <username> 
 * is the username of the customer. If the file does not exist, 
 * it prints a message indicating that no order history was found 
 * for the customer. Otherwise, it prints the contents of the file 
 * line by line.
 * 
 * @note The function assumes that the username is obtained from 
 *       the getUsername() method of the Customer class.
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

/**
 * @brief Determines if a customer deserves a discount based on the product category and quantity.
 *
 * This function reads discount information from a file and checks if the given product category
 * and quantity meet the criteria for a discount.
 *
 * @param productCategory The category of the product to check for discount eligibility.
 * @param productQuantity The quantity of the product to check for discount eligibility.
 * @return true if the customer deserves a discount, false otherwise.
 *
 * @note The discount information is read from the file "files/discounts.txt". The file should
 *       contain lines in the format "category@quantity", where "category" is the product category
 *       and "quantity" is the minimum quantity required for a discount.
 * @warning If the file "files/discounts.txt" cannot be opened, an error message is printed to
 *          standard error and the function returns false.
 */
bool Customer::deservesDiscount(const string& productCategory, int productQuantity) {
  bool flag = false;
  ifstream file("files/discounts.txt");
  if (!file.is_open()) {
    cerr << "Error: Could not open file files/discounts.txt" << endl;
    return false;
  }
  string line;
  while (getline(file, line)) {
    stringstream ss(line);
    string category;
    int quantity;
    getline(ss, category, '@');
    category = trim(category);
    ss >> quantity;
    //cout << category << " " << quantity << endl;
    if (productCategory == category && productQuantity >= quantity) {
      file.close();
      return true;
    }
  }
  file.close();
  return false;
}

bool Customer::isFaithful() const {
    std::ifstream historyFile("files/order_history/" + getUsername() + "_history.txt");
    if (!historyFile.is_open()) {
        std::cerr << "Error: Could not open file files/order_history/" + getUsername() + "_history.txt\n";
        return false;
    }

    int purchaseCount = 0;
    std::string line;
    while (std::getline(historyFile, line)) {
        if (line.find("---CART") != std::string::npos) {
            purchaseCount++;
        }
    }
    return purchaseCount >= 5;
}

/**
 * @brief Retrieves the customer's favorite product based on their order history.
 *
 * This function reads the customer's order history from a file and determines
 * the most frequently ordered product. If there are multiple products with the
 * same highest frequency, one of them is chosen randomly. This is applied to the 40% discount.
 *
 * @return The name of the favorite product, or an empty string if no products
 *         are found in the order history.
 *
 * Logic:
 * 1. Open the order history file for the customer.
 * 2. If the file cannot be opened, print an error message and return an empty string.
 * 3. Read the file line by line, ignoring lines that contain "---CART" or "Total Cost".
 * 4. For each valid line, extract the quantity and product name, and update the count
 *    of each product in a map.
 * 5. Determine the product(s) with the highest count.
 * 6. If there are multiple products with the highest count, randomly select one.
 * 7. Return the name of the favorite product.
 */
std::string Customer::getFavoriteProduct() const {
    std::ifstream historyFile("files/order_history/" + getUsername() + "_history.txt");
    if (!historyFile.is_open()) {
        std::cerr << "Error: Could not open file files/order_history/" + getUsername() + "_history.txt\n";
        return "";
    }

    std::map<std::string, int> productCounts;
    std::string line;
    while (std::getline(historyFile, line)) {
        if (line.find("---CART") == std::string::npos && line.find("Total Cost") == std::string::npos) {
            std::stringstream ss(line);
            int quantity;
            std::string product;
            ss >> quantity;
            ss.ignore();
            std::getline(ss, product);
            productCounts[product] += quantity;
        }
    }

    std::vector<std::string> favorites;
    int maxCount = 0;
    for (const auto& [product, count] : productCounts) {
        if (count > maxCount) {
            favorites.clear();
            favorites.push_back(product);
            maxCount = count;
        } else if (count == maxCount) {
            favorites.push_back(product);
        }
    }

    if (favorites.empty()) {
        return "";
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, favorites.size() - 1);
    return favorites[dis(gen)];
}

//initially impemented it, but it isnt used in the code. The main logic happens independently in the checkout function
void Customer::applyFaithfulDiscount(Product& product) {
    std::ifstream discountFile("files/users_data/" + getUsername() + "_faithful_discount.txt");
    if (discountFile.is_open()) {
        std::cerr << "Faithful discount already used.\n";
        return;
    }

    double discountedPrice = product.getPrice() * 0.6;
    product.setDiscount(discountedPrice);
    std::ofstream discountFileOut("files/users_data/" + getUsername() + "_faithful_discount.txt");
    discountFileOut << "used";
    discountFileOut.close();
}