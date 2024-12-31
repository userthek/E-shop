#include "User.h"
#include "Admin.h"
#include "Customer.h"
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
 * @return true if the username and password are valid, false otherwise.
 */
bool validateUser(const std::string& username, const std::string& password, bool& isAdmin,
                  const std::string& filename) {
  std::ifstream file(filename); //open the file containing user data
  if (!file.is_open()) { //check if the file opened successfully
    std::cerr << "Error: Could not open file files/users.txt" << std::endl;
    return false; //exit if the file cannot be opened
  }

  std::string line, fileUsername, filePassword; //variables to store user data
  int fileIsAdmin; //variable to store the admin flag
  while (std::getline(file, line)) { //read each line from the file
    std::stringstream ss(line); //use stringstream to process the line
    std::getline(ss, fileUsername, ','); //extract the username from the line
    std::getline(ss, filePassword, ','); //extract the password from the line
    ss >> fileIsAdmin; //extract the admin flag and convert it to an integer

    //validate if the username and password match the input
    if (fileUsername == username && filePassword == password) {
      isAdmin = (fileIsAdmin == 1); //set isAdmin flag based on the admin flag in the file
      return true; //return true if validation is successful
    }
  }
  return false; //return false if no matching username and password are found
}


/**
 * @brief Logs in a user by validating the username and password.
 *
 * @param username The username of the user attempting to log in.
 * @param password The password of the user attempting to log in.
 * @param filename The filename containing user credentials.
 * @return true if the user is an admin, false otherwise.
 * @throws std::runtime_error if the login fails due to invalid username or password.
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
 * If the username does not exist, it appends the new user's details to the file.
 *
 * @param username The username of the new user.
 * @param password The password of the new user.
 * @param isAdmin A boolean indicating if the new user is an admin (true) or a customer (false).
 * @param filename The name of the file where user data is stored.
 * @return true if the user was successfully registered, false otherwise.
 */
bool User::registerUser(const std::string& username, const std::string& password, bool isAdmin,
                        const std::string& filename) {
  std::ifstream file(filename); //open the file containing user data

  if (!file.is_open()) { //check if the file opened successfully
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return false; //exit if the file cannot be opened
  }

  std::string line; //variable to store each line from the file
  while (std::getline(file, line)) { //read each line from the file
    if (line.empty()) {
      continue; //skip empty lines
    }
    std::stringstream ss(line); //use stringstream to process the line
    std::string fileUsername;
    getline(ss, fileUsername, ','); //extract the username from the line

    if (fileUsername == username) { //check if the username already exists
      std::cout << "Username already exists. Please choose a different username.\n";
      return false; //return false if the username exists
    }
  }

  //add the new user to the file
  std::ofstream file2(filename, std::ios_base::app); //open the file in append mode
  if (!file2.is_open()) { //check if the file opened successfully
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return false; //exit if the file cannot be opened
  }
  if (isAdmin) { //check if the user is an admin
    file2 << username << "," << password << "," << 1 << "\n"; //write admin user details to the file
  } else { //user is a customer
    file2 << username << "," << password << "," << 0 << "\n"; //write customer user details to the file
  }
  file2.close(); //close the file after writing
  std::cout << "Thanks for signing up! You are automatically logged-in as " << username << ".\n";
  return true; //return true to indicate successful registration
}

/**
 * @brief Checks if a given subcategory is valid for a specified category.
 * 
 * This function reads a file containing category data and verifies if the provided
 * subcategory exists within the specified category.
 * 
 * @param category The category to check against.
 * @param subcategory The subcategory to validate.
 * @param filename The path to the file containing category and subcategory data.
 * @return true if the subcategory is valid for the given category, false otherwise.
 */
bool isSubcategoryValid(const std::string& category, const std::string& subcategory, const std::string& filename) {
  std::ifstream subcategoryFile(filename); //open the file containing category data
  if (!subcategoryFile.is_open()) { //check if the file opened successfully
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return false; //exit if the file cannot be opened
  }

  std::string line; //variable to store each line from the file
  std::vector<std::string> subcategories_vec; //vector to store subcategories
  while (std::getline(subcategoryFile, line)) { //read each line from the file
    std::stringstream ss(line); //use stringstream to process the line
    std::string fileCategory;
    std::getline(ss, fileCategory, '('); //extract the category from the line
    fileCategory = trim(fileCategory); //trim the category string

    if (fileCategory == category) { //check if the current category matches the input category
      std::string subcategories;
      std::getline(ss, subcategories, ')'); //extract the subcategories
      std::stringstream subcategoryStream(subcategories); //use stringstream to process subcategories

      while (std::getline(subcategoryStream, line, '@')) { //extract each subcategory
        line = trim(line); //trim the subcategory string
        subcategories_vec.push_back(line); //add the subcategory to the vector
      }
      break; //exit loop after finding the category
    }
  }
  subcategoryFile.close(); //close the file after processing

  //check if the subcategory is in the list of valid subcategories
  return std::find(subcategories_vec.begin(), subcategories_vec.end(), subcategory) != subcategories_vec.end();
}


/**
 * @brief Checks if a given category is valid by searching for it in a specified file.
 *
 * This function opens the specified file and reads its contents line by line.
 * Each line is expected to contain a category name followed by an opening parenthesis.
 * The function trims the category name and stores it in a vector.
 * It then checks if the provided category exists in the vector of categories.
 *
 * @param category The category to be validated.
 * @param filename The name of the file containing the list of valid categories.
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

    // Check if the category is in the list
    return std::find(categories.begin(), categories.end(), category) != categories.end();
}

/**
 * @brief Handles user login and registration for the e-shop application.
 *
 * This function prompts the user to either login or register. Depending on the user's choice,
 * it will either validate the user's credentials or register a new user. If the user is an admin,
 * they will be presented with the admin menu. If the user is a customer, they will be presented
 * with the customer menu.
 *
 * @param productsFile The file path to the products data file.
 * @param usersFile The file path to the users data file.
 * @param categoriesFile The file path to the categories data file.
 * @return int Returns 0 upon successful completion.
 *
 * @details
 * - If the user chooses to login, they will be prompted to enter their username and password.
 *   The function will then validate the credentials and display the appropriate menu based on
 *   the user's role (admin or customer).
 * - If the user chooses to register, they will be prompted to enter their username, password,
 *   and whether they are an admin user. The function will then register the user and display
 *   the appropriate menu based on the user's role.
 * - The function uses a loop to continuously prompt the user for actions until they choose to exit.
 * - Error messages are displayed if there are issues with login or registration.
 */
int Connection(const string& productsFile, const string& usersFile, const string& categoriesFile) {
  std::string username, password, isAdmin; //variables to store user input
  std::cout << "Welcome to the e-shop!!!\n";
  std::cout << "Do you want to login or register? (enter option): ";
  std::string option; //variable to store user's choice (login/register)
  std::cin >> option;
  int returnValue = 0; //variable to track menu return status
  
  if (option == "login") {
    //handle login process
    std::cout << "Please enter your username: ";
    std::cin >> username; //read username

    std::cout << "Please enter your password: ";
    std::cin >> password; //read password

    try { //try block to handle potential runtime errors during login
      //call login function to validate credentials
      bool isAdmin = login(username, password, usersFile);
      if (isAdmin) { //if user is an admin
        Admin admin(username, password); //create an Admin object
        returnValue = admin.displayMenu(productsFile, categoriesFile, usersFile); //display admin menu
        while (returnValue) { //reconnect if menu returns logout option
          returnValue = Connection(productsFile, usersFile, categoriesFile);
        }
      } else { //if user is a customer
        Customer customer(username, password); //create a Customer object
        returnValue = customer.DisplayMenu(productsFile, categoriesFile, usersFile); //display customer menu
        while (returnValue) { //reconnect if menu returns logout option
          returnValue = Connection(productsFile, usersFile, categoriesFile);
        }
      }
    } catch (const std::runtime_error& e) { //catch runtime errors during login
      std::cerr << e.what() << std::endl; //display error message
    }
  } else if (option == "register") {
    //handle registration process
    std::cout << "Please enter your username: ";
    std::cin >> username; //read username

    std::cout << "Please enter your password: ";
    std::cin >> password; //read password

    std::cout << "Are you an admin user? (Y/N): ";
    std::cin >> isAdmin; //read admin status input

    if (toupper(isAdmin[0]) == 'Y') { //check if the user wants to register as an admin
      Admin admin(username, password); //create an Admin object
      if (!admin.registerUser(username, password, true, usersFile)) { //attempt to register admin
        return 0; //exit if registration fails
      }
      returnValue = admin.displayMenu(productsFile, usersFile, categoriesFile); //display admin menu
      while (returnValue) { //reconnect if menu returns logout option
        returnValue = Connection(productsFile, usersFile, categoriesFile);
      }
    } else if (toupper(isAdmin[0]) == 'N') { //check if the user wants to register as a customer
      Customer customer(username, password); //create a Customer object
      if (!customer.registerUser(username, password, false, usersFile)) { //attempt to register customer
        return 0; //exit if registration fails
      }
      returnValue = customer.DisplayMenu(productsFile, categoriesFile, usersFile); //display customer menu
      while (returnValue) { //reconnect if menu returns logout option
        returnValue = Connection(productsFile, usersFile, categoriesFile);
      }
    }
  }
  return 0; //exit application if neither login nor registration is successful
}
