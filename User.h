#ifndef USER_H
#define USER_H

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "Product.h"

bool login(const std::string&, const std::string&, const std::string&);
bool validateUser(const std::string&, const std::string&, bool&, const std::string&);

class User {
 protected:  // gia na klironomithei apo admin kai customer
  std::string username;
  std::string password;
  bool isAdmin;

 public:
  User(const std::string& username, const std::string& password, bool isAdmin)
      : username(username), password(password), isAdmin(isAdmin) {};
  virtual ~User() = default;
  std::string getUsername() const { return username; };
  bool checkPassword(const std::string& pass) const { return password == pass; };
  bool getIsAdmin() const { return isAdmin; };
  std::string getPassword() const { return password; }

  friend vector<Product> Product::searchProducts(const string&, const string&, const string&,
                                                 const string&, const string&) const;
  ;
  bool registerUser(const std::string&, const std::string&, bool, const std::string&);
  
};

bool isSubcategoryValid(const std::string& category, const std::string& subcategory, const std::string& filename);
bool isCategoryValid(const std::string& category, const std::string& filename);
/**
 * @class Admin
 * @brief Represents an admin user with extended privileges.
 *
 * The Admin class inherits from the User class and provides additional functionalities
 * specific to admin users, such as managing products and viewing reports.
 */

/**
 * @brief Default constructor for Admin.
 *
 * Initializes an Admin object with default username and password as "admin".
 * Uses the default constructor of the User class.
 */

/**
 * @brief Parameterized constructor for Admin.
 *
 * Initializes an Admin object with the provided username and password.
 * Uses the parameterized constructor of the User class.
 *
 * @param username The username for the admin.
 * @param password The password for the admin.
 */

/**
 * @brief Logs in the admin user.
 *
 * @param username The username to log in with.
 * @param password The password to log in with.
 */

/**
 * @brief Inserts a new product.
 *
 * @param product The product to be inserted.
 */

/**
 * @brief Removes a product by its title.
 *
 * @param productTitle The title of the product to be removed.
 */

/**
 * @brief Edits a specific field of a product.
 *
 * @param productTitle The title of the product to be edited.
 * @param fieldToEdit The field of the product to be edited.
 * @param newValue The new value for the specified field.
 */

/**
 * @brief Displays all unavailable products.
 */

/**
 * @brief Shows the top products based on orders.
 *
 * @param ordersFile The file containing order information.
 * @param productsFile The file containing product information.
 */

/**
 * @brief Displays the admin menu.
 *
 * @param productsFile The file containing product information.
 * @param ordersFile The file containing order information.
 */

/**
 * @brief Trims leading and trailing whitespace from a string.
 *
 * This is a utility function designed to remove leading and trailing whitespace
 * from a given string. It ensures that the result is a "clean" string without
 * unwanted spaces at the beginning or end.
 *
 * @param str The string to be trimmed.
 * @return A new string with leading and trailing whitespace removed.
 */



#endif  // USER_H