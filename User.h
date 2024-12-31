#ifndef USER_H
#define USER_H
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "Product.h"

bool login(const std::string&, const std::string&, const std::string&);
bool validateUser(const std::string&, const std::string&, bool&, const std::string&);
int Connection(const std::string&, const std::string&, const std::string&);
/**
 * @class User
 * @brief Represents a user in the system.
 * 
 * The User class encapsulates the details of a user, including their username,
 * password, and admin status. It provides methods to access these details and
 * to verify the user's password.
 */
class User {
 protected: 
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
bool isSubcategoryValid(const std::string&, const std::string&, const std::string&);
bool isCategoryValid(const std::string&, const std::string&);

#endif  // USER_H