
#include "Product.h"
#include <vector>

using namespace std;

/**
 * @brief Prints and returns the subcategories of a given category from a file.
 *
 * This function searches for a specified category within a file and extracts
 * its subcategories. The subcategories are printed to the standard output and
 * also returned as a vector of strings.
 *
 * @param searchCategory The category to search for within the file.
 * @param Categoriesfile The path to the file containing categories and their subcategories.
 * @return A vector of strings containing the subcategories of the specified category.
 */
vector<string> Product::printSubcategories(const string& searchCategory, const string& Categoriesfile) const {
  ifstream fileC(Categoriesfile);
  vector <string>Sub;
  if (!fileC.is_open()) {
    cerr << "Error: Could not open file " << Categoriesfile << endl;
    return {};
  }
  string line;
  while (getline(fileC, line)) {
    size_t it = line.find(searchCategory);
    if (it != string::npos) {
      size_t pos = line.find('(');
      if (pos != string::npos) {
        string subcategories = line.substr(pos + 1, line.find(')') - pos - 1);
        stringstream ss(subcategories);
        string subcategory;
        while (getline(ss, subcategory, '@')) {
          cout << trim(subcategory) << " ";
          Sub.push_back(trim(subcategory)); 
        }
      }
    }
  }
  cout << endl;
  fileC.close();
  return Sub;
}

// searches for products in a file
/**
 * @brief Searches for products based on the provided criteria.
 *
 * This function searches for products in the specified file based on the given search criteria.
 * It supports searching by title, category, and subcategory. The search results are filtered
 * based on the provided criteria and returned as a vector of Product objects.
 *
 * @param searchTitle The title to search for. If empty, the title is not used as a search criterion.
 * @param searchCategory The category to search for. If empty, the category is not used as a search criterion.
 * @param searchSubcategory The subcategory to search for. If empty, the subcategory is not used as a search criterion.
 * @param Productsfile The file path of the products file to search in.
 * @param Categoriesfile The file path of the categories file to validate categories and subcategories.
 * @return A vector of Product objects that match the search criteria.
 *
 * The function performs the following steps:
 * 1. Opens the products file for reading. If the file cannot be opened, an error message is printed and an empty vector is returned.
 * 2. If only the title is provided, it searches for products with matching titles.
 * 3. If both title and category are provided, it searches for products with matching titles and categories.
 * 4. If only the category is provided and it is valid, it searches for products with matching subcategories within the category.
 * 5. If no search criteria are provided, it returns all products with a remaining quantity greater than zero.
 * 6. For each matching product, it trims the fields and adds the product to the results vector.
 * 7. Closes the products file and returns the results vector.
 */
vector<Product> Product::searchProducts(const string& searchTitle, const string& searchCategory,
                                        const string& searchSubcategory, const string& Productsfile,
                                        const string& Categoriesfile) const {
  vector<Product> results; //vector to store search results
  ifstream file(Productsfile); //open the products file for reading
  if (!file.is_open()) { //check if the file could be opened successfully
    cerr << "Error: Could not open file " << Productsfile << endl;
    return {}; //return an empty vector if the file cannot be opened
  }
  //search by title only
  if (!searchTitle.empty() && searchCategory.empty() && searchSubcategory.empty()) {
    string line; //variable to store each line from the file
    while (getline(file, line)) { //read each line of the file
      stringstream ss(line); //use stringstream to process the line
      Product product; //create a Product object to populate
      getline(ss, product.title, '@'); //extract the title
      getline(ss, product.description, '@'); //extract the description
      getline(ss, product.category, '@'); //extract the category
      getline(ss, product.subcategory, '@'); //extract the subcategory
      string priceStr;
      getline(ss, priceStr, '@'); //extract and trim the price
      product.price = stod(trim(priceStr)); //convert the price to double
      getline(ss, product.unit, '@'); //extract the unit of measurement
      string remainStr;
      getline(ss, remainStr, '@'); //extract and convert remaining quantity
      product.remain = stoi(remainStr);
      //trim all product attributes to remove extra spaces
      product.title = trim(product.title);
      product.description = trim(product.description);
      product.category = trim(product.category);
      product.subcategory = trim(product.subcategory);
      product.unit = trim(product.unit);
      //check if the product title matches the search term
      bool matchesTitle = !product.getTitle().compare(searchTitle);
      if (matchesTitle) {
        results.push_back(product); //add the product to the results if it matches
      }
    }
  } 
  //search by title and category
  else if (!searchTitle.empty() && !searchCategory.empty()) {
    string line; //variable to store each line from the file
    while (getline(file, line)) { //read each line of the file
      stringstream ss(line); //use stringstream to process the line
      Product product; //create a Product object to populate
      getline(ss, product.title, '@'); //extract the title
      getline(ss, product.description, '@'); //extract the description
      getline(ss, product.category, '@'); //extract the category
      getline(ss, product.subcategory, '@'); //extract the subcategory
      string priceStr;
      getline(ss, priceStr, '@'); //extract and convert the price
      product.price = stod(trim(priceStr)); //convert price to double
      getline(ss, product.unit, '@'); //extract the unit of measurement
      string remainStr;
      getline(ss, remainStr, '@'); //extract and convert remaining quantity
      product.remain = stoi(remainStr);
      //trim all product attributes to remove extra spaces
      product.title = trim(product.title);
      product.description = trim(product.description);
      product.category = trim(product.category);
      product.subcategory = trim(product.subcategory);
      product.unit = trim(product.unit);

      //check if the product matches title, category, and subcategory
      bool matchesTitle = searchTitle.empty() || product.getTitle().find(searchTitle) != string::npos;
      bool matchesCategory = searchCategory.empty() || product.getCategory() == searchCategory;
      bool matchesSubcategory = searchSubcategory.empty() || product.getSubCategory() == searchSubcategory;

      if (matchesTitle && matchesCategory && matchesSubcategory) {
        results.push_back(product); //add the product to results if it matches
      }
    }
  } 
  //search by category and subcategories
  else if (searchTitle.empty() && !searchCategory.empty() &&
             isCategoryValid(searchCategory, searchSubcategory, Categoriesfile) &&
             searchSubcategory.empty()) {
    vector<string> subcategories = printSubcategories(searchCategory, Categoriesfile); //get all subcategories of the category
    file.seekg(0, ios::beg); //reset file pointer to the beginning
    string line; //variable to store each line from the file
    while (getline(file, line)) { //read each line of the file
      stringstream ss(line); //use stringstream to process the line
      Product product; //create a Product object to populate
      getline(ss, product.title, '@'); //extract the title
      getline(ss, product.description, '@'); //extract the description
      getline(ss, product.category, '@'); //extract the category
      getline(ss, product.subcategory, '@'); //extract the subcategory

      string priceStr;
      getline(ss, priceStr, '@'); //extract and convert the price
      product.price = stod(priceStr); //convert price to double

      getline(ss, product.unit, '@'); //extract the unit of measurement

      string remainStr;
      getline(ss, remainStr, '@'); //extract and convert remaining quantity
      product.remain = stoi(remainStr);

      //trim all product attributes to remove extra spaces
      product.title = trim(product.title);
      product.description = trim(product.description);
      product.category = trim(product.category);
      product.subcategory = trim(product.subcategory);
      product.unit = trim(product.unit);

      //check if the product matches any of the subcategories
      bool matchesSubCategory = false;
      vector<string>::iterator iter;
      for(iter = subcategories.begin(); iter != subcategories.end(); iter++){
        if(product.getSubCategory() == *iter){
          matchesSubCategory = true; //set the match flag if subcategory matches
          break;
        }
      }
      if (matchesSubCategory) {
        results.push_back(product); //add the product to results if subcategory matches
        matchesSubCategory = false;
      }
    }
  } 
  //search all products and exclude those with zero remaining quantity
  else if (searchCategory.empty() && searchSubcategory.empty() && searchTitle.empty()) {
    string line; //variable to store each line from the file
    while (getline(file, line)) { //read each line of the file
      stringstream ss(line); //use stringstream to process the line
      Product product; //create a Product object to populate
      getline(ss, product.title, '@'); //extract the title
      getline(ss, product.description, '@'); //extract the description
      getline(ss, product.category, '@'); //extract the category
      getline(ss, product.subcategory, '@'); //extract the subcategory

      string priceStr;
      getline(ss, priceStr, '@'); //extract and convert the price
      product.price = stod(priceStr); //convert price to double

      getline(ss, product.unit, '@'); //extract the unit of measurement

      string remainStr;
      getline(ss, remainStr, '@'); //extract and convert remaining quantity
      product.remain = stoi(remainStr);

      if (product.remain == 0) { //skip products with zero remaining quantity
        continue;
      }

      //trim all product attributes to remove extra spaces
      product.title = trim(product.title);
      product.description = trim(product.description);
      product.category = trim(product.category);
      product.subcategory = trim(product.subcategory);
      product.unit = trim(product.unit);

      results.push_back(product); //add the product to results
    }
  }
  file.close(); //close the products file after reading
  return results; //return the search results
}


/**
 * @brief Checks if the given category and subcategory are valid by searching in the specified file.
 *
 * This function opens the specified file and searches for the given category. If the category is found,
 * it further checks for the subcategory if provided. The function returns different values based on the
 * presence of the category and subcategory in the file.
 *
 * @param searchCategory The category to search for in the file.
 * @param searchSubcategory The subcategory to search for within the found category. If empty, only the category is checked.
 * @param filename The name of the file to search in.
 * @return int Returns 0 if the file could not be opened or the category is not found.
 *             Returns 1 if the category is found but the subcategory is not provided or not found.
 *             Returns 2 if both the category and subcategory are found.
 */
int Product::isCategoryValid(const string& searchCategory, const string& searchSubcategory,
                             const string& filename) const {
  ifstream file(filename);
  if (!file.is_open()) {
    cerr << "Error: Could not open file " << filename << endl;
    return 0;
  }

  string line;
  while (getline(file, line)) {
    size_t it = line.find(searchCategory);
    if (it != string::npos) {
      if (searchSubcategory.empty()) {
        file.close();
        return 1;
      }
      if (line.find(searchSubcategory) != string::npos) {
        file.close();
        return 2;
      }
      file.close();
      return 1;
    }
  }
  file.close();
  return 0;
}

/**
 * @brief Reduces the stock of a product in the inventory file.
 *
 * This function reads the inventory file, searches for the product with the given title,
 * updates its remaining stock value, and writes the updated information back to the file.
 *
 * @param productTitle The title of the product whose stock is to be reduced.
 * @param newValue The new stock value to be set for the product.
 * @param filename The path to the inventory file.
 *
 * The function performs the following steps:
 * 1. Opens the inventory file for reading.
 * 2. Reads each line of the file and parses the product information.
 * 3. Searches for the product with the given title.
 * 4. If the product is found, updates its remaining stock value.
 * 5. Writes the updated product information back to the file.
 * 6. If the product is not found, prints an error message.
 * 7. If the file cannot be opened for reading or writing, prints an error message.
 */
void Product::reduceStock(const std::string& productTitle, const int& newValue,
                          const std::string& filename) {
  std::vector<std::string> lines;  // vector to store the lines of the file
  std::string line;                // string to store the current line
  std::ifstream file(filename);    // open the file for reading

  if (!file.is_open()) { // check if the file opened successfully
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return; // exit if the file cannot be opened
  }

  bool productFound = false; // flag to track if the product was found
  // process each line in the file
  while (std::getline(file, line)) {
    std::stringstream ss(line);  // use stringstream to extract fields sequentially
    std::string title, description, category, subcategory, priceStr, unit, remainStr;
    // extract the fields of the product from the line
    std::getline(ss, title, '@');
    title = trim(title); // trim leading and trailing whitespaces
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
    // check if the current product matches the target title
    if (title == trim(productTitle)) {
      productFound = true; // set flag if product is found
      try {
        int newRemain = newValue; // assign the new remain value
        remainStr = std::to_string(newRemain); // update the remain field
      } catch (...) { // handle any unexpected errors
        std::cerr << "Invalid value for remain." << std::endl;
        return;
      }
      // reconstruct the line with updated remain value
      line = title + " @ " + description + " @ " + category + " @ " + subcategory + " @ " +
             priceStr + " @ " + unit + " @ " + remainStr;
    }
    lines.push_back(line); // add the line to the vector
  }
  file.close(); // close the input file
  if (!productFound) { // check if the product was not found
    std::cerr << "Error: Product with title \"" << productTitle << "\" not found." << std::endl;
    return; // exit if the product does not exist
  }
  std::ofstream outFile(filename); // open the file for writing
  if (!outFile.is_open()) { // check if the file opened successfully
    std::cerr << "Error: Could not write to file " << filename << std::endl;
    return; // exit if the file cannot be opened for writing
  }
  // write the updated lines back to the file
  for (const auto& updatedLine : lines) {
    outFile << updatedLine << std::endl;
  }
  outFile.close(); // close the output file
}
