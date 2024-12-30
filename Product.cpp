
#include "Product.h"
#include <vector>

using namespace std;

/**
 * @brief Prints and returns the subcategories of a given category from a file.
 * 
 * This function searches for a specified category in a given file and extracts
 * its subcategories. The subcategories are printed to the standard output and
 * also returned as a vector of strings.
 * 
 * @param searchCategory The category to search for in the file.
 * @param Categoriesfile The path to the file containing categories and subcategories.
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

/**
 * @brief Searches for products based on the given criteria.
 * 
 * @param searchTitle The title to search for. If empty, all titles are considered.
 * @param searchCategory The category to search for. If empty, all categories are considered.
 * @param searchSubcategory The subcategory to search for. If empty, all subcategories are considered.
 * @param Productsfile The file containing the product data.
 * @param Categoriesfile The file containing the category data.
 * @return vector<Product> A vector of products that match the search criteria.
 */
vector<Product> Product::searchProducts(const string& searchTitle, const string& searchCategory,
                                        const string& searchSubcategory, const string& Productsfile,
                                        const string& Categoriesfile) const {
  vector<Product> results;
  ifstream file(Productsfile);
  if (!file.is_open()) {
    cerr << "Error: Could not open file " << Productsfile << endl;
    return {};
  }
  if (!searchTitle.empty() && searchCategory.empty() && searchSubcategory.empty()) {
    string line;
    while (getline(file, line)) {
      stringstream ss(line);
      Product product;
      getline(ss, product.title, '@');
      getline(ss, product.description, '@');
      getline(ss, product.category, '@');
      getline(ss, product.subcategory, '@');

      string priceStr;
      getline(ss, priceStr, '@');
      product.price = stod(trim(priceStr));

      getline(ss, product.unit, '@');

      string remainStr;
      getline(ss, remainStr, '@');
      product.remain = stoi(remainStr);
      product.title = trim(product.title);
      product.description = trim(product.description);
      product.category = trim(product.category);
      product.subcategory = trim(product.subcategory);
      product.unit = trim(product.unit);
      product.title = trim(product.title);
      bool matchesTitle =
          searchTitle.empty() || product.getTitle().find(searchTitle) != string::npos;
      if (matchesTitle) {
        results.push_back(product);
      }
    }
  } else if (!searchTitle.empty() && !searchCategory.empty()) {
    string line;
    while (getline(file, line)) {
      stringstream ss(line);
      Product product;
      getline(ss, product.title, '@');
      getline(ss, product.description, '@');
      getline(ss, product.category, '@');
      getline(ss, product.subcategory, '@');

      string priceStr;
      getline(ss, priceStr, '@');
      product.price = stod(trim(priceStr));

      getline(ss, product.unit, '@');

      string remainStr;
      getline(ss, remainStr, '@');
      product.remain = stoi(remainStr);
      product.title = trim(product.title);
      product.description = trim(product.description);
      product.category = trim(product.category);
      product.subcategory = trim(product.subcategory);
      product.unit = trim(product.unit);
      bool matchesTitle =
          searchTitle.empty() || product.getTitle().find(searchTitle) != string::npos;
      bool matchesCategory = searchCategory.empty() || product.getCategory() == searchCategory;
      bool matchesSubcategory =
          searchSubcategory.empty() || product.getSubCategory() == searchSubcategory;
      if (matchesTitle && matchesCategory && matchesSubcategory) {
        results.push_back(product);
      }
    }
  } else if (searchTitle.empty() && !searchCategory.empty() &&
             isCategoryValid(searchCategory, searchSubcategory, Categoriesfile) &&
             searchSubcategory.empty()) {
    vector<string> subcategories = printSubcategories(searchCategory, Categoriesfile);
    file.seekg(0, ios::beg); // Move file pointer to the start
    string line;
    while (getline(file, line)) {
      stringstream ss(line);
      Product product;
      getline(ss, product.title, '@');
      getline(ss, product.description, '@');
      getline(ss, product.category, '@');
      getline(ss, product.subcategory, '@');

      string priceStr;
      getline(ss, priceStr, '@');
      product.price = stod(priceStr);

      getline(ss, product.unit, '@');

      string remainStr;
      getline(ss, remainStr, '@');
      product.remain = stoi(remainStr);
      product.title = trim(product.title);
      product.description = trim(product.description);
      product.category = trim(product.category);
      product.subcategory = trim(product.subcategory);
      product.unit = trim(product.unit);
      bool matchesSubCategory = false;
      vector<string>::iterator iter;
      for(iter=subcategories.begin();iter!=subcategories.end();iter++){
        if(product.getSubCategory() == *iter){
          matchesSubCategory = true;
          break;
        }
      }
      if (matchesSubCategory) {
        results.push_back(product);
        matchesSubCategory = false;
      }
    }// The search is done based on the category and subcategory 
  } else 
    if (searchCategory.empty() && searchSubcategory.empty() && searchTitle.empty()) {
      string line;
      while (getline(file, line)) {
        stringstream ss(line);
        Product product;
        getline(ss, product.title, '@');
        getline(ss, product.description, '@');
        getline(ss, product.category, '@');
        getline(ss, product.subcategory, '@');

        string priceStr;
        getline(ss, priceStr, '@');
        product.price = stod(priceStr);

        getline(ss, product.unit, '@');

        string remainStr;
        getline(ss, remainStr, '@');
        product.remain = stoi(remainStr);
        if (product.remain  == 0 ){
          continue;
        }
        product.title = trim(product.title);
        product.description = trim(product.description);
        product.category = trim(product.category);
        product.subcategory = trim(product.subcategory);
        product.unit = trim(product.unit);
        // check for remaining product quantity before adding to results
        results.push_back(product);
      }
    }
  file.close();
  return results;
}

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

void Product::reduceStock(const std::string& productTitle, const int& newValue,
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
      try {
        int newRemain = newValue;
        remainStr = std::to_string(newRemain);
      } catch (...) {
        std::cerr << "Invalid value for remain." << std::endl;
        return;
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
}
