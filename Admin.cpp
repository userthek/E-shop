#include <algorithm>
#include <iomanip>
#include <limits>
#include <iostream>
#include <set>

#include "Product.h"
#include "User.h"
#include "Admin.h"
#include "Cart.h"

using namespace std;
/**
 * @brief Inserts a new product into the specified file if it does not already exist.
 * 
 * This function first searches for existing products with the same title, category, 
 * and subcategory in the specified file. If a matching product is found, the insertion 
 * is aborted and an error message is displayed. If no matching product is found, the 
 * new product is appended to the file.
 * 
 * @param product The product to be inserted.
 * @param filename The name of the file where the product will be inserted.
 */
void Admin::insert(Product& product, const std::string& filename) {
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
 * @brief Edits a specific field of a product in the given file.
 *
 * This function searches for a product by its title in the specified file,
 * and updates the specified field with a new value provided by the user.
 *
 * @param productTitle The title of the product to be edited.
 * @param fieldToEdit The field number to be edited:
 *                    0 - Subcategory
 *                    1 - Title
 *                    2 - Description
 *                    3 - Category
 *                    4 - Price
 *                    5 - Remain
 * @param filename The name of the file containing the product information.
 */
void Admin::edit(const std::string& productTitle, const int& fieldToEdit,
                 const std::string& filename) {
  std::vector<std::string> lines;  // vector to store the lines of the file
  std::string line;                // string to store the current line
  std::ifstream file(filename);    // open the file for reading
  // check if the file is open successfully
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return;
  }
  bool productFound = false;  // flag to check if the product was found
  // read each line of the file
  while (std::getline(file, line)) {
    std::stringstream ss(line);  // use stringstream to process the line field by field
    std::string title, description, category, subcategory, priceStr, unit, remainStr;
    // extract each field of the product
    std::getline(ss, title, '@');
    title = trim(title);  // remove leading and trailing whitespaces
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
    // check if the current product matches the title to be edited
    if (title == trim(productTitle)) {
      productFound = true;  // set flag to true if product is found
      std::string newValue;
      // handle field update based on user input
      if (fieldToEdit == 1) {
        std::cout << "Enter new title: ";
        std::cin.ignore();  // ignore any leftover input
        std::getline(std::cin, newValue);
        title = trim(newValue);  // update the title
      } else if (fieldToEdit == 2) {
        std::cout << "Enter new description: ";
        std::cin.ignore();
        std::getline(std::cin, newValue);
        description = trim(newValue);  // update the description
      } else if (fieldToEdit == 3) {
        std::cout << "Enter new category: ";
        std::cin.ignore();
        std::getline(std::cin, newValue);
        category = trim(newValue);  // update the category
      } else if (fieldToEdit == 0) {
        std::cout << "Enter new subcategory: ";
        std::getline(std::cin, newValue);
        subcategory = trim(newValue);  // update the subcategory
      } else if (fieldToEdit == 4) {
        double newPrice;
        // validate and accept a new price from the user
        while (true) {
          std::cout << "\033[33mEnter new price: \033[0m";
          if (std::cin >> newPrice) {
            break;
          }
          std::cin.clear();  // clear input if invalid
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
          std::cerr << "\033[31mInvalid input. Please enter a valid price: \033[0m";
        }
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2) << newPrice;  // format price to 2 decimals
        priceStr = oss.str();  // update the price
      } else if (fieldToEdit == 5) {
        int newRemain;
        // validate and accept a new remain quantity
        while (true) {
          std::cout << "\033[33mEnter new remain: \033[0m";
          if (std::cin >> newRemain) {
            break;
          }
          std::cin.clear();  // clear input if invalid
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
          std::cerr << "\033[31mInvalid input. Please enter a valid remain: \033[0m";
        }
        remainStr = std::to_string(newRemain);  // update the remain quantity
      }
      // reconstruct the updated line with modified fields
      line = title + " @ " + description + " @ " + category + " @ " + subcategory + " @ " +
             priceStr + " @ " + unit + " @ " + remainStr;
    }
    // add the line (updated or unchanged) to the vector
    lines.push_back(line);
  }
  file.close();  // close the input file

  // handle case where the product was not found
  if (!productFound) {
    std::cerr << "Error: Product with title \"" << productTitle << "\" not found." << std::endl;
    return;
  }
  // open the file for writing the updated lines
  std::ofstream outFile(filename);
  if (!outFile.is_open()) {
    std::cerr << "Error: Could not write to file " << filename << std::endl;
    return;
  }
  // write each updated line to the file
  for (const auto& updatedLine : lines) {
    outFile << updatedLine << std::endl;
  }
  outFile.close();  // close the output file
  std::cout << "Product \"" << productTitle << "\" updated successfully!" << std::endl;
}



/**
 * @brief Removes a product from the specified file based on the product title.
 *
 * This function searches for a product with the given title in the specified file.
 * If the product is found, it is removed from the file. If the product is not found,
 * an error message is displayed.
 *
 * @param productTitle The title of the product to be removed.
 * @param filename The path to the file containing the list of products.
 */
void Admin::remove(const std::string& productTitle, const std::string& filename) {
  std::vector<std::string> lines; //vector to store the lines of the file
  std::ifstream file(filename); //open the file for reading
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return; //exit if the file cannot be opened
  }
  bool productFound = false; //flag to track if the product is found
  std::string line; //variable to store the current line
  while (std::getline(file, line)) { //read each line from the file
    std::stringstream ss(line); //use stringstream to process the line
    std::string title; //variable to store the product title
    std::getline(ss, title, '@'); //extract the product title
    if (trim(title) == productTitle) { //check if the title matches the target product
      productFound = true; //set the flag to true if the product is found
    } else {
      lines.push_back(line); //add the line to the vector if it does not match the target product
    }
  }
  file.close(); //close the input file
  if (!productFound) {
    std::cerr << "Error: Product \"" << productTitle << "\" not found." << std::endl;
    return; //exit if the product is not found
  }
  std::ofstream outFile(filename); //open the file for writing the updated lines
  if (!outFile.is_open()) {
    std::cerr << "Error: Could not write to file " << filename << std::endl;
    return; //exit if the file cannot be opened for writing
  }
  for (const auto& updatedLine : lines) { //write each updated line to the file
    outFile << updatedLine << std::endl;
  }
  outFile.close(); //close the output file
  std::cout << "Product \"" << productTitle << "\" removed successfully!" << std::endl;
}



/**
 * @brief Displays all unavailable products from the specified file.
 *
 * This function reads product data from the specified file and displays the titles
 * of all products that are currently unavailable (i.e., have a remaining quantity of 0).
 *
 * @param filename The path to the file containing the product data.
 */
void Admin::showUnavailableProducts(const std::string& filename) {
  std::ifstream file(filename); //open the file for reading
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return; //exit if the file cannot be opened
  }

  std::cout << "\n--- Unavailable Products ---\n"; //header for unavailable products
  std::string line; //variable to store each line from the file
  while (std::getline(file, line)) { //read each line from the file
    if (line.empty()) {
      continue; //skip empty lines
    }
    std::stringstream ss(line); //use stringstream to process the line
    std::string title, description, category, subcategory, priceStr, unit, remainStr;

    //extract product details from the line
    std::getline(ss, title, '@');
    title = trim(title); //trim leading and trailing whitespaces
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

    if (std::stoi(remainStr) == 0) { //check if the product is unavailable (remain == 0)
      std::cout << "- " << trim(title) << std::endl; //display the title of unavailable product
    }
  }
  file.close(); //close the file after processing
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
void Admin::showTopProducts(const std::string& usersFile, const std::string& productsFile) {
    std::map<std::string, int> productCartCounts; // map to store product titles and their cart counts
    std::map<std::string, int> productTotalCounts; // map to store product titles and their total occurrences
    std::vector<std::string> Usernames; // vector to store usernames of customers
    std::ifstream users(usersFile); // open the file containing user information
    if (!users.is_open()) {
        std::cerr << "Error: Could not open file " << usersFile << std::endl;
        return; // exit if the file cannot be opened
    }

    std::string line; // variable to store each line of the file
    while (std::getline(users, line)) { // read each line from the users file
        if (line[line.length() - 1] == '0') { // check if the user is a customer (last character is '0')
            std::stringstream ss(line); // use stringstream to process the line
            std::string username; // variable to store the username
            std::getline(ss, username, ','); // extract the username
            Usernames.push_back(username); // add the username to the vector
        }
    }

    for (const auto& username : Usernames) { // iterate through the usernames
        std::ifstream file("files/order_history/" + username + "_history.txt"); // open the user's order history file
        if (!file.is_open()) {
            std::cerr << "Error: Could not open file files/order_history/" << username << "_history.txt" << std::endl;
            continue;
        }

        std::set<std::string> productsInCart; // set to store unique product titles in the current cart
        while (std::getline(file, line)) { 
            if (line.find("---CART") != std::string::npos) {
                if (!productsInCart.empty()) {
                    for (const auto& product : productsInCart) {
                        productCartCounts[product]++; // increment the cart count for each product in the cart
                    }
                    productsInCart.clear(); // clear the set for the next cart
                }
                continue; // skip cart headers
            }
            if (line.find("Total Cost") != std::string::npos) continue; // skip total cost lines
            std::stringstream ss(line); // use stringstream to process the line
            std::string quantity, title; // variables to store product quantity and title
            std::getline(ss, quantity, ' '); // extract the quantity
            std::getline(ss, title); // extract the product title
            title = trim(title); // trim the title
            if (!title.empty()) { // ensure the title is not empty
                productsInCart.insert(title); // add the product title to the set
                try {
                    productTotalCounts[title] += std::stoi(quantity); // increment the total count for the product
                } catch (const std::invalid_argument& e) {
                    std::cerr << "Error: Invalid quantity '" << quantity << "' for product '" << title << "' in file " << username << "_history.txt" << std::endl;
                } catch (const std::out_of_range& e) {
                    std::cerr << "Error: Quantity out of range '" << quantity << "' for product '" << title << "' in file " << username << "_history.txt" << std::endl;
                }
            }
        }
        // Process the last cart if any
        if (!productsInCart.empty()) {
            for (const auto& product : productsInCart) {
                productCartCounts[product]++;
            }
        }
        file.close(); // close the user's order history file
    }

    users.close(); // close the users file
    // convert the map to a vector of pairs for sorting
    std::vector<std::pair<std::string, int>> sortedProducts(productCartCounts.begin(), productCartCounts.end());
    // sort the products by their cart counts in descending order, and by total occurrences if cart counts are equal
    std::sort(sortedProducts.begin(), sortedProducts.end(), [&](auto& a, auto& b) {
        if (a.second == b.second) {
            return productTotalCounts[a.first] > productTotalCounts[b.first];
        }
        return a.second > b.second;
    });

    std::cout << "\n--- Top 5 Products ---\n"; // header for the top products
    for (size_t i = 0; i < std::min<size_t>(5, sortedProducts.size()); ++i) { // display up to 5 products
        if (!sortedProducts[i].first.empty()) { // ensure the product title is not empty
            std::cout << (i + 1) << ". " << sortedProducts[i].first << " (Appeared in " << sortedProducts[i].second << " carts, Total: " << productTotalCounts[sortedProducts[i].first] << ")\n"; // output product title, cart count, and total occurrences
        }
    }
}

/**
 * @brief Displays the admin menu and handles user input for various administrative tasks.
 *
 * This function presents a menu to the admin user, allowing them to perform tasks such as adding,
 * editing, removing, and searching for products, as well as viewing unavailable products and the top 5 products.
 * The function loops until the user chooses to exit or logout.
 *
 * @param productsFile The file path to the products data file.
 * @param categoriesFile The file path to the categories data file.
 * @param usersFile The file path to the users data file.
 * @return int Returns 0 if the user chooses to exit, and 1 if the user chooses to logout.
 *  * Menu Options:
 * 1. Add Product: Prompts the user to enter product details and adds the product to the system.
 * 2. Edit Product: Prompts the user to enter the product title, the field to edit, and the new
 * value, then updates the product.
 * 3. Remove Product: Prompts the user to enter the product title and removes the product from the
 * system.
 * 4. Search Product: Prompts the user to enter the product title and displays the search results.
 * 5. Show Unavailable Products: Displays a list of products that are currently unavailable.
 * 6. Show Top 5 Products: Displays the top 5 products based on order data.
 * 7. Exit: Exits the menu.
 * 8. Logout: Logs out the admin user and returns to the login screen.
 */
int Admin::displayMenu(const std::string& productsFile, const std::string& categoriesFile,
                        const std::string& usersFile) {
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
              << "8. Logout\n"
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
              return 0;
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
        std::cout << "Enter product title you wish to edit: ";
        std::cin.ignore();
        std::getline(std::cin, title);
        std::cout << "Enter number of field you want to edit: 1.Title 2.Description 3.Category and Subcategory 4.Price 5.Available Kg 6.Nothing: ";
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
        std::cout << "Enter product title you wish to remove: ";
        std::cin.ignore();
        std::getline(std::cin, title);
        remove(title, productsFile);
        break;
      }
      case 4: {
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
        showTopProducts(usersFile, productsFile);
        break;
      }
      case 7:
        std::cout << "Goodbye!" << std::endl;
        return 0;
        break;
      case 8:
        std::cout << "Logged out successfully." << std::endl;
        return 1;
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
  return 0;
}