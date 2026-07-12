#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <unistd.h>

using namespace std;

// Structure that holds product information
struct Product
{
    int id;
    string name;
    string category = "Furniture";
    int quantity;
    double price;
};

// Structure for orders
struct Order
{
    int productId;
    string name;
    int quantity;
    double total;
};

// Vector used to store all product records
vector<Product> products;

// Function Prototypes
void loadData();
void saveData();
void addProduct();
void updateProduct();
void deleteProduct();
void searchProduct();
void displayProducts();
void viewStock();
void placeOrder();
int findProductIndex(int id);

int main()
{
    loadData();

    int choice;

    // Display the Choices
    do
    {
        cout << "\n=====================================\n";
        cout << " INVENTORY & ORDERING SYSTEM\n";
        cout << "=====================================\n";
        cout << "1. Add Product\n";
        cout << "2. Update Product\n";
        cout << "3. Delete Product\n";
        cout << "4. Search Product\n";
        cout << "5. Display All Products\n";
        cout << "6. View Stock\n";
        cout << "7. Place Order\n";
        cout << "8. Exit\n";
        cout << "=====================================\n";

        cout << "Enter choice: ";
        cin >> choice;

        while (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Enter again: ";
            cin >> choice;
        }

        cin.ignore(); // Clear the input buffer

        switch (choice)
        {
        case 1:
            system("cls");
            addProduct();
            break;
        case 2:
            system("cls");
            updateProduct();
            break;
        case 3:
            system("cls");
            deleteProduct();
            break;
        case 4:
            system("cls");
            searchProduct();
            break;
        case 5:
            system("cls");
            displayProducts();
            break;
        case 6:
            system("cls");
            viewStock();
            break;
        case 7:
            system("cls");
            placeOrder();
            break;
        case 8:
            saveData();
            cout << "\nThankyou for using our program!!!\n";
            break;
        default:
            system("cls");
            cout << "======== INVALID CHOICE!!! ==========\n";
        }

    } while (choice != 8);

    return 0;
}

// Save products to file
void saveData()
{
    //create a file and open it
    ofstream file("inventory.txt");

    // Save all products stored in the vector
    for (int i = 0; i < products.size(); i++)
    {
        file << left
             << setw(8) << products[i].id
             << setw(20) << products[i].name
             << setw(20) << products[i].category
             << setw(10) << products[i].quantity
             << setw(10) << fixed << setprecision(2)
             << products[i].price
             << endl;
    }

    file.close();
}

// Load products from file
void loadData()
{
    // Open inventory file for reading
    ifstream file("inventory.txt");

    // Remove existing records before loading
    products.clear();

    // Temporary variable used while reading records
    Product p;

    // Read all product records from the file
    while (file >> p.id >> p.name >> p.category >> p.quantity >> p.price)
    {
        products.push_back(p);
    }

    file.close();
}

// Find product index using ID
int findProductIndex(int id)
{
    for (int i = 0; i < products.size(); i++)
    {
        if (products[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

// Displays all products in the inventory in a tabular format
void displayProducts()
{
    cout << "\n========== PRODUCT LIST ==========\n";

    // Check if inventory is empty
    if (products.empty())
    {
        cout << "No products available.\n";
        return;
    }

    // Display table header
    cout << left
         << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(20) << "Category"
         << setw(10) << "Qty"
         << setw(10) << "Price"
         << endl;

    // Loop through all products and display their details
    for (int i = 0; i < products.size(); i++)
    {
        cout << left
             << setw(10) << products[i].id
             << setw(20) << products[i].name
             << setw(20) << products[i].category
             << setw(10) << products[i].quantity
             << setw(10) << fixed << setprecision(2)
             << products[i].price
             << endl;
    }
}

// Add Product
void addProduct()
{
    cout << "=== Adding Product ===" << endl;
    // Check if inventory already contains 100 products
    if (products.size() >= 100)
    {
        cout << "Inventory is full! Maximum of 100 products only.\n";
        return;
    }

    // Store user input in a temporary product variable
    Product p;

    cout << "Enter Product ID: ";

    if (!(cin >> p.id))
    {
        cout << "Invalid input! Product ID must be a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    //id must be possitive
    if(p.id < 0){
        cout << "Enter a positive integer only: ";
        cin >> p.id;
    }

    // Check for extra characters like 2a
    if (cin.peek() != '\n')
    {   
        cin.ignore(1000, '\n');
        cout << "Invalid input! Product ID must contain numbers only:";
        cin >> p.id;
    }
    
    cin.ignore(); // Clear the input buffer before using getline()

    // Prevent duplicate Product IDs
    if (findProductIndex(p.id) != -1)
    {
        cout << "\nProcessing..."<< endl;
        sleep(1);
        cout << "Product ID already exists!\n";
        return;
    }

    cout << "Enter Name: ";
    getline(cin, p.name);

    cout << "Enter Quantity: ";

    if (!(cin >> p.quantity))
    {
        cout << "Invalid input! Quantity must be a number.\n";

        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    //Validation to prevent negative input
    while(p.quantity <= 0) {
        cout << "Price must be possitive integer only!!!" << endl;
        cout << "Enter quantity:";
        cin >> p.quantity;
    }

    cin.ignore(); //clear input buffer

    cout << "Enter Price: ";

    if (!(cin >> p.price))
    {
        cout << "Invalid input! Price must be a number.\n";

        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    //Validation to prevent negative input
    while(p.price <= 0) {
        cout << "Price must be possitive integer only!!!" << endl;
        cout << "Enter price:";
        cin >> p.price;
    }

    cin.ignore();

    cout << "\n\n====== ITEM SUMMARY ====== " << endl;
    cout << "ID         :   " << p.id << endl;
    cout << "NAME       :   " << p.name << endl;
    cout << "CATEGORY   :   " << p.category << endl;
    cout << "QUANTITY   :   " << p.quantity << endl;
    cout << "PRICE      :   " << p.price << endl;

    char confirmation;
    cout << "\nAre you sure you want to add this item?(y/n): ";
    cin >> confirmation;

    if (tolower(confirmation) != 'y')
    {
        cout << "Exiting..." << endl;
        sleep(1);
        return;
    }

    cout << "\nProcessing..." << endl;
    sleep(1);

    // Add the product to the vector
    products.push_back(p);

    // Save updated inventory to file
    saveData();

    cout << "Product added successfully!\n";
}

// Updates the information of an existing product
void updateProduct()
{
    displayProducts();
    int id;

    // it returns if the products is empty
    if (products.empty())
    {
        return;
    }

    // Ask the user for the Product ID to be updated
    cout << "\nEnter Product ID to update: ";
    if (!(cin >> id))
    {
        cout << "Invalid input! ID must be a number.\n";

        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    if (cin.peek() != '\n')
    {
        cout << "Invalid input! Product ID must contain numbers only.\n";
        cin.ignore(1000, '\n');
        return;
    }

    // Clear the input buffer before using getline()
    cin.ignore();

    // Search for the product and get its index
    int index = findProductIndex(id);

    // Check if the product exists
    if (index == -1)
    {
        cout << "Product not found!\n";
        return;
    }

    // Update the current data
    cout << "Enter new name: ";
    getline(cin, products[index].name);

    cout << "Enter new quantity: ";
    if (!(cin >> products[index].quantity))
    {
        cout << "Invalid input! Quantity must be a number.\n";

        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
     //Validation to prevent negative input
     while(products[index].quantity <= 0) {
        cout << "Price must be possitive integer only!!!" << endl;
        cout << "Enter quantity:";
        cin >> products[index].quantity ;
    }

    cin.ignore();

    cout << "Enter new price: ";
    if (!(cin >> products[index].price))
    {
        cout << "Invalid input! Price must be a number.\n";

        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    //Validation to prevent negative input
     while(products[index].price <= 0) {
        cout << "Price must be possitive integer only!!!" << endl;
        cout << "Enter quantity:";
        cin >> products[index].price ;
    }
    cin.ignore();

    cout << "\n\n====== UPDATE SUMMARY ====== " << endl;
    cout << "ID         :   " << products[index].id << endl;
    cout << "NAME       :   " << products[index].name << endl;
    cout << "CATEGORY   :   " << products[index].category << endl;
    cout << "QUANTITY   :   " << products[index].quantity << endl;
    cout << "PRICE      :   " << products[index].price << endl;

    char confirmation;
    cout << "\nAre you sure you want to update this item?(y/n): ";
    cin >> confirmation;

    if (tolower(confirmation) != 'y')
    {
        cout << "Exiting..." << endl;
        sleep(1);
        return;
    }

    cout << "\nProcessing..." << endl;
    sleep(1);

    // Save the updated inventory to the file
    saveData();

    cout << "Product updated successfully!\n";
}

// Deletes a product record from the inventory
void deleteProduct()
{
    displayProducts();
    int id;

    // it returns if the products is empty
    if (products.empty())
    {
        return;
    }

    // Ask the user for the Product ID to delete
    cout << "\nEnter Product ID to delete: ";
    cin >> id;

    // Search for the product and get its index
    int index = findProductIndex(id);

    // Check if the product exists
    if (index == -1)
    {
        cout << "Product not found!\n";
        return;
    }

    char confirmation;
    cout << "\nAre you sure you want to delete this item?(y/n): ";
    cin >> confirmation;

    if (tolower(confirmation) != 'y')
    {
        cout << "Exiting..." << endl;
        sleep(1);
        return;
    }

    cout << "\nProcessing..." << endl;
    sleep(1);

    // Remove the selected product from the vector
    products.erase(products.begin() + index);

    // Save the updated inventory to the file
    saveData();

    cout << "Product deleted successfully!\n";
}

// Searches and displays a specific product using its Product ID
void searchProduct()
{
    int id;
    // it returns if the products is empty
    if (products.empty())
    {
        displayProducts();
        return;
    }

    cout << "====== SEARCH PRODUCT ====== " << endl;
    // Ask the user for the Product ID to search
    cout << "Enter Product ID: ";
    if (!(cin >> id))
    {
        cout << "Invalid input! ID must be a number.\n";

        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    cin.ignore();// clear input buffer

    // Search for the product and get its index
    int index = findProductIndex(id);

    // Check if the product exists
    if (index == -1)
    {
        cout << "Product not found!\n";
        return;
    }

    cout << "\nProcessing..." << endl;
    sleep(1);

    // Display the product information
    cout << "\n--- PRODUCT FOUND ---\n";
    cout << "ID: " << products[index].id << endl;
    cout << "Name: " << products[index].name << endl;
    cout << "Category: " << products[index].category << endl;
    cout << "Quantity: " << products[index].quantity << endl;
    cout << "Price: " << fixed << setprecision(2)
         << products[index].price << endl;
}


// Displays only the stock quantities of each product
void viewStock()
{
    cout << "\n========= STOCK MONITORING =========\n";

    // Check if inventory is empty
    if (products.empty())
    {
        cout << "No products available.\n";
        return;
    }

    // Loop through products and display stock levels
    cout << left
         << setw(10) << "ID"
         << setw(25) << "Product Name"
         << setw(15) << "Stock"
         << endl;

    cout << string(50, '-') << endl;

    for (int i = 0; i < products.size(); i++)
    {
        cout << left
             << setw(10) << products[i].id
             << setw(25) << products[i].name
             << setw(15) << to_string(products[i].quantity) + "pcs"
             << endl;
    }
}

// Processes customer orders and updates inventory
void placeOrder()
{
    displayProducts();
    int id, qty;

    if (products.empty())
    {
        return;
    }

    // Ask user for product ID
    cout << "\nEnter Product ID: ";
    if (!(cin >> id))
    {
        cout << "Invalid input! ID must be a number.\n";

        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    cin.ignore(); // clear input buffer

    // Find product index in the vector
    int index = findProductIndex(id);

    // Validate if product exists
    if (index == -1)
    {
        cout << "Product not found!\n";
        return;
    }

    // Ask for quantity to order
    cout << "Enter Quantity: ";
    if (!(cin >> qty))
    {
        cout << "Invalid input! Quantity must be a number.\n";

        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    cin.ignore(); // clear input buffer

    // Validate quantity input
    if (qty <= 0)
    {
        cout << "Invalid quantity!\n";
        return;
    }

    // Check if enough stock is available
    if (qty > products[index].quantity)
    {
        cout << "Not enough stock!\n";
        return;
    }

    cout << "\n\n===== ORDER SUMMARY ===== " << endl;
    cout << "ID:    " << products[index].id << endl;
    cout << "ITEM:  " << products[index].name << endl;
    cout << "QTY:    " << qty << endl;
    cout << "Total purchase: " << qty * products[index].price << endl;

    char choice; // confirmation
    cout << "\nAre you sure you want to proceed?(y/n): ";
    cin >> choice;

    if (tolower(choice) != 'y')
    {
        cout << "Exiting..." << endl;
        sleep(1);
        return;
    }

    cout << "\nProcessing..." << endl;
    sleep(1);
    // Compute total price of the order
    double total = qty * products[index].price;

    // Deduct ordered quantity from inventory
    products[index].quantity -= qty;

    // Save updated inventory to file
    saveData();

    // Save order receipt to orders.txt file
    // Save order receipt to orders.txt file
    ofstream receipt("orders.txt", ios::app);

    receipt << "\n========================================\n";
    receipt << "              ORDER RECEIPT\n";
    receipt << "========================================\n";
    receipt << left
            << setw(15) << "Product ID" << ": "
            << products[index].id << endl;

    receipt << left
            << setw(15) << "Product Name" << ": "
            << products[index].name << endl;

    receipt << left
            << setw(15) << "Quantity" << ": "
            << qty << endl;

    receipt << left
            << setw(15) << "Product Price" << ": "
            << fixed << setprecision(2)
            << products[index].price << endl;

    receipt << left
            << setw(15) << "Total Amount" << ": "
            << total << endl;

    receipt << "========================================\n";
    receipt << "      THANK YOU FOR YOUR PURCHASE!\n";
    receipt << "========================================\n";

    receipt.close();

    // Display confirmation message
    cout << "\nORDER SUCCESSFUL!\n";
    cout << "Total Amount: "
         << fixed << setprecision(2)
         << total << endl;
}