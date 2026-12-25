#include <iostream>
#include <iomanip>
#include <cmath> // std::ceil used when rounding printing prices
#include <windows.h> //for colour
#include <string>
#include <vector>
#include <cctype>
#include <conio.h>  // for _getch()
#include <ctime>
#include <sstream>
using namespace std;

struct Member {             // Structure to store member information
    string name = "";
    string phone = "";
};

struct OrderItem {         // Structure for individual order items
    string serviceName = "";
    string description = "";
    int quantity = 0;
    double unitPrice = 0.0;
    double totalPrice = 0.0;
};

struct OrderDetails {      // Structure for complete order details
    string customerName = "Guest";
    string phone = "";
    string deliveryAddress = "";
    double totalAmount = 0.0;
    double discountPercent = 0.0;
    double memberDiscountPercent = 0.0;
    double minimumSpendDiscountPercent = 0.0;
    double discountAmount = 0.0;
    double finalAmount = 0.0;
    string paymentMethod = "";
    bool isMember = false;
    string date = "";

    vector<OrderItem> items; // List of items in the order
};

// Use the same tax-inclusive discount basis on every checkout screen.
static void calculateOrderTotals(OrderDetails& order) {
    order.discountPercent = order.memberDiscountPercent + order.minimumSpendDiscountPercent;
    const double subtotalWithTax = order.totalAmount * 1.06;
    order.discountAmount = subtotalWithTax * (order.discountPercent / 100.0);
    order.finalAmount = subtotalWithTax - order.discountAmount;
}

static void displayDiscountBreakdown(const OrderDetails& order) {
    cout << fixed << setprecision(2);
    cout << "Membership Discount\t: " << order.memberDiscountPercent << "%" << endl;
    cout << "Minimum Spend Discount: " << order.minimumSpendDiscountPercent << "%" << endl;
    cout << "Total Discount\t: " << order.discountPercent << "%" << endl;
    cout << "Discount Amount\t: RM " << order.discountAmount << endl;
}

struct CartItem {           // Structure for shopping cart items
    string serviceName = "";
    string description = "";
    int quantity = 0;
    double unitPrice = 0.0;
    double totalPrice = 0.0;
};

struct order {              // Structure for order history
    int orderId = 0;
    vector<OrderItem> items;
    double totalAmount = 0.0;
    double discountAmount = 0.0;
    double finalAmount = 0.0;
    string customerName = "";
    string paymentMethod = "";
    string date = "";
};

struct Material {       // Structure for inventory materials
    string name = "";
    int stock = 0;      // current quantity
    int minLevel = 10;  // minimum stock before warning
};

Material materials[14] = {        // Initialize material inventory with default values
    {"Paper", 500, 50},          // Material for Document printing
    {"Book" , 300, 50},           // Material for Book printing
    {"Photo", 100, 20},           // Material for Photo printing
    {"ID Card", 100, 20},         // Material for ID Card printing
    {"Business Card", 150, 30},   // Material for Business Cards
    {"Sticker", 150, 30},         // Material for Stickers
    {"Flyer", 200, 50},           // Material for Flyers
    {"Banner", 50, 10},           // Material for Banners
    {"Name Tag", 80, 20},         // Material for Name Tags
    {"T-Shirt", 60, 10},          // Material for T-Shirts
    {"Tote Bag", 40, 5},          // Material for Tote Bags
    {"Invitation Card", 120, 20}, // Material for Invitation Cards
    {"Money Packet", 200, 50},    // Material for Money Packets
    {"Envelope", 300, 50},        // Material for Envelopes
};

// Function prototypes for description generation
string documentDesc(int type, int mode, int size, int quality, int side,
    string typeOpt[], string modeOpt[], string sizeOpt[],
    string qualityOpt[], string sideOpt[]);

string bookDesc(int type, int orientation, int size, int quality, int pages,
    string typeOpt[], string orientationOpt[], string sizeOpt[],
    string qualityOpt[]);

string photoDesc(int type, int size, string typeOpt[], string sizeOpt[]);

string idCardDesc(int type, int side, string typeOpt[], string sideOpt[]);

string businessCardDesc(int material, int corner, int side,
    string materialOpt[], string cornerOpt[], string sideOpt[]);

string stickerDesc(int material, int size, int shape,
    string materialOpt[], string sizeOpt[], string shapeOpt[]);

string flyerDesc(int material, int size, int side,
    string materialOpt[], string sizeOpt[], string sideOpt[]);

string bannerDesc(int material, int size, int finishing,
    string materialOpt[], string sizeOpt[], string finishingOpt[]);

string nameTagDesc(int size, int color, int attachment,
    string sizeOpt[], string colorOpt[], string attachOpt[]);

string tShirtDesc(int size, int color, int type,
    string sizeOpt[], string colorOpt[], string typeOpt[]);

string toteBagDesc(int size, int material,
    string sizeOpt[], string materialOpt[]);

string invitationCardDesc(int size, int material, int side, int edge,
    string sizeOpt[], string materialOpt[], string sideOpt[], string edgeOpt[]);

string moneyPacketDesc(int size, int material,
    string sizeOpt[], string materialOpt[]);

string envelopeDesc(int size, int material, int window,
    string sizeOpt[], string materialOpt[], string windowOpt[]);

// Function prototypes for system operations
void setColor(int color); // Set console text color
void printLogo(); // Display shop logo
int staffVerify(); // Staff login verification
int mainMenu(); // Main customer menu (return 0 = error, 1 = success, -1 = cancel

// Service functions
int documentPrinting(); // use int instead of void so we can know what happened (hv return value)
int bookPrinting();
int photoIdOption();
int photo();
int idCard();
int businessOption();
int businessCard();
int sticker();
int flyer();
int banner();
int nameTag();
int customMerchOption();
int tShirt();
int toteBag();
int eventGiftOption();
int invitationCard();
int moneyPacket();
int envelope();

// Inventory management functions
void checkStockWarnings(); // Check for low stock items
bool checkStockAvailability(); // Verify stock for current cart
void updateMaterialStock(const string& serviceName, int quantity); // Update inventory after sale

// Cart management functions
int displayCart(); // Show cart contents
int viewCart(); // View and manage cart
int checkout(); // Process order checkout

// Member management functions
void initializeMembers(); // Pre-load some members for testing
bool ValidPhone(const string& phone); // Validate phone number format
int verifyMember(const vector<Member>& members, const string& phone); // Check if phone belongs to member
int processCustomer(vector<Member>& members, OrderDetails& order); // Handle customer info and discounts

// Payment processing functions
int paymentMethod(OrderDetails& order); // Select payment method
int eWalletPayment(OrderDetails& order); // Process eWallet payment
int onlineBanking(OrderDetails& order); // Process online banking
int cardPayment(OrderDetails& order); // Process card payment
void deliveryAddress(OrderDetails& order); // Get delivery address
void displayReceipt(OrderDetails& order); // Generate and display receipt

// Order management functions
void orderHistory(); // View order history
void staffMenu(); // Staff management menu
void salesreport(); // Generate sales reports
void generateAllSalesReport();
void generateDailySalesReport();
void stockControl(); // Manage inventory stock

// Utility function
void pressAnyKeyToBack(); // Wait for key press to continue

string getCurrentDate() {
    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now); 
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", &ltm);
    return string(buffer);
}
// Generate description for each service options
string documentDesc(int type, int mode, int size, int quality, int side,
    string typeOpt[], string modeOpt[], string sizeOpt[],
    string qualityOpt[], string sideOpt[])
{
    string desc = sizeOpt[size - 1] + " | "
        + typeOpt[type - 1] + " | "
        + sideOpt[side - 1] + " | "
        + qualityOpt[quality - 1] + " | "
        + modeOpt[mode - 1];
    return desc;
}

string bookDesc(int type, int orientation, int size, int quality, int pages,
    string typeOpt[], string orientationOpt[], string sizeOpt[],
    string qualityOpt[])
{
    string desc = sizeOpt[size - 1] + " | "
        + typeOpt[type - 1] + " | "
        + orientationOpt[orientation - 1] + " | "
        + qualityOpt[quality - 1] + " | "
        + to_string(pages) + " pages";
    return desc;
}

string photoDesc(int type, int size, string typeOpt[], string sizeOpt[])
{
    string desc = sizeOpt[size - 1] + " | "
        + typeOpt[type - 1];
    return desc;
}

string idCardDesc(int type, int side, string typeOpt[], string sideOpt[])
{
    string desc = typeOpt[type - 1] + " | "
        + sideOpt[side - 1] + " | "
        + "86x54mm";
    return desc;
}

string businessCardDesc(int material, int corner, int side,
    string materialOpt[], string cornerOpt[], string sideOpt[])
{
    string desc = materialOpt[material - 1] + " | "
        + cornerOpt[corner - 1] + " | "
        + sideOpt[side - 1] + " | "
        + "90x55mm";
    return desc;
}

string stickerDesc(int material, int size, int shape,
    string materialOpt[], string sizeOpt[], string shapeOpt[])
{
    string desc = materialOpt[material - 1] + " | "
        + sizeOpt[size - 1] + " | "
        + shapeOpt[shape - 1];
    return desc;
}

string flyerDesc(int material, int size, int side,
    string materialOpt[], string sizeOpt[], string sideOpt[])
{
    string desc = materialOpt[material - 1] + " | "
        + sizeOpt[size - 1] + " | "
        + sideOpt[side - 1];
    return desc;
}

string bannerDesc(int material, int size, int finishing,
    string materialOpt[], string sizeOpt[], string finishingOpt[])
{
    string desc = materialOpt[material - 1] + " | "
        + sizeOpt[size - 1] + " | "
        + finishingOpt[finishing - 1];
    return desc;
}

string nameTagDesc(int size, int color, int attachment,
    string sizeOpt[], string colorOpt[], string attachOpt[])
{
    string desc = sizeOpt[size - 1] + " | "
        + colorOpt[color - 1] + " | "
        + attachOpt[attachment - 1];
    return desc;
}

string tShirtDesc(int size, int color, int type,
    string sizeOpt[], string colorOpt[], string typeOpt[])
{
    string desc = sizeOpt[size - 1] + " | "
        + colorOpt[color - 1] + " | "
        + typeOpt[type - 1] + " | "
        + "100% Cotton";
    return desc;
}

string toteBagDesc(int size, int material,
    string sizeOpt[], string materialOpt[])
{
    string desc = sizeOpt[size - 1] + " | "
        + materialOpt[material - 1];
    return desc;
}

string invitationCardDesc(int size, int material, int side, int edge,
    string sizeOpt[], string materialOpt[], string sideOpt[], string edgeOpt[])
{
    string desc = sizeOpt[size - 1] + " | "
        + materialOpt[material - 1] + " | "
        + sideOpt[side - 1] + " | "
        + edgeOpt[edge - 1];
    return desc;
}

string moneyPacketDesc(int size, int material,
    string sizeOpt[], string materialOpt[])
{
    string desc = sizeOpt[size - 1] + " | "
        + materialOpt[material - 1] + " | "
        + "10 packets per pack";
    return desc;
}

string envelopeDesc(int size, int material, int window,
    string sizeOpt[], string materialOpt[], string windowOpt[])
{
    string desc = sizeOpt[size - 1] + " | "
        + materialOpt[material - 1] + " | "
        + windowOpt[window - 1];
    return desc;
}

// Global variables
vector<Member> members;          // List of all members
OrderDetails currentOrder;       // Current order being processed
CartItem cart[10];               // Shopping cart array (max 10 items)
int cartCount = 0;               // Number of items in cart
vector <order> OrderHistory;     // History of all orders
int orderCounter = 1;            // Order ID counter

// Constants for order status
const int ORDER_SUCCESS = 1;     // Operation completed successfully
const int ORDER_CANCELLED = 0;   // Operation was cancelled by user
const int ORDER_ERROR = -1;      // Operation failed due to error
const int MAX_CART_ITEMS = 10;   // Maximum items allowed in cart

// Main function
int main()
{
    const int width = 80; // Console width for formatting
    int role;             // User role selection
    int result;           // Result of menu operations
    initializeMembers(); 

    do {
        printLogo(); // Display shop logo

        // Display role selection menu
        cout << setw((width + 3) / 2) << "1. Customer" << endl;
        cout << setw((width - 3) / 2) << "2. Staff" << endl;
        cout << setw((width - 5) / 2) << "3. Exit" << endl << endl;
        cout << setw((width + 22) / 2) << "Please choose (1-3): ";

        cin >> role;

        // Input validation for role selection
        while (cin.fail() || role < 1 || role > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << setw((width + 40) / 2) << "Invalid choice. Please enter again (1-3): ";
            cin >> role;
        }

        system("CLS"); // Clear screen

        switch (role) {
        case 1: // Customer role selected
            result = mainMenu(); // Launch customer main menu
            system("CLS");

            switch (result) {
            case 1: // Exit program
                cout << "\nBye! See you next time! ^^\n";
                return 0;

            case 2: // Back to role selection
                system("CLS");
                break;
            }
            break;

        case 2: // Staff role selected
            result = staffVerify(); // Verify staff credentials
            system("CLS");

            switch (result) {
            case 1: // Staff login successful
                staffMenu(); // Launch staff menu
                break;

            case 2: // Staff login failed or cancelled
                system("CLS");
                break;
            }
            break;

        case 3: // Exit program
            system("CLS");
            cout << "\nBye! See you next time! ^^\n";
            return 0;
        }
        system("CLS");
    } while (role != 3);

    return 0;
}

// Set console text color using Windows API
void setColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Display the shop logo with formatting and colors
void printLogo() {
    const int width = 80;

    setColor(9); // Blue color
    cout << setw((width + 18) / 2) << "------     ------" << endl;
    cout << setw((width + 20) / 2) << "|      |   |      |" << endl;
    cout << setw((width + 50) / 2) << "| Ctrl | + |   P  |  Printing Shop" << endl;
    cout << setw((width + 20) / 2) << "|      |   |      |" << endl;
    cout << setw((width + 18) / 2) << "------     ------" << endl;

    setColor(9);
    cout << setw((width + 36) / 2) << "\"Your wish is our print command\"\n" << endl;

    setColor(11); // Light blue color
    cout << setw((width + 48) / 2) << "===== Welcome to Ctrl + P Printing Shop =====" << endl << endl;

    setColor(7); // Reset to default color
}

// Wait for any key press to continue
void pressAnyKeyToBack() {
    cout << "\nPress any key to go back...";
    _getch(); // Get character without echo
}

// Initialize with some sample members for testing
void initializeMembers() {
    members.push_back({ "Alice", "0123456789" });
    members.push_back({ "Ken", "0987654321" });
}

// Staff login verification process
int staffVerify()
{
    string username, password;
    int userAttempts = 3; // Maximum attempts for username
    int pwAttempts = 3;   // Maximum attempts for password

    while (userAttempts > 0) {
        system("CLS");
        setColor(11);
        cout << "================ Staff Login ================" << endl;

        setColor(7);
        cout << "\nEnter username (or 0 to return menu): ";
        cin >> username;

        if (username == "0") {
            return 2; // Return to main menu
        }

        if (username == "admin") {
            while (pwAttempts > 0) {
                cout << "Enter password: ";
                cin >> password;

                if (password == "123") {
                    cout << "\nLogin successful!" << endl;
                    system("pause");
                    return 1; // Login successful - proceed to staff menu
                }
                else {
                    pwAttempts--;
                    cout << "\nIncorrect password." << endl;
                    cout << "Attempts left: " << pwAttempts << endl;
                    system("pause");
                }
            }
            cout << "\nToo many failed attempts. Returning...\n";
            pressAnyKeyToBack();
            return 2; // Too many failed attempts
        }
        else {
            userAttempts--;
            cout << "\nIncorrect username." << endl;
            cout << "Attempts left : " << userAttempts << endl;
            system("pause");
        }
    }
    cout << "\nToo many failed attempts. Returning...\n";
    return 2;
}

int mainMenu()
{
    do {
        system("CLS");

        int option;
        int cartAction;
        int result = ORDER_SUCCESS;
        setColor(11);
        cout << "======= Main Menu =======" << endl << endl;
        setColor(7);

        cout << "1.  Document Printing" << endl << endl;
        cout << "2.  Book Printing" << endl << endl;
        cout << "3.  Photo & ID Printing" << endl << endl;
        cout << "4.  Business Printing" << endl << endl;
        cout << "5.  Custom Merchandise" << endl << endl;
        cout << "6.  Event & Gifts" << endl << endl;
        cout << "-------------------------" << endl << endl;
        cout << "7.  View Cart" << endl << endl;
        cout << "8.  Checkout" << endl << endl;
        cout << "9.  Order History" << endl << endl;
        cout << "10. Back to previous menu" << endl << endl;
        cout << "11. Exit" << endl << endl;

        cout << "Choose an option (1-11): ";
        cin >> option;

        while (cin.fail() || (option < 1 || option > 11)) {    // Input validation
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\nInvalid input. Please enter again: ";
            cin >> option;
        }

        switch (option) {                   // Handle menu selection
        case 1:                             // Document Printing
            system("CLS");
            result = documentPrinting();
            system("CLS");
            switch (result) {               // Handle result of document printing operation
            case ORDER_CANCELLED:
                break;
            case ORDER_ERROR:
                cout << "[Cart is full! Please checkout/remove item(s) first.]\n";
                pressAnyKeyToBack();
                break;
            case ORDER_SUCCESS:
                cout << "[Order placed successfully! Back to Main Menu...]\n";
                pressAnyKeyToBack();
                break;
            }
            system("CLS");
            break;

        case 2:
            system("CLS");
            result = bookPrinting();
            system("CLS");
            switch (result) {
            case ORDER_CANCELLED:
                break;
            case ORDER_ERROR:
                cout << "[Cart is full! Please checkout/remove item(s) first.]\n";
                pressAnyKeyToBack();
                break;
            case ORDER_SUCCESS:
                cout << "[Order placed successfully! Back to Main Menu...]\n";
                pressAnyKeyToBack();
                break;
            }
            system("CLS");
            break;

        case 3:
            system("CLS");
            result = photoIdOption();
            system("CLS");
            switch (result) {
            case ORDER_CANCELLED:
                break;
            case ORDER_ERROR:
                cout << "[Cart is full! Please checkout/remove item(s) first.]\n";
                pressAnyKeyToBack();
                break;
            case ORDER_SUCCESS:
                cout << "[Order placed successfully! Back to Main Menu...]\n";
                pressAnyKeyToBack();
                break;
            }
            system("CLS");
            break;

        case 4:
            system("CLS");
            result = businessOption();
            system("CLS");
            switch (result) {
            case ORDER_CANCELLED:
                break;
            case ORDER_ERROR:
                cout << "[Cart is full! Please checkout/remove item(s) first.]\n";
                pressAnyKeyToBack();
                break;
            case ORDER_SUCCESS:
                cout << "[Order placed successfully! Back to Main Menu...]\n";
                pressAnyKeyToBack();
                break;
            }
            system("CLS");
            break;

        case 5:
            system("CLS");
            result = customMerchOption();
            system("CLS");
            switch (result) {
            case ORDER_CANCELLED:
                break;
            case ORDER_ERROR:
                cout << "[Cart is full! Please checkout/remove item(s) first.]\n";
                pressAnyKeyToBack();
                break;
            case ORDER_SUCCESS:
                cout << "[Order placed successfully! Back to Main Menu...]\n";
                pressAnyKeyToBack();
                break;
            }
            system("CLS");
            break;

        case 6:
            system("CLS");
            result = eventGiftOption();
            system("CLS");
            switch (result) {
            case ORDER_CANCELLED:
                break;
            case ORDER_ERROR:
                cout << "[Cart is full! Please checkout/remove item(s) first.]\n";
                break;
            case ORDER_SUCCESS:
                cout << "[Order placed successfully! Back to Main Menu...]\n";
                pressAnyKeyToBack();
                break;
            }
            system("CLS");
            break;

        case 7:
            cout << noshowpos;
            system("CLS");
            cartAction = viewCart();
            if (cartAction == 1) {
                result = checkout();
                system("CLS");
                switch (result) {
                case ORDER_CANCELLED:
                    break;
                case ORDER_SUCCESS:
                    cout << "[Checkout successfully! Back to Main Menu...]\n";
                    pressAnyKeyToBack();
                    break;
                case ORDER_ERROR:
                    cout << "[Error occurred during checkout. Back to Main Menu...]\n";
                    pressAnyKeyToBack();
                    break;
                }
            }
            system("CLS");
            break;

        case 8:
            cout << noshowpos;
            system("CLS");
            result = checkout();
            system("CLS");
            switch (result) {
            case ORDER_CANCELLED:
                break;
            case ORDER_SUCCESS:
                cout << "[Checkout successfully! Back to Main Menu...]\n";
                pressAnyKeyToBack();
                break;
            case ORDER_ERROR:
                cout << "[Error occurred during checkout. Back to Main Menu...]\n";
                pressAnyKeyToBack();
                break;
            }
            system("CLS");
            break;

        case 9: // Order History
            cout << noshowpos;
            system("CLS");
            orderHistory();
            break;

        case 10: // Back to role selection
            system("CLS");
            return 2;
            break;

        case 11: // Exit program
            system("CLS");
            cout << "\nBye! See you next time! ^^\n";
            return 1;
            break;
        }
    } while (true);
}

int documentPrinting()
{
    //local variables (no default price)
    int type, mode, size, quality, side, quantity;
    double finalPrice, total;
    char option;

    // Option arrays for display
    string typeOpt[2] = { "Photocopy", "Digital print" };
    string modeOpt[2] = { "B&W", "Colour" };
    string sizeOpt[2] = { "A4", "A3" };
    string qualityOpt[3] = { "75gsm", "80gsm" , "100gsm" };
    string sideOpt[2] = { "Single-sided", "Double-sided" };

    // Pricing arrays
    double typeCost[2] = { 0.10, 0.15 };
    double modeCost[2] = { 0.00, 0.05 };
    double sizeCost[2] = { 1.00, 1.50 };
    double qualityCost[3] = { -0.02, 0.00, 0.05 };
    double sideCost[2] = { 1.00, 1.50 };

    // Display service options and prices
    cout << "\n================= Document Printing =================\n";
    cout << left << setw(15) << "Category" << setw(25) << "Options" << setw(20) << "(RM) / page";
    cout << "\n-----------------------------------------------------\n\n";

    cout << fixed << setprecision(2);
    // Type
    cout << left << setw(15) << "Type" << setw(25) << "1. " + typeOpt[0]
        << setw(20) << typeCost[0] << endl;
    cout << setw(15) << "" << setw(25) << "2. " + typeOpt[1]
        << setw(20) << typeCost[1] << endl << endl;

    // Mode
    cout << left << setw(15) << "Mode" << setw(25) << "1. " + modeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + modeOpt[1]
        << setw(20) << showpos << modeCost[1] << endl << endl;

    // Size
    cout << left << setw(15) << "Size" << setw(25) << "1. Photocopy"
        << setw(20) << "Default" << endl;

    cout << setw(15) << "" << setw(25) << "2. " + sizeOpt[1]
        << showpos << (int)(sizeCost[1] * 100) - 100 << "% cost" << endl << endl;

    // Paper Quality
    cout << left << setw(15) << "Paper Quality" << setw(25) << "1. " + qualityOpt[0]
        << setw(20) << showpos << qualityCost[0] << endl;

    cout << setw(15) << "" << setw(25) << "2. " + qualityOpt[1]
        << setw(20) << "Default" << endl;

    cout << setw(15) << "" << setw(25) << "3. " + qualityOpt[2]
        << setw(20) << showpos << qualityCost[2] << endl << endl;

    // Side
    cout << left << setw(15) << "Side" << setw(25) << "1. " + sideOpt[0]
        << setw(20) << "Default" << endl;

    cout << setw(15) << "" << setw(25) << "2. " + sideOpt[1]
        << showpos << (int)(sideCost[1] * 100) - 100 << "% cost" << endl << endl;

    do {
        cout << "-----------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 1 page, or 0 to cancel): ";
        cin >> quantity;

        if (quantity == 0) {
            return ORDER_CANCELLED;  //give this result back to mainMenu
        }

        while (cin.fail() || (quantity < 1)) {          // Validate quantity input
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        // Get user selections for all options
        cout << "\nChoose Type (1-2): ";
        cin >> type;
        while (cin.fail() || (type != 1 && type != 2)) { //cin.fail for character input, otherwise will infinity loop
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> type;
        }

        cout << "\nChoose Mode (1-2): ";
        cin >> mode;
        while (cin.fail() || (mode != 1 && mode != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> mode;
        }

        cout << "\nChoose Size (1-2): ";
        cin >> size;
        while (cin.fail() || (size != 1 && size != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> size;
        }

        cout << "\nChoose Paper Quality (1-3): ";
        cin >> quality;
        while (cin.fail() || quality < 1 || quality > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-3): ";
            cin >> quality;
        }

        cout << "\nChoose Side (1-2): ";
        cin >> side;
        while (cin.fail() || (side != 1 && side != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> side;
        }

        // Calculate final price based on selections
        finalPrice = typeCost[type - 1];
        finalPrice += modeCost[mode - 1];
        finalPrice *= sizeCost[size - 1];
        finalPrice += qualityCost[quality - 1];
        finalPrice *= sideCost[side - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;    // Round to 2 decimal places

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " pages): RM" << total << endl << endl;

        // Generate description and add to cart if space available
        string desc = documentDesc(type, mode, size, quality, side,
            typeOpt, modeOpt, sizeOpt, qualityOpt, sideOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "Document";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;     // Cart is full
        }

    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       // Return success status
}

int bookPrinting()
{
    // local variables (no default price)
    int type, orientation, size, quality, pages, quantity;
    double finalPrice, total;
    char option;

    // array for options
    string typeOpt[2] = { "Perfect binding", "Wire-O" };
    string orientationOpt[2] = { "Portrait", "Landscape" };
    string sizeOpt[2] = { "A5", "A4" };
    string qualityOpt[3] = { "75gsm", "80gsm", "100gsm" };

    // price arrays
    double typeCost[2] = { 0.10, 0.30 };               // binding cost per book
    double orientationCost[2] = { 1.00, 1.10 };         // multiplier
    double sizeCost[2] = { 1.00, 1.30 };                // multiplier
    double qualityCost[3] = { 0.08, 0.10, 0.15 };       // per page

    cout << "\n===================== Book Printing =====================\n";
    cout << left << setw(15) << "Category" << setw(25) << "Options" << setw(20) << "(RM)";
    cout << "\n---------------------------------------------------------\n\n";

    // Binding Type
    cout << fixed << setprecision(2);
    cout << left << setw(15) << "Type" << setw(25) << "1. " + typeOpt[0]
        << typeCost[0] << " /book" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + typeOpt[1]
        << typeCost[1] << " /book" << endl << endl;

    // Orientation
    cout << left << setw(15) << "Orientation" << setw(25) << "1. " + orientationOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + orientationOpt[1]
        << showpos << (int)(orientationCost[1] * 100) - 100 << "% cost" << endl << endl;

    // Size
    cout << left << setw(15) << "Size" << setw(25) << "1. " + sizeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + sizeOpt[1]
        << showpos << (int)(sizeCost[1] * 100) - 100 << "% cost" << endl << endl;

    // Paper Quality
    cout << left << setw(15) << "Paper Quality" << setw(25) << "1. " + qualityOpt[0]
        << qualityCost[0] << " /page" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + qualityOpt[1]
        << qualityCost[1] << " /page" << endl;
    cout << setw(15) << "" << setw(25) << "3. " + qualityOpt[2]
        << qualityCost[2] << " /page" << endl << endl;

    cout << "This service is fixed to: Colour pages & Double-Sided.\n";

    do {
        cout << "---------------------------------------------------------\n";

        // Pages
        cout << "Enter pages (Minimum 20 pages, or 0 to cancel): ";
        cin >> pages;

        if (pages == 0) {
            return ORDER_CANCELLED;
        }
        while (cin.fail() || (pages < 20)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> pages;
        }

        // Quantity
        cout << "\nEnter Quantity: ";
        cin >> quantity;
        while (cin.fail() || (quantity < 1)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        // Type
        cout << "\nChoose Type (1-2): ";
        cin >> type;
        while (cin.fail() || (type != 1 && type != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> type;
        }

        // Orientation
        cout << "\nChoose Orientation (1-2): ";
        cin >> orientation;
        while (cin.fail() || (orientation != 1 && orientation != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> orientation;
        }

        // Size
        cout << "\nChoose Size (1-2): ";
        cin >> size;
        while (cin.fail() || (size != 1 && size != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> size;
        }

        // Paper Quality
        cout << "\nChoose Paper Quality (1-3): ";
        cin >> quality;
        while (cin.fail() || quality < 1 || quality > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-3): ";
            cin >> quality;
        }

        // Calculation
        double binding = typeCost[type - 1]; // per book
        double multiplier = orientationCost[orientation - 1] * sizeCost[size - 1]; // orientation rate * size rate
        double paperCost = qualityCost[quality - 1] * pages; // all pages cost per book

        finalPrice = (binding * multiplier) + (paperCost * multiplier);
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " books): RM" << total << endl << endl;

        string desc = bookDesc(type, orientation, size, quality, pages,
            typeOpt, orientationOpt, sizeOpt, qualityOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "Book";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }

    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

int photoIdOption()
{
    int option;
    int result = ORDER_SUCCESS;

    do {
        system("CLS");
        setColor(11);
        cout << "======= Photo & ID Printing =======" << endl << endl;
        setColor(7);

        cout << "1. Photo" << endl;
        cout << "2. ID Card" << endl;
        cout << "3. Back to main menu" << endl;

        cout << "\nChoose an option (1-3): ";
        cin >> option;

        while (cin.fail() || option < 1 || option > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid option. Please enter again: ";
            cin >> option;
        }

        switch (option) {
        case 1:
            result = photo();
            break;
        case 2:
            result = idCard();
            break;
        case 3:
            return ORDER_CANCELLED;
        }

        system("CLS");
        switch (result) {
        case ORDER_CANCELLED:
            break;
        case ORDER_ERROR:
            cout << "[Cart is full! Please checkout/remove item(s) first.]\n";
            pressAnyKeyToBack();
            break;
        case ORDER_SUCCESS:
            cout << "[Order placed successfully! Back to Menu...]\n";
            pressAnyKeyToBack();
            break;
        }

    } while (true);
}

int photo()
{
    system("CLS");
    //local variables
    int type, size, quantity;
    double defaultPrice = 1.00;
    double finalPrice, total;
    char option;

    //array for price
    string typeOpt[2] = { "Glossy", "Matte" };
    string sizeOpt[3] = { "4R (4x6\")", "5R (5x7\")", "8R (8x10\")" };

    double typeCost[2] = { 0.00, 0.50 };
    double sizeCost[3] = { 0.00, 1.50, 3.00 };

    cout << "\n========================== Photo ==========================\n";
    cout << left << setw(15) << "Category" << setw(25) << "Options" << setw(20) << "(RM) / piece";
    cout << "\n-----------------------------------------------------------\n\n";
    cout << fixed << setprecision(2);
    cout << "Default Price: RM" << noshowpos << defaultPrice << endl << endl;

    // Type
    cout << left << setw(15) << "Type" << setw(25) << "1. " + typeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + typeOpt[1]
        << setw(20) << showpos << typeCost[1] << endl << endl;

    // Size
    cout << left << setw(15) << "Size" << setw(25) << "1. " + sizeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + sizeOpt[1]
        << setw(20) << showpos << sizeCost[1] << endl;
    cout << setw(15) << "" << setw(25) << "3. " + sizeOpt[2]
        << setw(20) << showpos << sizeCost[2] << endl << endl;

    do {
        cout << "-----------------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 1 piece, or 0 to cancel): ";
        cin >> quantity;

        if (quantity == 0) {
            return ORDER_CANCELLED;

        }
        while (cin.fail() || (quantity < 1)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        cout << "\nChoose Type (1-2): ";
        cin >> type;
        while (cin.fail() || (type != 1 && type != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> type;
        }

        cout << "\nChoose Size (1-3): ";
        cin >> size;
        while (cin.fail() || size < 1 || size > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> size;
        }

        //Calculation
        finalPrice = defaultPrice;
        finalPrice += typeCost[type - 1];
        finalPrice += sizeCost[size - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " pieces): RM" << total << endl << endl;

        string desc = photoDesc(type, size, typeOpt, sizeOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "Photo";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }

    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

int idCard()
{
    system("CLS");
    //local variables
    int type, side, quantity;
    double defaultPrice = 2.00;
    double finalPrice, total;
    char option;

    //array for price
    string typeOpt[2] = { "PVC", "RFID embedded" };
    string sideOpt[2] = { "Single-sided", "Double-sided" };

    double typeCost[2] = { 0.00, 2.00 };
    double sideCost[2] = { 1.00, 1.50 };

    cout << "\n======================= ID Card  =======================\n";
    cout << left << setw(15) << "Category" << setw(25) << "Options" << setw(20) << "(RM) / card";
    cout << "\n--------------------------------------------------------\n\n";
    cout << fixed << setprecision(2);
    cout << "Default Price: RM" << noshowpos << defaultPrice << endl << endl;

    // Type
    cout << left << setw(15) << "Type" << setw(25) << "1. " + typeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + typeOpt[1]
        << showpos << (int)(typeCost[1] * 100) - 100 << "% cost" << endl << endl;

    // Side
    cout << left << setw(15) << "Side" << setw(25) << "1. " + sideOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + sideOpt[1]
        << showpos << (int)(sideCost[1] * 100) - 100 << "% cost" << endl << endl;

    cout << "Fixed size: 86 x 54mm\n";

    do {
        cout << "--------------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 1 card, or 0 to cancel): ";
        cin >> quantity;
        if (quantity == 0) {
            return ORDER_CANCELLED;
        }
        while (cin.fail() || (quantity < 1)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        cout << "\nChoose Type (1-2): ";
        cin >> type;
        while (cin.fail() || (type != 1 && type != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> type;
        }

        cout << "\nChoose Side (1-2): ";
        cin >> side;
        while (cin.fail() || (side != 1 && side != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> side;
        }

        //Calculation
        finalPrice = defaultPrice;
        finalPrice += typeCost[type - 1];
        finalPrice *= sideCost[side - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " cards): RM" << total << endl << endl;

        string desc = idCardDesc(type, side, typeOpt, sideOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "ID Card";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }

    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

int businessOption()
{
    int option;
    int result = ORDER_SUCCESS;

    do {
        setColor(11);
        cout << "======= Business Printing =======" << endl << endl;
        setColor(7);

        cout << "1. Business Card" << endl;
        cout << "2. Sticker" << endl;
        cout << "3. Flyer" << endl;
        cout << "4. Banner" << endl;
        cout << "5. Name Tag" << endl;
        cout << "6. Back to main menu" << endl;
        cout << "\nChoose an option (1-6): ";
        cin >> option;

        while (cin.fail() || option < 1 || option > 6) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid option. Please enter again: ";
            cin >> option;
        }

        switch (option) {
        case 1:
            system("CLS");
            result = businessCard();
            break;

        case 2:
            system("CLS");
            result = sticker();
            break;

        case 3:
            system("CLS");
            result = flyer();
            break;

        case 4:
            system("CLS");
            result = banner();
            break;

        case 5:
            system("CLS");
            result = nameTag();
            break;

        case 6:
            return ORDER_CANCELLED;
        }

        system("CLS");
        switch (result) {
        case ORDER_CANCELLED:
            break;
        case ORDER_ERROR:
            cout << "[Cart is full! Please checkout/remove item(s) first.]\n";
            pressAnyKeyToBack();
            break;
        case ORDER_SUCCESS:
            cout << "[Order placed successfully! Back to Menu...]\n";
            pressAnyKeyToBack();
            break;
        }
        system("CLS");

    } while (true);
}

int businessCard()
{
    system("CLS");
    //local variables
    int material, corner, side, quantity;
    double defaultPrice = 0.10;
    double finalPrice, total;
    char option;

    //array for price
    string materialOpt[2] = { "Standard Art Card", "Premium Art Card" };
    string cornerOpt[2] = { "Square", "Rounded" };
    string sideOpt[2] = { "Single-sided", "Double-sided" };

    double materialPrice[2] = { 0.00, 0.10 };
    double cornerCost[2] = { 0.00, 0.10 };
    double sideCost[2] = { 1.00, 1.30 };

    cout << "\n===================== Business Card =====================\n";
    cout << left << setw(15) << "Category" << setw(25) << "Options" << setw(20) << "(RM) / card";
    cout << "\n---------------------------------------------------------\n\n";
    cout << fixed << setprecision(2);
    cout << "Default Price: RM" << noshowpos << defaultPrice << endl << endl;

    // Material
    cout << left << setw(15) << "Material" << setw(25) << "1. " + materialOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + materialOpt[1]
        << setw(20) << materialPrice[1] << endl << endl;

    // Corner
    cout << left << setw(15) << "Corner" << setw(25) << "1. " + cornerOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + cornerOpt[1]
        << setw(20) << showpos << cornerCost[1] << endl << endl;

    // Side
    cout << left << setw(15) << "Side" << setw(25) << "1. " + sideOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + sideOpt[1]
        << showpos << (int)(sideCost[1] * 100) - 100 << "% cost" << endl << endl;

    cout << "Fixed size: 90 x 55mm\n";

    do {
        cout << "---------------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 50 cards, or 0 to cancel): ";
        cin >> quantity;

        if (quantity == 0) {
            return ORDER_CANCELLED;
        }
        while (cin.fail() || (quantity < 50)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        cout << "\nChoose Material (1-2): ";
        cin >> material;
        while (cin.fail() || (material != 1 && material != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> material;
        }

        cout << "\nChoose Corner (1-2): ";
        cin >> corner;
        while (cin.fail() || (corner != 1 && corner != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> corner;
        }

        cout << "\nChoose Side (1-2): ";
        cin >> side;
        while (cin.fail() || (side != 1 && side != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> side;
        }

        //Calculation
        finalPrice = defaultPrice;
        finalPrice += materialPrice[material - 1];
        finalPrice += cornerCost[corner - 1];
        finalPrice *= sideCost[side - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " cards): RM" << total << endl << endl;

        string desc = businessCardDesc(material, corner, side, materialOpt, cornerOpt, sideOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "Business Card";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }
    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

int sticker()
{
    system("CLS");
    //local variables
    int material, size, shape, quantity;
    double defaultPrice = 0.05;
    double finalPrice, total;
    char option;

    //array for price
    string materialOpt[3] = { "Matte Vinyl", "Glossy Vinyl", "Transparent" };
    string sizeOpt[3] = { "Small (5x5cm)", "Medium (8x8cm)", "Large (10x10cm)" };
    string shapeOpt[3] = { "Square", "Circle", "Custom Die-Cut" };

    //no baseprice
    double materialPrice[3] = { 0.00, 0.03, 0.05 };
    double sizeCost[3] = { 1.00, 1.50, 1.80 };
    double shapeCost[3] = { 0.00, 0.10, 0.20 };


    cout << "\n===================== Sticker =======================\n";
    cout << left << setw(15) << "Category" << setw(25) << "Options" << setw(20) << "(RM) / piece";
    cout << "\n-----------------------------------------------------\n\n";
    cout << fixed << setprecision(2);
    cout << "Default Price: RM" << noshowpos << defaultPrice << endl << endl;

    // Material
    cout << left << setw(15) << "Material" << setw(25) << "1. " + materialOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + materialOpt[1]
        << setw(20) << materialPrice[1] << endl;
    cout << setw(15) << "" << setw(25) << "3. " + materialOpt[2]
        << setw(20) << materialPrice[2] << endl << endl;

    // Size
    cout << left << setw(15) << "Size" << setw(25) << "1. " + sizeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + sizeOpt[1]
        << showpos << (int)(sizeCost[1] * 100) - 100 << "% cost" << endl;
    cout << setw(15) << "" << setw(25) << "3. " + sizeOpt[2]
        << showpos << (int)(sizeCost[2] * 100) - 100 << "% cost" << endl << endl;

    // Shape
    cout << left << setw(15) << "Shape" << setw(25) << "1. " + shapeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + shapeOpt[1]
        << setw(20) << showpos << shapeCost[1] << endl;
    cout << setw(15) << "" << setw(25) << "3. " + shapeOpt[2]
        << setw(20) << showpos << shapeCost[2] << endl << endl;

    do {
        cout << "-----------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 50 pieces, or 0 to cancel): ";
        cin >> quantity;

        if (quantity == 0) {
            return ORDER_CANCELLED;
        }
        while (cin.fail() || (quantity < 50)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        cout << "\nChoose Material (1-3): ";
        cin >> material;
        while (cin.fail() || material < 1 || material > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-3): ";
            cin >> material;
        }

        cout << "\nChoose Size (1-3): ";
        cin >> size;
        while (cin.fail() || size < 1 || size > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-3): ";
            cin >> size;
        }

        cout << "\nChoose Shape (1-3): ";
        cin >> shape;
        while (cin.fail() || shape < 1 || shape > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-3): ";
            cin >> shape;
        }

        //Calculation
        finalPrice = defaultPrice;
        finalPrice += materialPrice[material - 1];
        finalPrice *= sizeCost[size - 1];
        finalPrice += shapeCost[shape - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " pieces): RM" << total << endl << endl;

        string desc = stickerDesc(material, size, shape, materialOpt, sizeOpt, shapeOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "Sticker";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }
    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

int flyer()
{
    system("CLS");
    //local variables
    int material, size, side, quantity;
    double defaultPrice = 0.20;
    double finalPrice, total;
    char option;

    //array for price
    string materialOpt[2] = { "Matte (150gsm)", "Gloss (200gsm)" };
    string sizeOpt[2] = { "A5", "A4" };
    string sideOpt[2] = { "Single-sided", "Double-sided" };

    double materialPrice[2] = { 0.00, 0.10 };
    double sizeCost[2] = { 1.00, 1.50 };
    double sideCost[2] = { 1.00, 1.50 };


    cout << "\n========================= Flyer =========================\n";
    cout << left << setw(15) << "Category" << setw(25) << "Options" << setw(20) << "(RM) / flyer";
    cout << "\n---------------------------------------------------------\n\n";
    cout << fixed << setprecision(2);
    cout << "Default Price: RM" << noshowpos << defaultPrice << endl << endl;

    // Material
    cout << left << setw(15) << "Material" << setw(25) << "1. " + materialOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + materialOpt[1]
        << setw(20) << materialPrice[1] << endl << endl;

    // Size
    cout << left << setw(15) << "Size" << setw(25) << "1. " + sizeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + sizeOpt[1]
        << showpos << (int)(sizeCost[1] * 100) - 100 << "% cost" << endl << endl;

    // Side
    cout << left << setw(15) << "Size" << setw(25) << "1. " + sideOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + sideOpt[1]
        << showpos << (int)(sideCost[1] * 100) - 100 << "% cost" << endl << endl;

    do {
        cout << "---------------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 50 flyers, or 0 to cancel): ";
        cin >> quantity;

        if (quantity == 0) {
            return ORDER_CANCELLED;
        }
        while (cin.fail() || (quantity < 50)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        cout << "\nChoose Material (1-2): ";
        cin >> material;
        while (cin.fail() || (material != 1 && material != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> material;
        }

        cout << "\nChoose Size (1-2): ";
        cin >> size;
        while (cin.fail() || (size != 1 && size != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> size;
        }

        cout << "\nChoose Side (1-2): ";
        cin >> side;
        while (cin.fail() || (side != 1 && side != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> side;
        }

        //Calculation
        finalPrice = defaultPrice;
        finalPrice += materialPrice[material - 1];
        finalPrice *= sizeCost[size - 1];
        finalPrice *= sideCost[side - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " flyers): RM" << total << endl << endl;

        string desc = flyerDesc(material, size, side, materialOpt, sizeOpt, sideOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "Flyer";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }

    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

int banner()
{
    system("CLS");
    //local variables
    int material, size, finishing, quantity;
    double defaultPrice = 15.00;
    double finalPrice, total;
    char option;

    //array for price
    string materialOpt[3] = { "Tarpaulin", "Mesh", "Fabric" };
    string sizeOpt[3] = { "1x2ft", "2x3ft", "3x5ft" };
    string finishingOpt[3] = { "Cut to size only", "Eyelets", "Pole pockets" };

    double materialCost[3] = { 0.00, 5.00, 8.00 };
    double sizeCost[3] = { 1.00, 1.50, 2.00 };
    double finishingCost[3] = { 0.00, 8.00, 10.00 };


    cout << "\n====================== Banner =======================\n";
    cout << left << setw(15) << "Category" << setw(25) << "Options" << setw(20) << "(RM) / banner";
    cout << "\n-----------------------------------------------------\n\n";
    cout << fixed << setprecision(2);
    cout << "Default Price: RM" << noshowpos << defaultPrice << endl << endl;

    // Material
    cout << left << setw(15) << "Material" << setw(25) << "1. " + materialOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + materialOpt[1]
        << setw(20) << materialCost[1] << endl;
    cout << setw(15) << "" << setw(25) << "3. " + materialOpt[2]
        << setw(20) << materialCost[2] << endl << endl;

    // Size
    cout << left << setw(15) << "Size" << setw(25) << "1. " + sizeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + sizeOpt[1]
        << showpos << (int)(sizeCost[1] * 100) - 100 << "% cost" << endl;
    cout << setw(15) << "" << setw(25) << "3. " + sizeOpt[2]
        << showpos << (int)(sizeCost[2] * 100) - 100 << "% cost" << endl << endl;

    // Finishing
    cout << left << setw(15) << "Finishing" << setw(25) << "1. " + finishingOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + finishingOpt[1]
        << showpos << finishingCost[1] << endl;
    cout << setw(15) << "" << setw(25) << "3. " + finishingOpt[2]
        << showpos << finishingCost[2] << endl << endl;

    do {
        cout << "-----------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 1 banner, or 0 to cancel): ";
        cin >> quantity;

        if (quantity == 0) {
            return ORDER_CANCELLED;
        }
        while (cin.fail() || (quantity < 1)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        cout << "\nChoose Material (1-3): ";
        cin >> material;
        while (cin.fail() || material < 1 || material > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-3): ";
            cin >> material;
        }

        cout << "\nChoose Size (1-3): ";
        cin >> size;
        while (cin.fail() || size < 1 || size > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-3): ";
            cin >> size;
        }

        cout << "\nChoose Finishing (1-3): ";
        cin >> finishing;
        while (cin.fail() || finishing < 1 || finishing > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-3): ";
            cin >> finishing;
        }

        //Calculation
        finalPrice = defaultPrice;
        finalPrice = materialCost[material - 1];
        finalPrice *= sizeCost[size - 1];
        finalPrice += finishingCost[finishing - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " banners): RM" << total << endl << endl;

        string desc = bannerDesc(material, size, finishing, materialOpt, sizeOpt, finishingOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "Banner";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }

    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

int nameTag()
{
    system("CLS");
    // Local variables
    int size, color, attachment, quantity;
    double defaultPrice = 2.50;
    double finalPrice, total;
    char option;

    // Array
    string sizeOpt[2] = { "Small (15x60mm)", "Medium (20x70mm)" };
    string colorOpt[2] = { "White", "Black" };
    string attachOpt[2] = { "Safety Pin", "Magnet" };

    double sizeCost[2] = { 1.00, 1.20 };     // rate
    double attachCost[2] = { 0.00, 1.00 };

    cout << "\n======================= Name Tag =======================\n";
    cout << left << setw(15) << "Category" << setw(25) << "Options" << setw(20) << "(RM) / tag";
    cout << "\n--------------------------------------------------------\n\n";
    cout << fixed << setprecision(2);
    cout << "Default Price: RM" << noshowpos << defaultPrice << endl << endl;

    // Size
    cout << left << setw(15) << "Size" << setw(25) << "1. " + sizeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + sizeOpt[1]
        << showpos << (int)(sizeCost[1] * 100) - 100 << "% cost" << endl << endl;

    // Color
    cout << left << setw(15) << "Color" << setw(25) << "1. " + colorOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + colorOpt[1]
        << "Same Price" << endl << endl;

    // Attachment
    cout << left << setw(15) << "Attachment" << setw(25) << "1. " + attachOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(25) << "2. " + attachOpt[1]
        << showpos << attachCost[1] << endl << endl;

    do {
        cout << "--------------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 20 tags, or 0 to cancel): ";
        cin >> quantity;

        if (quantity == 0) {
            return ORDER_CANCELLED;
        }
        while (cin.fail() || (quantity < 20)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        cout << "\nChoose Size (1-2): ";
        cin >> size;
        while (cin.fail() || (size != 1 && size != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> size;
        }

        cout << "\nChoose Color (1-2): ";
        cin >> color;
        while (cin.fail() || (color != 1 && color != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> color; 
        }

        cout << "\nChoose Attachment (1-2): ";
        cin >> attachment;
        while (cin.fail() || (attachment != 1 && attachment != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> attachment;
        }

        // Calculation
        finalPrice = defaultPrice;
        finalPrice = sizeCost[size - 1];
        finalPrice += attachCost[attachment - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " tags): RM" << total << endl << endl;

        string desc = nameTagDesc(size, color, attachment, sizeOpt, colorOpt, attachOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "Name Tag";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }

    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

int customMerchOption()
{
    int option;
    int result = ORDER_SUCCESS;

    do {
        setColor(11);
        cout << "======= Custom Merchandise Printing =======" << endl << endl;
        setColor(7);

        cout << "1. T-Shirt" << endl;
        cout << "2. Tote Bag" << endl;
        cout << "3. Back to main menu" << endl;
        cout << "\nChoose an option (1-3): ";
        cin >> option;

        while (cin.fail() || option < 1 || option > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid option. Please enter again: ";
            cin >> option;
        }

        switch (option) {
        case 1:
            system("CLS");
            result = tShirt();
            break;

        case 2:
            system("CLS");
            result = toteBag();
            break;

        case 3:
            return ORDER_CANCELLED;
        }

        system("CLS");
        switch (result) {
        case ORDER_CANCELLED:
            break;
        case ORDER_ERROR:
            cout << "[Cart is full! Please checkout/remove item(s) first.]\n";
            pressAnyKeyToBack();
            break;
        case ORDER_SUCCESS:
            cout << "[Order placed successfully! Back to Menu...]\n";
            pressAnyKeyToBack();
            break;
        }
        system("CLS");

    } while (true); 

    return result;
}

int tShirt()
{
    system("CLS");
    // Local variables
    int size, color, type, quantity;
    double defaultPrice = 20.00;
    double finalPrice, total;
    char option;

    // Array
    string sizeOpt[4] = { "S", "M", "L", "XL" };
    string colorOpt[4] = { "White", "Black", "Grey", "Red" };
    string typeOpt[2] = { "Short Sleeve", "Long Sleeve" };

    double sizeCost[4] = { 0.00, 2.00, 3.00, 4.00 };
    double typeCost[2] = { 0.00, 7.00 };

    cout << "\n============================= T-Shirt ==============================\n";
    cout << left << setw(15) << "Category" << setw(35) << "Options" << setw(20) << "(RM) / unit";
    cout << "\n--------------------------------------------------------------------\n\n";
    cout << fixed << setprecision(2);
    cout << "Default Price: RM" << noshowpos << defaultPrice << endl << endl;

    // Size
    cout << left << setw(15) << "Size" << setw(35) << "1. " + sizeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(35) << "2. " + sizeOpt[1]
        << showpos << sizeCost[1] << endl;
    cout << setw(15) << "" << setw(35) << "3. " + sizeOpt[2]
        << showpos << sizeCost[2] << endl;
    cout << setw(15) << "" << setw(35) << "4. " + sizeOpt[3]
        << showpos << sizeCost[3] << endl << endl;

    // Color
    cout << left << setw(15) << "Color" << setw(35) << "1. " + colorOpt[0]
        << setw(20) << "Default" << endl;
    for (int i = 1; i < 4; i++) {
        cout << setw(15) << "" << setw(35) << to_string(i + 1) + ". " + colorOpt[i]
            << "Same Price" << endl;
    }
    cout << endl;

    // Type
    cout << left << setw(15) << "Type" << setw(35) << "1. " + typeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(35) << "2. " + typeOpt[1]
        << showpos << typeCost[1] << endl << endl;

    cout << "This service is fixed to: \n100% Cotton (Material) & Front Only (Design Area) & Round Neck (Type)\n";

    do {
        cout << "--------------------------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 5 units, or 0 to cancel): ";
        cin >> quantity;

        if (quantity == 0) {
            return ORDER_CANCELLED;
        }
        while (cin.fail() || (quantity < 5)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        cout << "\nChoose Size (1-4): ";
        cin >> size;
        while (cin.fail() || (size < 1 || size > 4)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-4): ";
            cin >> size;
        }

        cout << "\nChoose Color (1-4): ";
        cin >> color;
        while (cin.fail() || (color < 1 || color > 4)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-4): ";
            cin >> color;
        }

        cout << "\nChoose Type (1-2): ";
        cin >> type;
        while (cin.fail() || (type < 1 || type > 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> type;
        }

        // Calculation
        finalPrice = defaultPrice;
        finalPrice += sizeCost[size - 1];
        finalPrice += typeCost[type - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " units): RM" << total << endl << endl;

        string desc = tShirtDesc(size, color, type, sizeOpt, colorOpt, typeOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "T-Shirt";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }

    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

int toteBag()
{
    system("CLS");

    // Local variables
    int size, material, quantity;
    double defaultPrice = 8.00;
    double finalPrice, total;
    char option;

    // Array
    string sizeOpt[2] = { "Medium (35x40cm)", "Large (40x45cm)" };
    string materialOpt[3] = { "Standard Cotton", "Organic Cotton", "Recycled PET" };

    double sizeCost[2] = { 1.00, 1.20 };    //rate
    double materialCost[3] = { 0.00, 5.00, 3.00 };

    cout << "\n=========================== Tote Bag ===========================\n";
    cout << left << setw(15) << "Category" << setw(35) << "Options" << setw(20) << "(RM / bag)";
    cout << "\n----------------------------------------------------------------\n\n";
    cout << fixed << setprecision(2);
    cout << "Default Price: RM" << noshowpos << defaultPrice << endl << endl;

    // Size
    cout << left << setw(15) << "Size" << setw(35) << "1. " + sizeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(35) << "2. " + sizeOpt[1]
        << showpos << (int)(sizeCost[1] * 100) - 100 << "% cost" << endl << endl;

    // Material
    cout << left << setw(15) << "Material" << setw(35) << "1. " + materialOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(35) << "2. " + materialOpt[1]
        << showpos << materialCost[1] << endl;
    cout << setw(15) << "" << setw(35) << "3. " + materialOpt[2]
        << showpos << materialCost[2] << endl << endl;

    do {
        cout << "----------------------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 5 bags, or 0 to cancel): ";
        cin >> quantity;

        if (quantity == 0) {
            return ORDER_CANCELLED;
        }
        while (cin.fail() || (quantity < 5)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        cout << "\nChoose Size (1-2): ";
        cin >> size;
        while (cin.fail() || (size != 1 && size != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> size;
        }

        cout << "\nChoose Material (1-3): ";
        cin >> material;
        while (cin.fail() || (material < 1 || material > 3)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-3): ";
            cin >> material;
        }

        // Calculation
        finalPrice = defaultPrice;
        finalPrice *= sizeCost[size - 1];
        finalPrice += materialCost[material - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " bags): RM" << total << endl << endl;

        string desc = toteBagDesc(size, material, sizeOpt, materialOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "Tote Bag";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }

    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

int eventGiftOption()
{
    int option;
    int result = ORDER_SUCCESS;

    do {
        setColor(11);
        cout << "======= Events & Gifts Printing =======" << endl << endl;
        setColor(7);

        cout << "1. Invitation Card" << endl;
        cout << "2. Money Packet" << endl;
        cout << "3. Envelope" << endl;
        cout << "4. Back to main menu" << endl;
        cout << "\nChoose an option (1-4): ";
        cin >> option;

        while (cin.fail() || option < 1 || option > 4) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid option. Please enter again: ";
            cin >> option;
        }

        switch (option) {
        case 1:
            system("CLS");
            result = invitationCard();
            break;

        case 2:
            system("CLS");
            result = moneyPacket();
            break;

        case 3:
            system("CLS");
            result = envelope();
            break;

        case 4:
            return ORDER_CANCELLED;
        }

        system("CLS");
        switch (result) {
        case ORDER_CANCELLED:
            break;
        case ORDER_ERROR:
            cout << "[Cart is full! Please checkout/remove item(s) first.]\n";
            pressAnyKeyToBack();
            break;
        case ORDER_SUCCESS:
            cout << "[Order placed successfully! Back to Menu...]\n";
            pressAnyKeyToBack();
            break;
        }
        system("CLS");

    } while (true); 

    return result;
}

int invitationCard() {
    system("CLS");

    // Local variables
    int size, material, side, edge, quantity;
    double defaultPrice = 1.00;
    double finalPrice, total;
    char option;

    // Array
    string sizeOpt[2] = { "A6", "A5" };
    string materialOpt[2] = { "Art Card", "Textured Paper" };
    string sideOpt[2] = { "Single-sided", "Double-sided" };
    string edgeOpt[2] = { "Straight Edge", "Rounded Corners" };

    double sizeCost[2] = { 1.00, 1.50 };
    double materialCost[2] = { 0.00, 0.50 };
    double sideCost[2] = { 1.00, 1.40 };
    double edgeCost[2] = { 0.00, 0.10 };

    cout << "\n====================== Invitation Card ======================\n";
    cout << left << setw(15) << "Category" << setw(35) << "Options" << setw(20) << "(RM / card)";
    cout << "\n--------------------------------------------------------------\n\n";
    cout << fixed << setprecision(2);
    cout << "Default Price: RM" << noshowpos << defaultPrice << endl << endl;

    // Size
    cout << left << setw(15) << "Size" << setw(35) << "1. " + sizeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(35) << "2. " + sizeOpt[1]
        << showpos << (int)(sizeCost[1] * 100) - 100 << "% cost" << endl << endl;

    // Material
    cout << left << setw(15) << "Material" << setw(35) << "1. " + materialOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(35) << "2. " + materialOpt[1]
        << showpos << materialCost[1] << endl << endl;

    // Side
    cout << left << setw(15) << "Side" << setw(35) << "1. " + sideOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(35) << "2. " + sideOpt[1]
        << showpos << (int)(sideCost[1] * 100) - 100 << "% cost" << endl << endl;

    // Edge
    cout << left << setw(15) << "Edge" << setw(35) << "1. " + edgeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(35) << "2. " + edgeOpt[1]
        << showpos << edgeCost[1] << endl << endl;

    do {
        cout << "--------------------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 20 cards, or 0 to cancel): ";
        cin >> quantity;

        if (quantity == 0) {
            return ORDER_CANCELLED;
        }
        while (cin.fail() || (quantity < 20)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        cout << "\nChoose Size (1-2): ";
        cin >> size;
        while (cin.fail() || (size < 1 || size > 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> size;
        }

        cout << "\nChoose Material (1-2): ";
        cin >> material;
        while (cin.fail() || (material < 1 || material > 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> material;
        }

        cout << "\nChoose Side (1-2): ";
        cin >> side;
        while (cin.fail() || (side < 1 || side > 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> side;
        }

        cout << "\nChoose Edge (1-2): ";
        cin >> edge;
        while (cin.fail() || (edge < 1 || edge > 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> edge;
        }

        // Calculation
        finalPrice = defaultPrice;
        finalPrice *= sizeCost[size - 1];
        finalPrice += materialCost[material - 1];
        finalPrice *= sideCost[side - 1];
        finalPrice += edgeCost[edge - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " cards): RM" << total << endl << endl;

        string desc = invitationCardDesc(size, material, side, edge, sizeOpt, materialOpt, sideOpt, edgeOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "Invitation Card";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }

    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

int moneyPacket()
{
    system("CLS");

    // Local variables
    int size, material, quantity;
    double defaultPrice = 2.00;
    double finalPrice, total;
    char option;

    // Array
    string sizeOpt[2] = { "Portrait", "Landscape" };
    string materialOpt[2] = { "Art Paper", "Textured Paper" };

    double sizeCost[2] = { 1.00, 1.00 };
    double materialCost[] = { 0.00, 0.20 };

    cout << "\n================================= Money Packet ==============================\n";
    cout << left << setw(15) << "Category" << setw(35) << "Options" << setw(20) << "(RM / pack (10 envelopes))";
    cout << "\n-----------------------------------------------------------------------------\n\n";
    cout << fixed << setprecision(2);
    cout << "Default Price: RM" << noshowpos << defaultPrice << endl << endl;

    // Size
    cout << left << setw(15) << "Size" << setw(35) << "1. " + sizeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(35) << "2. " + sizeOpt[1]
        << setw(20) << "Same Price" << endl << endl;

    // Material
    cout << left << setw(15) << "Material" << setw(35) << "1. " + materialOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(35) << "2. " + materialOpt[1]
        << showpos << materialCost[1] << endl << endl;

    do {
        cout << "-----------------------------------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 10 packs, or 0 to cancel): ";
        cin >> quantity;

        if (quantity == 0) {
            return ORDER_CANCELLED;
        }
        while (cin.fail() || (quantity < 10)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        cout << "\nChoose Size (1-2): ";
        cin >> size;
        while (cin.fail() || (size < 1 || size > 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> size;
        }

        cout << "\nChoose Material (1-2): ";
        cin >> material;
        while (cin.fail() || (material < 1 || material > 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> material;
        }

        // Calculation
        finalPrice = defaultPrice;
        finalPrice *= sizeCost[size - 1];
        finalPrice += materialCost[material - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " packs): RM" << total << endl << endl;

        string desc = moneyPacketDesc(size, material, sizeOpt, materialOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "Money Packet";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }

    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

int envelope() {
    system("CLS");

    // Local variables
    int size, material, window, quantity;
    double defaultPrice = 0.20;
    double finalPrice, total;
    char option;

    // Arrays
    string sizeOpt[3] = { "DL", "C5", "C4" };
    string materialOpt[2] = { "80gsm White", "100gsm Cream" };
    string windowOpt[2] = { "No Window", "With Window" };

    double sizeCost[3] = { 1.00, 1.20, 1.40 };
    double materialCost[2] = { 0.00, 0.10 };
    double windowCost[2] = { 0.00, 0.10 };

    cout << "\n===================== Envelope ======================\n";
    cout << left << setw(15) << "Category" << setw(20) << "Options" << setw(20) << "(RM / envelope)";
    cout << "\n-----------------------------------------------------\n\n";
    cout << fixed << setprecision(2);
    cout << "Default Price: RM" << noshowpos << defaultPrice << endl << endl;

    // Size
    cout << left << setw(15) << "Size" << setw(20) << "1. " + sizeOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(20) << "2. " + sizeOpt[1]
        << showpos << (int)(sizeCost[1] * 100) - 100 << "% cost" << endl;
    cout << setw(15) << "" << setw(20) << "3. " + sizeOpt[2]
        << showpos << (int)(sizeCost[2] * 100) - 100 << "% cost" << endl << endl;

    // Material
    cout << left << setw(15) << "Material" << setw(20) << "1. " + materialOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(20) << "2. " + materialOpt[1]
        << showpos << materialCost[1] << endl << endl;

    // Window
    cout << left << setw(15) << "Window" << setw(20) << "1. " + windowOpt[0]
        << setw(20) << "Default" << endl;
    cout << setw(15) << "" << setw(20) << "2. " + windowOpt[1]
        << showpos << windowCost[1] << endl << endl;

    do {
        cout << "-----------------------------------------------------\n";
        cout << "Enter Quantity (Minimum 50 envelopes, or 0 to cancel): ";
        cin >> quantity;

        if (quantity == 0) {
            return ORDER_CANCELLED;
        }
        while (cin.fail() || (quantity < 50)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again: ";
            cin >> quantity;
        }

        cout << "\nChoose Size (1-3): ";
        cin >> size;
        while (cin.fail() || (size < 1 || size > 3)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-3): ";
            cin >> size;
        }

        cout << "\nChoose Material (1-2): ";
        cin >> material;
        while (cin.fail() || (material < 1 || material > 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> material;
        }

        cout << "\nChoose Window Option (1-2): ";
        cin >> window;
        while (cin.fail() || (window < 1 || window > 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-2): ";
            cin >> window;
        }

        // Calculation
        finalPrice = defaultPrice;
        finalPrice *= sizeCost[size - 1];
        finalPrice += materialCost[material - 1];
        finalPrice += windowCost[window - 1];
        finalPrice = ceil(finalPrice * 100) / 100.0;

        total = quantity * finalPrice;
        cout << "\n-----------------------------------------------------";
        cout << noshowpos;
        cout << "\nUnit Price: RM" << finalPrice << endl;
        cout << "\nTotal (" << quantity << " envelopes): RM" << total << endl << endl;

        string desc = envelopeDesc(size, material, window, sizeOpt, materialOpt, windowOpt);
        if (cartCount < MAX_CART_ITEMS) {
            cart[cartCount].serviceName = "Envelope";
            cart[cartCount].description = desc;
            cart[cartCount].quantity = quantity;
            cart[cartCount].unitPrice = finalPrice;
            cart[cartCount].totalPrice = total;
            cartCount++;
            cout << "[Added to cart successfully!]\n" << endl;
            cout << "Continue to order? (Y/N): ";
            cin >> option;
        }
        else {
            return ORDER_ERROR;
        }

    } while (toupper(option) == 'Y'); //toupper
    return ORDER_SUCCESS;       //success, return to mainmenu
}

// Check for low stock items and display warnings
void checkStockWarnings() {
    for (int i = 0; i < 14; i++) {
        if (materials[i].stock <= materials[i].minLevel) {
            cout << "WARNING: " << materials[i].name << " stock is low! Only "
                << materials[i].stock << " left (min: " << materials[i].minLevel << ")\n";
        }
    }
}

// Verify stock availability for all items in cart
bool checkStockAvailability() {
    for (int i = 0; i < cartCount; i++) {
        string serviceName = cart[i].serviceName;
        int quantity = cart[i].quantity;

        // Check stock for each service type
        if (serviceName == "Document" && materials[0].stock < quantity) {
            cout << "Insufficient Paper stock! Only " << materials[0].stock << " left.\n";
            return false;
        }
        else if (serviceName == "Book" && materials[1].stock < quantity) {
            cout << "Insufficient Book stock! Only " << materials[1].stock << " left.\n";
            return false;
        }
        else if (serviceName == "Photo" && materials[2].stock < quantity) {
            cout << "Insufficient Photo paper stock! Only " << materials[2].stock << " left.\n";
            return false;
        }
        else if (serviceName == "ID Card" && materials[3].stock < quantity) {
            cout << "Insufficient ID Card material! Only " << materials[3].stock << " left.\n";
            return false;
        }
        else if (serviceName == "Business Card" && materials[4].stock < quantity) {
            cout << "Insufficient Business Card material! Only " << materials[4].stock << " left.\n";
            return false;
        }
        else if (serviceName == "Sticker" && materials[5].stock < quantity) {
            cout << "Insufficient Sticker material! Only " << materials[5].stock << " left.\n";
            return false;
        }
        else if (serviceName == "Flyer" && materials[6].stock < quantity) {
            cout << "Insufficient Flyer material! Only " << materials[6].stock << " left.\n";
            return false;
        }
        else if (serviceName == "Banner" && materials[7].stock < quantity) {
            cout << "Insufficient Banner material! Only " << materials[7].stock << " left.\n";
            return false;
        }
        else if (serviceName == "Name Tag" && materials[8].stock < quantity) {
            cout << "Insufficient Name Tag material! Only " << materials[8].stock << " left.\n";
            return false;
        }
        else if (serviceName == "T-Shirt" && materials[9].stock < quantity) {
            cout << "Insufficient T-Shirt stock! Only " << materials[9].stock << " left.\n";
            return false;
        }
        else if (serviceName == "Tote Bag" && materials[10].stock < quantity) {
            cout << "Insufficient Tote Bag material! Only " << materials[10].stock << " left.\n";
            return false;
        }
        else if (serviceName == "Invitation Card" && materials[11].stock < quantity) {
            cout << "Insufficient Invitation Card material! Only " << materials[11].stock << " left.\n";
            return false;
        }
        else if (serviceName == "Money Packet" && materials[12].stock < quantity) {
            cout << "Insufficient Money Packet material! Only " << materials[12].stock << " left.\n";
            return false;
        }
        else if (serviceName == "Envelope" && materials[13].stock < quantity) {
            cout << "Insufficient Envelope material! Only " << materials[13].stock << " left.\n";
            return false;
        }
    }
    return true;    // All items have sufficient stock
}

// Update material stock after successful order
void updateMaterialStock(const string& serviceName, int quantity) {
    // Update stock based on service type
    if (serviceName == "Document") {
        materials[0].stock -= quantity; // Reduce Paper Stock
        if (materials[0].stock < 0) materials[0].stock = 0;
    }
    else if (serviceName == "Book") {
        materials[1].stock -= quantity; // Book
        if (materials[1].stock < 0) materials[1].stock = 0;
    }
    else if (serviceName == "Photo") {
        materials[2].stock -= quantity; // Photo
        if (materials[2].stock < 0) materials[2].stock = 0;
    }
    else if (serviceName == "ID Card") {
        materials[3].stock -= quantity; // ID Card
        if (materials[3].stock < 0) materials[3].stock = 0;
    }
    else if (serviceName == "Business Card") {
        materials[4].stock -= quantity; // Business Card
        if (materials[4].stock < 0) materials[4].stock = 0;
    }
    else if (serviceName == "Sticker") {
        materials[5].stock -= quantity; // Sticker
        if (materials[5].stock < 0) materials[5].stock = 0;
    }
    else if (serviceName == "Flyer") {
        materials[6].stock -= quantity; // Flyer
        if (materials[6].stock < 0) materials[6].stock = 0;
    }
    else if (serviceName == "Banner") {
        materials[7].stock -= quantity; // Banner
        if (materials[7].stock < 0) materials[7].stock = 0;
    }
    else if (serviceName == "Name Tag") {
        materials[8].stock -= quantity; // Name Tag
        if (materials[8].stock < 0) materials[8].stock = 0;
    }
    else if (serviceName == "T-Shirt") {
        materials[9].stock -= quantity; // T-Shirt
        if (materials[9].stock < 0) materials[9].stock = 0;
    }
    else if (serviceName == "Tote Bag") {
        materials[10].stock -= quantity; // Tote Bag
        if (materials[10].stock < 0) materials[10].stock = 0;
    }
    else if (serviceName == "Invitation Card") {
        materials[11].stock -= quantity; // Invitation Card
        if (materials[11].stock < 0) materials[11].stock = 0;
    }
    else if (serviceName == "Money Packet") {
        materials[12].stock -= quantity; // Money Packet
        if (materials[12].stock < 0) materials[12].stock = 0;
    }
    else if (serviceName == "Envelope") {
        materials[13].stock -= quantity; // Envelope
        if (materials[13].stock < 0) materials[13].stock = 0;
    }

    // Check for new stock warnings after update
    checkStockWarnings();
}

// Display cart contents with formatting
int displayCart() {

    if (cartCount == 0) {
        cout << "\nYour cart is empty!\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }
    // Display cart header
    cout << left << setw(5) << "\nNo."
        << setw(15) << "Service"
        << setw(60) << "Description"
        << setw(8) << "Qty"
        << setw(12) << "Unit Price"
        << setw(12) << "Total" << endl;
    cout << "\n" << string(113, '-') << endl;   //display 113 '-' symbol

    for (int i = 0; i < cartCount; i++) {       // Display each cart item
        cout << left << setw(5) << i + 1
            << setw(15) << cart[i].serviceName
            << setw(60) << cart[i].description
            << setw(8) << cart[i].quantity
            << setw(12) << fixed << setprecision(2) << cart[i].unitPrice
            << setw(12) << cart[i].totalPrice << endl;
    }
    cout << endl;
    return ORDER_SUCCESS;
}

// View and manage shopping cart
int viewCart() {
    system("CLS");
    setColor(11);
    cout << "=================================================== Your Cart ===================================================";
    setColor(7);

    if (cartCount == 0) {
        cout << "\nYour cart is empty!\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }

    displayCart();  // Show cart contents

    // Calculate grand total
    double grandTotal = 0;
    for (int i = 0; i < cartCount; i++) {
        grandTotal += cart[i].totalPrice;
    }
    cout << "-----------------------------------------------------------------------------------------------------------------\n";
    cout << "\nGrand Total: RM" << fixed << setprecision(2) << grandTotal << endl;
    cout << "-----------------------------------------------------------------------------------------------------------------\n";

    // Check stock availability
    if (!checkStockAvailability()) {
        cout << "Warning: Some items have insufficient stock!\n";
    }

    int option;
    cout << "\n[Options]\n";
    cout << "1. Checkout\n";
    cout << "2. Remove an item\n";
    cout << "3. Clear cart\n";
    cout << "4. Back to Main Menu\n";
    cout << "Choose option (1-4): ";
    cin >> option;

    while (cin.fail() || option < 1 || option > 4) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\nInvalid input! Please enter a number between 1-4: ";
        cin >> option;
    }

    if (option == 1) {
        return 1; // Proceed to checkout
    }
    else if (option == 2) {
        // Remove item from cart
        int itemNo;
        cout << "\nEnter item number to remove (1-" << cartCount << "): ";
        cin >> itemNo;

        while (cin.fail() || itemNo < 1 || itemNo > cartCount) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid item number! Please enter 1-" << cartCount << ": ";
            cin >> itemNo;
        }

        // Move subsequent items forward to fill the gap
        for (int i = itemNo - 1; i < cartCount - 1; i++) {
            cart[i] = cart[i + 1]; // Shift each item one position left
        }
        cartCount--; // Decrease cart item count
        cout << "Item removed!\n";
        system("pause");
        return ORDER_CANCELLED;
    }
    else if (option == 3) {
        // Clear entire shopping cart
        cartCount = 0; // Reset cart count to zero
        cout << "Cart cleared!\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }
    else {
        return ORDER_CANCELLED; // Return to main menu
    }
}

// Process order checkout
int checkout() {
    system("CLS");
    if (cartCount == 0) {
        cout << "Your cart is empty!\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }

    // Check if sufficient stock is available
    if (!checkStockAvailability()) {
        cout << "Cannot proceed with checkout due to insufficient stock.\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }

    // Use global currentOrder and reset order details
    currentOrder = OrderDetails(); // Initialize fresh order

    // Calculate total amount and copy cart items to order
    double grandTotal = 0;
    for (int i = 0; i < cartCount; i++) {
        grandTotal += cart[i].totalPrice;

        // Copy cart item to current order
        OrderItem item;
        item.serviceName = cart[i].serviceName;
        item.description = cart[i].description;
        item.quantity = cart[i].quantity;
        item.unitPrice = cart[i].unitPrice;
        item.totalPrice = cart[i].totalPrice;
        currentOrder.items.push_back(item);
    }
    currentOrder.totalAmount = grandTotal;

    // First confirmation (without discounts and tax)
    char confirm;
    system("CLS");
    cout << "============================================ Checkout Confirmation ============================================\n";
    cout << setw(15) << "Product Name"
        << setw(60) << "Description"
        << setw(10) << "Qty"
        << setw(15) << "Unit Price(RM)"
        << setw(15) << "Total(RM)" << endl << endl;
    cout << "---------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < cartCount; i++) {
        cout << left << setw(15) << cart[i].serviceName
            << setw(60) << cart[i].description
            << setw(10) << cart[i].quantity
            << setw(15) << fixed << setprecision(2) << cart[i].unitPrice
            << setw(15) << cart[i].totalPrice << endl;
    }

    cout << "---------------------------------------------------------------------------------------------------------------\n";
    cout << "Subtotal: RM" << fixed << setprecision(2) << grandTotal << endl;

    cout << "\nProceed to Customer Information? (Y/N): ";
    cin >> confirm;
    while (cin.fail() || (toupper(confirm) != 'Y' && toupper(confirm) != 'N')) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! Please enter Y or N: ";
        cin >> confirm;
    }

    if (toupper(confirm) != 'Y') {
        system("CLS");
        cout << "[Checkout cancelled.]\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }

    // Process customer info
    int customerResult = processCustomer(members, currentOrder);
    if (customerResult == ORDER_CANCELLED) {
        return ORDER_CANCELLED;
    }

    // Calculate tax and final amount
    double serviceTax = currentOrder.totalAmount * 0.06;
    calculateOrderTotals(currentOrder);

    // Second confirmation (with discounts and tax)
    system("CLS");
    cout << "============================================ Final Confirmation ============================================\n\n";
    cout << "Customer\t: " << currentOrder.customerName << endl;
    if (currentOrder.isMember) {
        cout << "Member Discount\t: " << currentOrder.discountPercent << "%" << endl;
    }
    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << setw(15) << "Item"
        << setw(60) << "Description"
        << setw(10) << "Qty"
        << setw(15) << "Unit Price(RM)"
        << setw(15) << "Total(RM)" << endl;
    cout << "\n------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < cartCount; i++) {
        cout << left << setw(15) << cart[i].serviceName
            << setw(60) << cart[i].description
            << setw(10) << cart[i].quantity
            << setw(15) << fixed << setprecision(2) << cart[i].unitPrice
            << setw(15) << cart[i].totalPrice << endl;
    }

    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << "Subtotal\t: RM" << fixed << setprecision(2) << currentOrder.totalAmount << endl;
    cout << "Service Tax (6%): RM" << serviceTax << endl;
    displayDiscountBreakdown(currentOrder);
    cout << "Final Amount\t: RM" << currentOrder.finalAmount << endl;

    cout << "\nProceed to payment? (Y/N): ";
    cin >> confirm;
    while (cin.fail() || (toupper(confirm) != 'Y' && toupper(confirm) != 'N')) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! Please enter Y or N: ";
        cin >> confirm;
    }

    if (toupper(confirm) != 'Y') {
        system("CLS");
        cout << "[Checkout cancelled.]\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }

    // Select payment method
    int paymentResult = paymentMethod(currentOrder);
    if (paymentResult == ORDER_CANCELLED) {
        return ORDER_CANCELLED;
    }

    // Create new order
    order newOrder;
    newOrder.orderId = orderCounter++;

    // Save order
    newOrder.items = currentOrder.items;
    newOrder.totalAmount = currentOrder.totalAmount;
    newOrder.discountAmount = currentOrder.discountAmount;
    newOrder.finalAmount = currentOrder.finalAmount;
    newOrder.customerName = currentOrder.customerName;
    newOrder.paymentMethod = currentOrder.paymentMethod;
    newOrder.date = getCurrentDate();

    // Add to order history
    OrderHistory.push_back(newOrder);

    // Update inventory
    for (int i = 0; i < cartCount; i++) {
        updateMaterialStock(cart[i].serviceName, cart[i].quantity);
    }

    // Clear cart
    cartCount = 0;

    // Display receipt
    displayReceipt(currentOrder);

    cout << "\nThank you for purchasing! Order ID: " << newOrder.orderId << endl;
    pressAnyKeyToBack();
    return ORDER_SUCCESS;
}

// Validate phone number format (exactly 10 digits)
bool ValidPhone(const string& phone) {
    // Allow '0' for cancellation
    if (phone == "0") {
        return true; // Special handling for cancellation
    }

    if (phone.length() != 10) {
        return false;
    }

    // Check if all characters are digits
    for (int i = 0; i < (int)phone.length(); i++) {
        if (!isdigit(phone[i])) {
            return false;
        }
    }
    return true;
}

// Verify if phone number belongs to existing member
int verifyMember(const vector<Member>& members, const string& phone) {
    for (int i = 0; i < (int)members.size(); i++) {
        if (members[i].phone == phone) {
            return i; // Return member index if found
        }
    }
    return -1; // Return -1 if not found
}

// Process customer information and apply discounts
int processCustomer(vector<Member>& members, OrderDetails& order) {
    int choice, currentIndex = -1;
    double memberDiscount = 0.0;
    double minSpendDiscount = 0.0;

    do {
        system("CLS");
        cout << "===================== Payment: Member Login =====================\n";
        cout << "\n1. I'm member\n";
        cout << "2. Register as new member\n";
        cout << "3. Continue as guest\n";
        cout << "4. Back to checkout page\n";
        cout << "Choose option (1-4): ";
        cin >> choice;

        // Validate input
        while (cin.fail() || choice < 1 || choice > 4) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter again (1-4): ";
            cin >> choice;
        }

        if (choice == 0) {
            return ORDER_CANCELLED;
        }

        switch (choice) {
        case 1: { // Existing member login
            string phone;
            int index = -1;

            cin.ignore();

            do {
                cout << "\nEnter your phone number (or 0 to cancel): ";
                cin >> phone;

                if (phone == "0") {
                    cout << "Member login cancelled.\n";
                    break; // Return to main menu
                }

                // Validate phone number format
                while (cin.fail() || !ValidPhone(phone)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "\nInvalid format. Please enter exactly 10 digits (or 0 to cancel): ";
                    cin >> phone;

                    if (phone == "0") {
                        cout << "\nMember login cancelled.\n";
                        break;
                    }
                }
                if (phone == "0") { // Additional check to prevent error
                    break;
                }

                index = verifyMember(members, phone);
                if (index == -1) {
                    cout << "\nPhone number not found in our system. Please try again.\n";
                }

            } while (index == -1);

            // Check if user cancelled or phone not found
            if (phone == "0" || index == -1) {
                continue; //screen will refresh, so can get name and phone number
            }

            currentIndex = index;
            order.customerName = members[index].name;
            order.phone = members[index].phone;
            order.isMember = true;
            memberDiscount = 10.0; // 10% discount for existing members
            cout << "\nWelcome back " << members[index].name << "!\n";
            break;
        }

        case 2: { // Register new member
            string name, phone;

            cin.ignore();
            cout << "\nEnter your name: ";
            getline(cin, name);

            cout << "\nEnter your phone number (10 digits, or 0 to cancel): ";
            cin >> phone;

            // Validate phone number format
            while (cin.fail() || !ValidPhone(phone)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "\nInvalid phone number! Please enter again (10 digits, or 0 to cancel): ";
                cin >> phone;
            }

            if (phone == "0") {
                cout << "Registration cancelled.\n";
                continue; //screen will refresh, so can get name and phone number
            }

            // Add new member to vector
            members.push_back({ name, phone });
            currentIndex = members.size() - 1;

            // Set order details for new member
            order.customerName = members[currentIndex].name;
            order.phone = members[currentIndex].phone;
            order.isMember = true;
            memberDiscount = 5.0; // 5% discount for new members
            cout << "\nWelcome " << members[currentIndex].name << "!\n";
            break;
        }

        case 3: { // Guest checkout
            currentIndex = -1;
            order.isMember = false;
            memberDiscount = 0.0; // No member discount for guests

            cin.ignore();
            cout << "\nEnter your name: ";
            getline(cin, order.customerName);

            string phone;
            do {
                cout << "\nEnter your phone number (10 digits): ";
                cin >> phone;

                if (phone == "0") {
                    cout << "\n[Checkout cancelled.]\n";
                    return ORDER_CANCELLED;
                }

                // Validate phone number format
                while (cin.fail() || !ValidPhone(phone)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "\nInvalid format! Please enter exactly 10 digits: ";
                    cin >> phone;
                }
            } while (!ValidPhone(phone));

            order.phone = phone;
            break;
        }
        case 4: // Return to checkout page
            system("CLS");
            return ORDER_CANCELLED;
        }

        // Exit loop if customer processing was successful
        if (choice != 0) {
            break;
        }

    } while (true);

    // Apply minimum spend discount (for both members and guests)
    if (order.totalAmount >= 200) {
        minSpendDiscount = 15.0; // 15% discount for orders ≥ RM200
    }
    else if (order.totalAmount >= 100) {
        minSpendDiscount = 10.0; // 10% discount for orders ≥ RM100
    }
    else if (order.totalAmount >= 50) {
        minSpendDiscount = 5.0;  // 5% discount for orders ≥ RM50
    }
    else {
        minSpendDiscount = 0.0;  // No minimum spend discount
    }

    order.memberDiscountPercent = order.isMember ? memberDiscount : 0.0;
    order.minimumSpendDiscountPercent = minSpendDiscount;
    calculateOrderTotals(order);

    // Display discount information
    cout << fixed << setprecision(2);
    cout << "\n[Discount Information]\n\n";

    cout << "Subtotal\t: RM " << order.totalAmount << endl;
    cout << "Service Tax (6%): RM " << order.totalAmount * 0.06 << endl;
    cout << "Subtotal with Tax: RM " << order.totalAmount * 1.06 << endl;
    displayDiscountBreakdown(order);

    cout << "\nFinal Amount\t: RM " << order.finalAmount << endl;

    system("pause");
    return ORDER_SUCCESS;
}

// Select and process payment method
int paymentMethod(OrderDetails& order) {
    int option;

    do {
        system("CLS");
        setColor(11);
        cout << "\n=============== Payment Method ===============\n\n";
        setColor(7);
        cout << "Payable Amount: RM " << fixed << setprecision(2) << order.finalAmount << endl;
        cout << "\n----------------------------------------------\n";
        cout << "1. Touch 'n Go eWallet\n\n";
        cout << "2. Online Banking\n\n";
        cout << "3. Credit/Debit Card\n\n";
        cout << "4. Cancel Payment\n\n";
        cout << "5. Back to previous menu\n";
        cout << "\n----------------------------------------------\n";
        cout << "Choose payment method (1-5): ";
        cin >> option;

        while (cin.fail() || option < 1 || option > 5) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter again (1-5): ";
            cin >> option;
        }

        switch (option) {
        case 1:
            system("CLS");
            order.paymentMethod = "Touch 'n Go eWallet";
            switch (eWalletPayment(order)) {
            case ORDER_CANCELLED:
                break; // Back to Payment Menu
            case ORDER_SUCCESS:
                return ORDER_SUCCESS;
            }
            break;

        case 2:
            system("CLS");
            order.paymentMethod = "Online Banking";
            switch (onlineBanking(order)) {
            case ORDER_CANCELLED:
                break;
            case ORDER_SUCCESS:
                return ORDER_SUCCESS;
            }
            break;

        case 3:
            system("CLS");
            order.paymentMethod = "Credit/Debit Card";
            switch (cardPayment(order)) {
            case ORDER_CANCELLED:
                break;
            case ORDER_SUCCESS:
                return ORDER_SUCCESS;
            }
            break;

        case 4:
        case 5:
            order.paymentMethod = "Payment Cancelled";
            return ORDER_CANCELLED;
        }

    } while (true);
}

// Process Touch 'n Go eWallet payment
int eWalletPayment(OrderDetails& order) {
    system("CLS");
    cout << "\n================= Touch 'n Go eWallet =================\n";
    cout << "\nAmount to pay: RM " << order.finalAmount << endl;
    cout << "------------------------------------------------------\n";

    string phoneNumber;
    cout << "Enter your TNG eWallet phone number (or 0 to cancel): ";
    cin >> phoneNumber;

    // Check for cancellation
    if (phoneNumber == "0") {
        cout << "\n[Payment cancelled.]\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }

    // Simple phone number validation
    while (phoneNumber.length() != 10) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid phone number! Please enter again (10 digits, or 0 to cancel): ";
        cin >> phoneNumber;

        if (phoneNumber == "0") {
            cout << "Cancelled.\n";
            return ORDER_CANCELLED;
        }
    }

    // Final confirmation
    cout << "\nConfirm payment of RM " << order.finalAmount << "? (Y/N): ";
    char confirm;
    cin >> confirm;

    if (toupper(confirm) != 'Y') {
        cout << "\n[Payment cancelled.]\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }

    cout << "\n[Processing payment...]\n";
    system("pause");

    cout << "\n[Payment successful!]\n";
    cout << "RM " << order.finalAmount << " has been deducted from your eWallet.\n";

    deliveryAddress(order);
    return ORDER_SUCCESS;
}

// Process online banking payment
int onlineBanking(OrderDetails& order) {
    system("CLS");
    cout << "\n================ Online Banking ================\n";
    cout << "\nAmount to pay: RM " << order.finalAmount << endl;
    cout << "------------------------------------------------\n";
    cout << "Please transfer to\n";
    cout << "Bank: Public Bank Berhad\n";
    cout << "Account No: 3184-5678-9012\n";
    cout << "Account Name: CTRL+P Printing Services\n";
    cout << "------------------------------------------------\n";

    string referenceNo;
    cout << "Enter transaction reference number (or 0 to cancel): ";
    cin >> referenceNo;

    // Check for cancellation
    if (referenceNo == "0") {
        cout << "\n[Payment cancelled.]\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }

    // Final confirmation
    cout << "\nConfirm payment of RM " << order.finalAmount << "? (Y/N): ";
    char confirm;
    cin >> confirm;

    if (toupper(confirm) != 'Y') {
        cout << "\n[Payment cancelled.]\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }

    cout << "\n[Verifying payment...]\n";
    system("pause");

    cout << "\n[Payment successful!]\n";
    cout << "Reference No: " << referenceNo << endl;

    deliveryAddress(order);
    return ORDER_SUCCESS;
}

// Process credit/debit card payment
int cardPayment(OrderDetails& order) {
    system("CLS");
    cout << "\n================ Credit/Debit Card ================\n";
    cout << "\nAmount to pay: RM " << order.finalAmount << endl;
    cout << "----------------------------------------------------\n";

    string cardNumber;
    cout << "Enter card number (16 digits, or 0 to cancel): ";
    cin >> cardNumber;

    // Check for cancellation
    if (cardNumber == "0") {
        cout << "\n[Payment cancelled.]\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }

    // Simple card number validation
    if (cardNumber.length() != 16) {
        cout << "Invalid card number! Must be 16 digits.\n";
        system("pause");
        return ORDER_CANCELLED;
    }

    string expiryDate, cvv;
    cout << "\nEnter expiry date (MM/YY): ";
    cin >> expiryDate;
    cout << "\nEnter CVV (3 digits): ";
    cin >> cvv;

    // Final confirmation
    cout << "\nConfirm payment of RM " << order.finalAmount << "? (Y/N): ";
    char confirm;
    cin >> confirm;

    if (toupper(confirm) != 'Y') {
        cout << "\n[Payment cancelled.]\n";
        pressAnyKeyToBack();
        return ORDER_CANCELLED;
    }

    cout << "\n[Processing payment...]\n";
    system("pause");

    cout << "\n[Payment successful!]\n";
    cout << "RM " << order.finalAmount << " has been charged to your card.\n";

    deliveryAddress(order);
    return ORDER_SUCCESS;
}

// Get delivery address from customer
void deliveryAddress(OrderDetails& order) {
    cin.ignore(); // Clear input buffer
    cout << "\n[Please enter delivery address]\n";
    cout << "Address: ";
    getline(cin, order.deliveryAddress);

    cout << "\n[Delivery address saved!]\n";
    system("pause");
}

// Display receipt with proper formatting
void displayReceipt(OrderDetails& order) {
    // Recalculate totals to ensure accuracy
    order.totalAmount = 0.0;
    order.date = getCurrentDate();
    for (size_t i = 0; i < order.items.size(); ++i) {
        OrderItem& item = order.items[i];
        item.totalPrice = item.quantity * item.unitPrice;
        order.totalAmount += item.totalPrice;
    }

    double serviceTax = order.totalAmount * 0.06; // 6% service tax
    double subtotal = order.totalAmount + serviceTax;
    calculateOrderTotals(order);

    system("CLS");
    cout << "\n\n";

    cout << "============================================================================================================" << endl << endl;
    cout << "\t\t\t\t\t\t[RECEIPT]" << endl << endl;
    cout << "\t\t\t\t\tCTRL+P PRINTING SERVICES" << endl << endl;
    cout << "\t\t\t123, JALAN GASING, TAMAN BUNGA RAYA, 52200, KUALA LUMPUR." << endl << endl;
    cout << "============================================================================================================" << endl << endl;
    cout << "Name\t: " << order.customerName << endl;
    cout << "Phone\t: " << order.phone << endl;
    cout << "Address\t: " << order.deliveryAddress << endl;
    cout << "Date\t: " << order.date << endl << endl;
    cout << "============================================================================================================" << endl;

    // Item list
    cout << setw(15) << "Product Name"
        << setw(60) << "Description"
        << setw(10) << "Qty"
        << setw(15) << "Unit Price(RM)"
        << setw(15) << "Total(RM)" << endl << endl;
    cout << "------------------------------------------------------------------------------------------------------------" << endl;
    for (size_t i = 0; i < order.items.size(); ++i) {
        const OrderItem& item = order.items[i];
        cout << setw(15) << item.serviceName
            << setw(60) << item.description
            << setw(10) << item.quantity
            << setw(15) << fixed << setprecision(2) << item.unitPrice
            << setw(15) << item.totalPrice << endl << endl;
    }

    cout << "============================================================================================================" << endl << endl;
    cout << fixed << setprecision(2);
    cout << "Service tax (6%)\t: RM " << serviceTax << endl;
    cout << "Subtotal\t\t: RM " << subtotal << endl;

    displayDiscountBreakdown(order);

    cout << "------------------------------------------------------------------------------------------------------------" << endl << endl;
    cout << "TOTAL PAYABLE\t\t: RM " << order.finalAmount << endl;
    cout << "------------------------------------------------------------------------------------------------------------" << endl << endl;
    cout << "Payment Method\t\t: " << order.paymentMethod << endl;
    cout << "------------------------------------------------------------------------------------------------------------" << endl << endl;
    cout << "[Your order will be shipped within 3-5 days.]" << endl << endl;
    cout << "[Thank you for choosing CTRL+P, BYE!]" << endl;
}

// Display order history
void orderHistory() {
    system("CLS");
    setColor(11);
    cout << "================================================== Order History ==================================================\n";
    setColor(7);

    if (OrderHistory.empty()) {
        cout << "No order history available.\n";
        pressAnyKeyToBack();
        return;
    }

    // Display each order in history
    for (const auto& order : OrderHistory) {
        cout << "Order ID: " << order.orderId << endl 
            << "Date: " << order.date << endl;
        cout << "-------------------------------------------------------------------------------------------------------------------\n";

        cout << left << setw(15) << "Product Name"
            << setw(60) << "Description"
            << setw(10) << "Qty"
            << setw(15) << "Unit Price"
            << setw(15) << "Total" << endl;
        cout << "-------------------------------------------------------------------------------------------------------------------\n";

        // Display items for each order
        for (const auto& item : order.items) {
            cout << left << setw(15) << item.serviceName
                << setw(60) << item.description
                << setw(10) << item.quantity
                << setw(15) << fixed << setprecision(2) << item.unitPrice
                << setw(15) << item.totalPrice << endl;
        }

        cout << "-------------------------------------------------------------------------------------------------------------------\n";
        cout << "Order Total: RM" << fixed << setprecision(2) << order.totalAmount << endl;
    }
    pressAnyKeyToBack();
    system("CLS");
}

// Staff management menu
void staffMenu() {
    int choice;
    do {
        system("CLS");
        setColor(11);
        cout << "========== Staff Menu ==========\n" << endl;
        setColor(7);
        cout << "1. View Customer Sales Report" << endl;
        cout << "2. Stock Control" << endl;
        cout << "3. Logout" << endl;
        cout << "Choose an option (1-3): ";
        cin >> choice;

        while (cin.fail() || (choice < 1 || choice > 3)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\nInvalid input. Please enter again (1-3): ";
            cin >> choice;
        }
        switch (choice) {
        case 1:
            salesreport();
            break;
        case 2:
            stockControl();
            break;
        case 3:
            return; // Logout
        }
    } while (true);
}

// Generate sales reports
void salesreport() {
    system("CLS");
    setColor(11);
    cout << "==================== Sales Report ====================\n\n";
    setColor(7);

    if (OrderHistory.empty()) {
        cout << "No sales data available.\n";
        pressAnyKeyToBack();
        return;
    }

    int choice;
    cout << "1. View All Sales Report\n";
    cout << "2. View Daily Sales Report\n"; 
    cout << "3. Back to Staff Menu\n";
    cout << "Choose option (1-3): ";

    cin >> choice;

    while (cin.fail() || (choice < 1 || choice > 3)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\nInvalid input. Please enter again (1-3): ";
        cin >> choice;
    }

    if (choice == 3) {
        return;
    }

    if (choice == 1) {
        generateAllSalesReport();
    }
    else if (choice == 2) {
        generateDailySalesReport();
    }
    salesreport();
}

void generateAllSalesReport() {
    const int NUM_CATEGORIES = 14;
    string categories[NUM_CATEGORIES] = {
        "Document", "Book", "Photo", "ID Card",
        "Business Card", "Sticker", "Flyer", "Banner",
        "Name Tag", "T-Shirt", "Tote Bag",
        "Invitation Card", "Money Packet", "Envelope"
    };

    int totalCategoryCount[NUM_CATEGORIES] = { 0 };
    double totalRevenue = 0.0;
    int totalOrders = 0;
    int totalItemsSold = 0;

    for (const auto& order : OrderHistory) {
        totalOrders++;
        totalRevenue += order.finalAmount;
        for (const auto& item : order.items) {
            totalItemsSold += item.quantity;
            for (int i = 0; i < NUM_CATEGORIES; i++) {
                if (item.serviceName == categories[i]) {
                    totalCategoryCount[i] += item.quantity;
                }
            }
        }
    }

    system("CLS");
    setColor(11);
    cout << "=============== All Sales Report ===============\n\n";
    setColor(7);
    cout << "Total Orders: " << totalOrders << endl;
    cout << "Total Items Sold: " << totalItemsSold << endl;
    cout << "Total Revenue: RM" << fixed << setprecision(2) << totalRevenue << endl;

    if (totalOrders > 0) {
        cout << "Average Order Value: RM" << fixed << setprecision(2)
            << (totalRevenue / totalOrders) << endl;
    }
    else {
        cout << "No sales recorded.\n";
    }

    cout << left << setw(20) << "Category"
        << right << setw(10) << "Quantity" << "   " << "Items" << endl;
    cout << string(40, '-') << endl;

    for (int i = 0; i < NUM_CATEGORIES; i++) {
        cout << left << setw(20) << categories[i]
            << right << setw(10) << totalCategoryCount[i]
            << "   items" << endl;
    }

    pressAnyKeyToBack();
}

void generateDailySalesReport() {
    string currentDate = getCurrentDate();

    const int NUM_CATEGORIES = 14;
    string categories[NUM_CATEGORIES] = {
        "Document", "Book", "Photo", "ID Card",
        "Business Card", "Sticker", "Flyer", "Banner",
        "Name Tag", "T-Shirt", "Tote Bag",
        "Invitation Card", "Money Packet", "Envelope"
    };

    int dailyCategoryCount[NUM_CATEGORIES] = { 0 };
    double dailyRevenue = 0.0;
    int dailyOrders = 0;
    int dailyItemsSold = 0;

    for (const auto& order : OrderHistory) {
        if (order.date == currentDate) {
            dailyOrders++;
            dailyRevenue += order.finalAmount;
            for (const auto& item : order.items) {
                dailyItemsSold += item.quantity;
                for (int i = 0; i < NUM_CATEGORIES; i++) {
                    if (item.serviceName == categories[i]) {
                        dailyCategoryCount[i] += item.quantity;
                    }
                }
            }
        }
    }

    system("CLS");
    setColor(11);
    cout << "=============== Daily Sales Report ===============\n\n";
    setColor(7);
    cout << "Date: " << currentDate << endl;
    cout << "Total Orders Today: " << dailyOrders << endl;
    cout << "Total Items Sold Today: " << dailyItemsSold << endl;
    cout << "Total Revenue Today: RM" << fixed << setprecision(2) << dailyRevenue << endl;

    if (dailyOrders > 0) {
        cout << "Average Order Value Today: RM" << fixed << setprecision(2)
            << (dailyRevenue / dailyOrders) << endl;
    }
    else {
        cout << "No sales recorded for today.\n";
    }

    cout << left << setw(20) << "Category"
        << right << setw(10) << "Quantity" << "   " << "Items" << endl;
    cout << string(40, '-') << endl;

    for (int i = 0; i < NUM_CATEGORIES; i++) {
        cout << left << setw(20) << categories[i]
            << right << setw(10) << dailyCategoryCount[i]
            << "   items" << endl;
    }

    pressAnyKeyToBack();
}

// Stock control management
void stockControl() {
    int choice;
    do {
        system("CLS");
        setColor(11);
        cout << "==================== Stock Control ====================\n\n";
        setColor(7);
        cout << "1. View Stock\n";
        cout << "2. Edit Stock\n";
        cout << "3. Back\n";
        cout << "Choose an option (1-3): ";
        cin >> choice;

        while (cin.fail() || (choice < 1 || choice > 3)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\nInvalid input. Please enter again: ";
            cin >> choice;
        }

        switch (choice) {
        case 1: { // View Stock
            system("CLS");
            setColor(11);
            cout << "==================== View Stock ====================\n\n";
            setColor(7);

            cout << left << setw(20) << "Material"
                << setw(15) << "In Stock"
                << setw(15) << "Minimum Level" << endl;
            cout << "----------------------------------------------\n";

            for (int i = 0; i < 14; i++) {
                cout << left << setw(20) << materials[i].name
                    << setw(15) << materials[i].stock
                    << setw(15) << materials[i].minLevel;

                if (materials[i].stock <= materials[i].minLevel) {
                    setColor(12); // Red color for low stock
                    cout << " [LOW STOCK]";
                    setColor(7); // Reset color
                }
                cout << endl;
            }

            cout << "----------------------------------------------\n";
            pressAnyKeyToBack();
            break;
        }

        case 2: { // Edit Stock
            system("CLS");
            setColor(11);
            cout << "================= Edit Stock =================\n\n";
            setColor(7);

            cout << left << setw(5) << "No."
                << setw(20) << "Material"
                << setw(15) << "Current Stock" << endl;
            cout << "----------------------------------------------\n";

            for (int i = 0; i < 14; i++) {
                cout << left << setw(5) << i + 1
                    << setw(20) << materials[i].name
                    << setw(15) << materials[i].stock << endl;
            }

            cout << "----------------------------------------------\n";

            int idx;
            cout << "Select a material (1-14), or 0 to cancel: ";
            cin >> idx;

            if (idx == 0) {
                cout << "Edit cancelled.\n";
                pressAnyKeyToBack();
                break;
            }

            while (cin.fail() || idx < 1 || idx > 14) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid selection. Please enter again (1-14): ";
                cin >> idx;
            }

            int amount;
            cout << "Enter new stock quantity for " << materials[idx - 1].name
                << " (0 to cancel): ";
            cin >> amount;
            while (cin.fail() || amount < 0) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid stock amount. Please enter again: ";
                cin >> amount;
            }

            if (amount == 0) {
                cout << "Edit cancelled.\n";
            }
            else {
                materials[idx - 1].stock = amount;
                cout << materials[idx - 1].name
                    << " stock updated to " << amount << ".\n";
            }
            pressAnyKeyToBack();
            break;
        }
        case 3:
            return; // Back to staff menu
        }
    } while (true);
}
