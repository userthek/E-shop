#include "User.h"

#include <iostream>
#include <algorithm>
using namespace std;

/**
 * @brief Validates a user by checking the provided username and password against a file.
 *
 * @param username The username to validate.
 * @param password The password to validate.
 * @param isAdmin A reference to a boolean that will be set to true if the user is an admin, false otherwise.
 * @param filename The path to the file containing user data.
 * @return true if the username and password match an entry in the file, false otherwise.
 */
bool validateUser(const std::string& username, const std::string& password, bool& isAdmin,
                  const std::string& filename) {
  // std::ifstream file("files/users.txt"); // Hardcoded path to the file
  std::ifstream file(filename);  // Path to the file is passed as an argument
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file files/users.txt" << std::endl;
    return false;
  }
  std::string line, fileUsername, filePassword;
  int fileIsAdmin;
  while (std::getline(file, line)) {
    std::stringstream ss(line);
    std::getline(ss, fileUsername, ',');
    std::getline(ss, filePassword, ',');
    ss >> fileIsAdmin;  // extracts the third field (admin flag) from the remaining part of the
                        // line and converts it to an integer
    if (fileUsername == username && filePassword == password) {
      isAdmin = (fileIsAdmin == 1);
      return true;
    }
  }
  return false;
}

/**
 * @brief Logs in a user by validating the username and password.
 * 
 * @param username The username of the user attempting to log in.
 * @param password The password of the user attempting to log in.
 * @param filename The filename containing user credentials.
 * @return true if the user is an admin and login is successful.
 * @return false if the user is not an admin but login is successful.
 * @throws std::runtime_error if the username or password is invalid.
 */
bool login(const std::string& username, const std::string& password, const std::string& filename) {
  bool isAdmin;
  if (!validateUser(username, password, isAdmin, filename)) {
    throw std::runtime_error("Login failed. Invalid username or password.");
  }
  std::cout << "Welcome " << username << "!"
            << std::endl;  // to comply with ligyzous sample format :^)
  if (isAdmin == 1) {
    return true;
  } else {
    return false;
  }
}

/**
 * @brief Registers a new user by adding their details to a file.
 *
 * This function checks if the username already exists in the specified file.
 * If the username is unique, it appends the new user's details to the file.
 *
 * @param username The username of the new user.
 * @param password The password of the new user.
 * @param isAdmin A boolean indicating if the new user is an admin.
 * @param filename The name of the file where user details are stored.
 * @return true if the user was successfully registered, false otherwise.
 */
bool User::registerUser(const std::string& username, const std::string& password, bool isAdmin,
                        const std::string& filename) {
  ifstream file(filename);

  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return false;
  }

  string line;
  while (std::getline(file, line)) {
    if (line.empty()) {
      continue;
    }
    stringstream ss(line);
    string fileUsername;
    getline(ss, fileUsername, ',');
    // getline(ss, filePassword, ',');
    // getline(ss, fileIsAdmin, ',');

    if (fileUsername == username) {
      std::cout << "Username already exists. Please choose a different username.\n";
      return false;
    }
  }

  // Add new customer to the list
  std::ofstream file2(filename, std::ios_base::app);
  if (!file2.is_open()) {
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return false;
  }
  if (isAdmin) {
    file2 << username << "," << password << "," << 1 << "\n";
  } else {
    file2 << username << "," << password << "," << 0 << "\n";
  }
  file2.close();
  std::cout << "Thanks for signing up! You are automatically logged-in as " << username << ".\n";
  return true;
}

/**
 * Checks if a given subcategory is valid for a specified category by reading from a file.
 *
 * @param category The category to check against.
 * @param subcategory The subcategory to validate.
 * @param filename The name of the file containing category and subcategory information.
 * @return true if the subcategory is valid for the given category, false otherwise.
 */
bool isSubcategoryValid(const std::string& category, const std::string& subcategory, const std::string& filename) {
    std::ifstream subcategoryFile(filename);
    if (!subcategoryFile.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return false;
    }

    std::string line;
    std::vector<std::string> subcategories_vec;
    while (std::getline(subcategoryFile, line)) {
        std::stringstream ss(line);
        std::string fileCategory;
        std::getline(ss, fileCategory, '(');
        fileCategory = trim(fileCategory);

        // If we found the matching category
        if (fileCategory == category) {
            std::string subcategories;
            std::getline(ss, subcategories, ')');
            std::stringstream subcategoryStream(subcategories);

            // Collect all subcategories for the found category
            while (std::getline(subcategoryStream, line, '@')) {
                line = trim(line);
                subcategories_vec.push_back(line);
            }
            break; 
        }
    }
    subcategoryFile.close();
    return std::find(subcategories_vec.begin(), subcategories_vec.end(), subcategory) != subcategories_vec.end();
}

/**
 * @brief Checks if a given category is valid by searching for it in a file.
 * 
 * This function reads a file containing categories and checks if the specified
 * category exists within that file.
 * 
 * @param category The category to be validated.
 * @param filename The name of the file containing the list of categories.
 * @return true if the category is found in the file, false otherwise.
 */
bool isCategoryValid(const std::string& category, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return false;
    }

    std::string line;
    std::vector<std::string> categories;
    while (getline(file, line)) {
        std::stringstream ss(line);
        std::string fileCategory;
        getline(ss, fileCategory, '(');
        fileCategory = trim(fileCategory);
        categories.push_back(fileCategory);
    }
    file.close();
    return std::find(categories.begin(), categories.end(), category) != categories.end();
}