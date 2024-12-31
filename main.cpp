#include <ctype.h>

#include <cctype>
#include <iostream>
#include <string>

#include "Product.h"
#include "Admin.h"
#include "Customer.h"
#include "Cart.h"
#include "User.h"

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
    Connection(productsFile, usersFile, categoriesFile);
    return 0;
  }
}