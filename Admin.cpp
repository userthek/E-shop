#include <algorithm>
#include <iomanip>
#include <limits>
#include <iostream>

#include "Product.h"
#include "User.h"
#include "Admin.h"
#include "Cart.h"
/**
 * @brief Inserts a new product into the products file.
 *
 * This function first checks if the product already exists in the file.
 * If the product exists, it aborts the insertion and prints an error message.
 * If the product does not exist, it appends the product details to the file.
 *
 * @param product The product to be inserted.
 *
 * @note The product details are written to "files/products.txt".
 * @note The function assumes that the product details are separated by " @ " in the file.
 *
 * @warning If the file cannot be opened, an error message is printed and the function returns.
 * @warning If the product already exists, an error message is printed and the function returns.
 */
void Admin::insert(Product& product, const std::string& filename) {
  // const std::string filename = "files/products.txt";
  // we need to check first if the product already exists
  std::vector<Product> existingProducts =
      product.searchProducts(product.getTitle(), product.getCategory(), product.getSubCategory(), filename, "");
  if (!existingProducts.empty()) {
    std::cerr << "Error: Product \"" << product.getTitle()
              << "\" already exists. Insertion aborted." << std::endl;
    return;
  }
  std::ofstream file(filename, std::ios::app);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return;
  }
  // all the necessary prompts appear in the displayMenu function
  file << product.getTitle() << " @ " << product.getDescription() << " @ " << product.getCategory()
       << " @ " << product.getSubCategory() << " @ " << std::fixed << std::setprecision(2)
       << product.getPrice() << " @ " << product.getUnit() << " @ " << product.getRemain() << std::endl;
  file.close();
  std::cout << "Product \"" << product.getTitle() << "\" added successfully!" << std::endl;
  return;
  }

/**
 * @brief Edits a specific field of a product in the products file.
 *
 * This function searches for a product by its title in the "files/products.txt" file,
 * and updates the specified field with a new value. The fields that can be edited are:
 * "title", "description", "category", "subcategory", "price", "unit", and "remain".
 *
 * @param productTitle The title of the product to be edited.
 * @param fieldToEdit The field of the product to be edited. Valid values are:
 *                    "title", "description", "category", "subcategory", "price", "unit", "remain".
 * @param newValue The new value to be assigned to the specified field.
 *
 * @note The function trims leading and trailing whitespaces from the input values.
 *
 * @throws std::invalid_argument If the new value for "price" or "remain" is not a valid number.
 *
 * @return void
 */
void Admin::edit(const std::string& productTitle, const int& fieldToEdit,
                 const std::string& filename) {
  std::vector<std::string> lines;  // vector to store the lines of the file
  std::string line;                // string to store the current line
  // const std::string filename = "files/products.txt";
  std::ifstream file(filename);

  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return;
  }
  // from now on we start to process each line of the file
  bool productFound = false;

  while (std::getline(file, line)) {
    std::stringstream ss(line);  // we use a stringstream to process the line to allow sequential
                                 // extraction of fields
    std::string title, description, category, subcategory, priceStr, unit,
        remainStr;  // based on the categories of the product

    std::getline(ss, title, '@');
    title = trim(title);  // we use the trim function to remove leading and trailing whitespaces
    std::getline(ss, description, '@');
    description = trim(description);
    std::getline(ss, category, '@');
    category = trim(category);
    std::getline(ss, subcategory, '@');
    subcategory = trim(subcategory);
    std::getline(ss, priceStr, '@');
    priceStr = trim(priceStr);
    std::getline(ss, unit, '@');
    unit = trim(unit);
    std::getline(ss, remainStr, '@');
    remainStr = trim(remainStr);
    // finding the product to edit
    if (title == trim(productTitle)) {
      productFound = true;

        std::string newValue;
      if (fieldToEdit == 1){
        std::cout << "Enter new title: ";
        std::cin.ignore();
        std::getline(std::cin, newValue);
        title = trim(newValue);
      }
      else if (fieldToEdit == 2){
        std::cout << "Enter new description: ";
        std::cin.ignore();
        std::getline(std::cin, newValue);
        description = trim(newValue);
      }
      else if (fieldToEdit == 3){
        std::cout << "Enter new category: ";
        std::cin.ignore();
        std::getline(std::cin, newValue);
        
        category = trim(newValue);
      }
      else if (fieldToEdit == 0){
        std::cout << "Enter new subcategory: ";
        // std::cin.ignore();
        std::getline(std::cin, newValue);
        subcategory = trim(newValue);
      }
      else if (fieldToEdit == 4) {
        // Attempt to convert the trimmed string 'newValue' to a double
        double newPrice;
        while (true) {
          std::cout << "\033[33mEnter new price: \033[0m";
          if (std::cin >> newPrice) {
            break;
          }
          std::cin.clear();
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
          std::cerr << "\033[31mInvalid input. Please enter a valid price: \033[0m";
        }
        // Convert the double 'newPrice' back to a string and assign it to 'priceStr'
        std::ostringstream oss;
        // Format the new price to 2 decimal places and convert it to a string
        oss << std::fixed << std::setprecision(2) << newPrice;
        priceStr = oss.str();
      }
      // else if (fieldToEdit == 6) unit = trim(newValue);
      else if (fieldToEdit == 5) {
        int newRemain;
        while (true) {
          std::cout << "\033[33mEnter new remain: \033[0m";
          if (std::cin >> newRemain) {
            break;
          }
          std::cin.clear();
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
          std::cerr << "\033[31mInvalid input. Please enter a valid remain: \033[0m";
        }
        remainStr = std::to_string(newRemain);
      }
      // reconstructing the line with the updated values
      line = title + " @ " + description + " @ " + category + " @ " + subcategory + " @ " +
             priceStr + " @ " + unit + " @ " + remainStr;
    }
    // adding the(possibly updated) line to the vector
    lines.push_back(line);
  }
  file.close();
  // given name not found
  if (!productFound) {
    std::cerr << "Error: Product with title \"" << productTitle << "\" not found." << std::endl;
    return;
  }
  // writing the updated lines to the file
  std::ofstream outFile(filename);
  if (!outFile.is_open()) {
    std::cerr << "Error: Could not write to file " << filename << std::endl;
    return;
  }

  for (const auto& updatedLine : lines) {
    outFile << updatedLine << std::endl;
  }

  outFile.close();
  std::cout << "Product \"" << productTitle << "\" updated successfully!" << std::endl;
}

/**
 * @brief Removes a product from the product list based on the given title.
 *
 * This function reads the product list from a file, searches for the product
 * with the specified title, and removes it if found. The updated product list
 * is then written back to the file.
 *
 * @param productTitle The title of the product to be removed.
 *
 * The product list is stored in a file named "files/products.txt". Each product
 * is expected to be on a separate line, with the title and other details separated
 * by an '@' character.
 *
 * If the product is found and removed successfully, a success message is printed
 * to the standard output. If the product is not found, an error message is printed.
 * If there are any issues opening or writing to the file, appropriate error messages
 * are printed.
 */
void Admin::remove(const std::string& productTitle, const std::string& filename) {
  // const std::string filename = "files/products.txt";
  std::vector<std::string> lines;
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return;
  }

  bool productFound = false;
  std::string line;
  while (std::getline(file, line)) {
    std::stringstream ss(line);
    std::string title;
    std::getline(ss, title, '@');
    if (trim(title) == productTitle) {
      productFound = true;
    } else {
      lines.push_back(line);
    }
  }
  file.close();

  if (!productFound) {
    std::cerr << "Error: Product \"" << productTitle << "\" not found." << std::endl;
    return;
  }

  std::ofstream outFile(filename);
  if (!outFile.is_open()) {
    std::cerr << "Error: Could not write to file " << filename << std::endl;
    return;
  }

  for (const auto& updatedLine : lines) {
    outFile << updatedLine << std::endl;
  }

  outFile.close();
  std::cout << "Product \"" << productTitle << "\" removed successfully!" << std::endl;
}

/**
 * @brief Displays a list of unavailable products.
 *
 * This function reads product information from a file and prints the titles of products
 * that are unavailable (i.e., have a remaining quantity of 0). The product information
 * is expected to be stored in a file named "files/products.txt" with each product's details
 * separated by the '@' character.
 *
 * The function handles the following fields for each product:
 * - Title
 * - Description
 * - Category
 * - Subcategory
 * - Price
 * - Unit
 * - Remaining quantity
 *
 * If the file cannot be opened, an error message is printed to the standard error output.
 */
void Admin::showUnavailableProducts(const std::string& filename) {
  // const std::string filename = "files/products.txt";
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return;
  }

  std::cout << "\n--- Unavailable Products ---\n";
  std::string line;
  while (std::getline(file, line)) {
    if (line.empty()) {
      continue;
    }
    std::stringstream ss(line);
    std::string title, description, category, subcategory, priceStr, unit, remainStr;

    std::getline(ss, title, '@');
    title = trim(title);  // we use the trim function to remove leading and trailing whitespaces
    std::getline(ss, description, '@');
    description = trim(description);
    std::getline(ss, category, '@');
    category = trim(category);
    std::getline(ss, subcategory, '@');
    subcategory = trim(subcategory);
    std::getline(ss, priceStr, '@');
    priceStr = trim(priceStr);
    std::getline(ss, unit, '@');
    unit = trim(unit);
    std::getline(ss, remainStr, '@');
    remainStr = trim(remainStr);

    if (std::stoi(remainStr) == 0) {
      std::cout << "- " << trim(title) << std::endl;
    }
  }
  file.close();
}

/**
 * @brief Displays the top 5 products based on the number of sales.
 *
 * This function reads order data from a specified file and counts the number of times each product
 * has been sold. It then sorts the products by the number of sales in descending order and displays
 * the top 5 products.
 *
 * @param ordersFile The path to the file containing order data.
 * @param productsFile The path to the file containing product data (not used in the current
 * implementation).
 *
 * The order file should have lines in the format:
 * <quantity> <product_title>
 *
 * Example:
 * 2 ProductA
 * 1 ProductB
 *
 * The function will output the top 5 products in the format:
 * ProductA (Sold: 10)
 * ProductB (Sold: 8)
 *
 * If the orders file cannot be opened, an error message will be printed to the standard error.
 */
void Admin::showTopProducts(const std::string& ordersFile, const std::string& productsFile) {
  std::map<std::string, int> productCounts;

  std::ifstream orders(ordersFile);
  if (!orders.is_open()) {
    std::cerr << "Error: Could not open file " << ordersFile << std::endl;
    return;
  }

  std::string line;
  while (std::getline(orders, line)) {
    if (line.find("---CART") != std::string::npos) continue;  // Skip cart headers
    std::stringstream ss(line);
    std::string quantity, title;
    std::getline(ss, quantity, ' ');
    std::getline(ss, title);
    productCounts[trim(title)] += std::stoi(quantity);
  }
  orders.close();
  std::vector<std::pair<std::string, int>> sortedProducts(productCounts.begin(),
                                                          productCounts.end());
  std::sort(sortedProducts.begin(), sortedProducts.end(),
            [](auto& a, auto& b) { return a.second > b.second; });

  std::cout << "\n--- Top 5 Products ---\n";
  for (size_t i = 0; i < std::min<size_t>(5, sortedProducts.size()); ++i) {
    std::cout << sortedProducts[i].first << " (Sold: " << sortedProducts[i].second << ")\n";
  }
}

/**
 * @brief Displays the admin menu and handles user input for various product management operations.
 *
 * This function presents a menu to the admin user with options to add, edit, remove, search,
 * and display products. It also provides options to show unavailable products and the top 5
 * products. The function runs in a loop until the user chooses to exit.
 *
 * @param productsFile The file path to the products data file.
 * @param ordersFile The file path to the orders data file.
 *
 * Menu Options:
 * 1. Add Product: Prompts the user to enter product details and adds the product to the system.
 * 2. Edit Product: Prompts the user to enter the product title, the field to edit, and the new
 * value, then updates the product.
 * 3. Remove Product: Prompts the user to enter the product title and removes the product from the
 * system.
 * 4. Search Product: Prompts the user to enter the product title and displays the search results.
 * 5. Show Unavailable Products: Displays a list of products that are currently unavailable.
 * 6. Show Top 5 Products: Displays the top 5 products based on order data.
 * 7. Exit: Exits the menu.
 */
void Admin::displayMenu(const std::string& productsFile, const std::string& ordersFile,
                        const std::string& filename) {
  int choice;
  do {
    std::cout << "\n--- Admin Menu ---\n"
              << "1. Add Product\n"
              << "2. Edit Product\n"
              << "3. Remove Product\n"
              << "4. Search Product\n"
              << "5. Show Unavailable Products\n"
              << "6. Show Top 5 Products\n"
              << "7. Exit\n"
              << "Enter your choice: ";
    std::cin >> choice;

    switch (choice) {
      case 1: {
          // Add Product
          std::string title, description, category, subcategory, unit;
          double price;
          int remain;
          std::cout << "Give product title: ";
          std::cin.ignore();
          std::getline(std::cin, title);
          std::cout << "Give product description: ";
          std::getline(std::cin, description);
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
          std::getline(std::cin, category);
          // Check if 'category' is not found in the 'categories' vector
          // std::find returns an iterator to the first element that matches 'category'
          // If no such element is found, it returns an iterator to the end of the vector
          if (std::find(categories.begin(), categories.end(), category) == categories.end()) {
              std::cerr << "\n\033[31mError: Invalid category.\n\033[0m" << std::endl;
              break;
          }

          std::cout << "Give one of the following subcategories: ";                 
          std::ifstream subcategoryFile(filename);
          if (!subcategoryFile.is_open()) {
              std::cerr << "Error: Could not open file " << filename << std::endl;
              return;
          }
          std::vector<std::string> subcategories_vec;
          while (getline(subcategoryFile, line)) {
              std::stringstream ss(line);
              std::string fileCategory;
              getline(ss, fileCategory, '(');
              fileCategory = trim(fileCategory);
              if (fileCategory == category) {
                  std::string subcategories;
                  getline(ss, subcategories, ')');
                  std::stringstream subcategoryStream(subcategories);
                  while (getline(subcategoryStream, subcategory, '@')) {
                      subcategory = trim(subcategory);
                      subcategories_vec.push_back(subcategory);
                      std::cout << subcategory << " ";
                  }
                  std::cout << std::endl;
                  break;
              }
          }
          subcategoryFile.close();
          std::getline(std::cin, subcategory);
          // Check if 'category' is not found in the 'categories' vector
          // std::find returns an iterator to the first element that matches 'category'
          // If no such element is found, it returns an iterator to the end of the vector
          if (std::find(subcategories_vec.begin(), subcategories_vec.end(), subcategory) == subcategories_vec.end()) {
              std::cerr << "\n\033[31mError: Invalid subcategory.\n\033[0m" << std::endl;
              break;
          }

          std::cout << "Give product price: ";
          while (!(std::cin >> price)) {
            std::cin.clear();  // Clear the error flags
            std::cin.ignore(
                // Maximum number of characters to skip, effectively ignoring everything
                std::numeric_limits<std::streamsize>::max(), 
                // Stop ignoring after encountering a newline character
                '\n'
            );  // Ignore the invalid input
            std::cerr << "\n\033[31mInvalid input. Please enter a valid price: \033[0m";
          }
          // std::cin >> price;
          std::cin.ignore();
          std::cout << "Give measurement type[Kg/Unit]: ";
          std::getline(std::cin, unit);
          std::cout << "Give amount of " << unit << ": ";
          std::cin >> remain;
          std::cin.ignore();
          Product product(title, description, category, subcategory, price, unit, remain);
          insert(product, productsFile);
          break;
      }
      case 2: {
        // Edit Product
        std::string title;
        int field;
        std::cout << "Enter product title: ";
        std::cin.ignore();
        std::getline(std::cin, title);
        std::cout << "Enter field to edit: ";
        std::cin >> field;
        if (field == 3) {
          // std::cout << "Enter new category: ";
          // std::cin.ignore();
          // std::getline(std::cin, newValue);
          edit(title, 3, productsFile);
          // std::cout << "Enter new subcategory: ";
          // std::getline(std::cin, newValue);
          edit(title, 0, productsFile);
          break;
        }
        // std::cin.ignore();
        // std::cout << "Enter new value: ";
        // std::getline(std::cin, newValue);
        edit(title, field, productsFile);
        break;
      }
      case 3: {
        // Remove Product
        std::string title;
        std::cout << "Enter product title to remove: ";
        std::cin.ignore();
        std::getline(std::cin, title);
        remove(title, productsFile);
        break;
      }
      case 4: {
        std::string categoriesFile = "files/categories.txt";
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
          std::cout << "Enter category to search: ";
          std::cin.ignore();
          std::getline(std::cin, category);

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
      case 5: {
        // Show Unavailable Products
        showUnavailableProducts(productsFile);
        break;
      }
      case 6: {
        // Show Top 5 Products
        showTopProducts("order_history/user1_history.txt", productsFile);
        break;
      }
      case 7:
        std::cout << "Goodbye!" << std::endl;
        break;
      default:
        if (std::cin.fail()) {
          std::cin.clear();  // Clear the error flags
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                          '\n');  // Ignore the invalid input
        }
        std::cout << "Invalid choice. Try again." << std::endl;
        break;
    }
  } while (choice != 7);
}