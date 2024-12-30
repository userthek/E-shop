#include <ctype.h>

#include <cctype>
#include <iostream>
#include <string>

#include "Product.h"
#include "Admin.h"
#include "Customer.h"
#include "Cart.h"
//#include "User.h"

using namespace std;

int main(int argc, char* argv[]) {
  // const std::string productsFile = "files/products.txt";  // Product data
  // const std::string ordersFile = "files/orders.txt";      // Orders data

  while (true) {
    if (argc != 4) {
      std::cerr << "Usage: " << argv[0] << " <categories_file> <products_file> <users_file>\n";
      return 1;
    }

    // give as parameters in function call
    const std::string categoriesFile = argv[1];
    const std::string productsFile = argv[2];
    const std::string usersFile = argv[3];
    std::string username, password, isAdmin;

    std::cout << "Welcome to the e-shop!!!\n";
    std::cout << "Do you want to login or register? (enter option): ";
    std::string option;
    std::cin >> option;

    if (option == "login") {
      std::cout << "Please enter your username: ";
      std::cin >> username;

      std::cout << "Please enter your password: ";
      std::cin >> password;

      try {  // different illustration make user object then call user.login() // login() function
             // not in user

        bool isAdmin = login(username, password, usersFile);
        if (isAdmin) {
          Admin admin(username, password);
          admin.displayMenu(productsFile, usersFile, categoriesFile);  // Display admin menu
        } else {
          Customer customer(username, password);
          customer.DisplayMenu(productsFile, categoriesFile);
        }  // Validate credentials
        break;  // Exit the loop after successful login
      } catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;  // Print the error message
      }
    } else if (option == "register") {
      std::cout << "Please enter your username: ";
      std::cin >> username;

      std::cout << "Please enter your password: ";
      std::cin >> password;

      std::cout << "Are you an admin user? (Y/N): ";
      std::cin >> isAdmin;

      // ynoo => Y so dont change your mind
      if (toupper(isAdmin[0]) == 'Y') {
        Admin admin(username, password);
        if (!admin.registerUser(username, password, true, usersFile)) {return 0;}
        admin.displayMenu(productsFile, usersFile, categoriesFile);
      } else if (toupper(isAdmin[0]) == 'N') {
        Customer customer(username, password);
        if (!customer.registerUser(username, password, false, usersFile)) {return 0;}
        // customer.searchProducts(searchTitle=);
        customer.DisplayMenu(productsFile, categoriesFile);
        // std::cerr << "Registration is not implemented yet.\n";
      }
    }
    return 0;
  }
}
