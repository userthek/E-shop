#ifndef ADMIN_H
#define ADMIN_H
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "User.h"
#include "Product.h"


/**
 * @class Admin
 * @brief Represents an administrator user with elevated privileges.
 * 
 * The Admin class inherits from the User class and provides additional
 * functionalities specific to administrators, such as inserting, removing,
 * and editing products, as well as displaying unavailable and top products.
 * 
 * @note The Admin class uses the User class's constructors to initialize
 *       the username, password, and admin status.
 * 
 * @see User
 */
class Admin : public User {
 public:
  Admin()
      : User("admin", "admin", true) {}  // here we use the default constructor of the User
                                         // class
  Admin(const std::string& username, const std::string& password)
      : User(username, password, true) {}  // whereas here we use the constructor of the User class
  void insert(Product& , const std::string& );
  void remove(const std::string& , const std::string& );
  void edit(const std::string& , const int& , const std::string& );
  void showUnavailableProducts(const std::string& );
  void showTopProducts(const std::string& , const std::string& );
  int displayMenu(const std::string& , const std::string& ,
                   const std::string&);

};

#endif