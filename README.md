# Ctrl + P Printing Shop Management System

A Windows console application written in C++ for configuring printing orders, managing a shopping cart, applying discounts, simulating checkout, and reviewing stock and sales.

## Features

| Area | Functionality |
| --- | --- |
| Printing services | Configure product-specific options and quantities; calculate prices; add items to a cart |
| Cart | View and remove items, then proceed to checkout |
| Customer checkout | Continue as a guest, identify an existing member, or register a member during checkout |
| Discounts | Apply membership and minimum-spend discounts with consistent preview, final confirmation, and receipt details |
| Payments | Simulate Touch 'n Go eWallet, online banking, or credit/debit card payment |
| Orders | Collect a delivery address, print a console receipt, and view orders completed during the current session |
| Inventory | Check availability before checkout, deduct stock after completed orders, inspect stock and low-stock warnings, and restock through the staff menu |
| Staff reports | Review all-sales and current-day sales summaries |

Available products: documents, books, photos, ID cards, business cards, stickers, flyers, banners, name tags, T-shirts, tote bags, invitation cards, money packets, and envelopes.

## Requirements

- **Windows**
- A **C++17-compatible compiler** with Windows headers, such as MSYS2 UCRT64 `g++`, available on PATH
- No third-party C++ packages, database server, API keys, or web server

The application uses `windows.h`, `conio.h`, console colours, and Windows console commands. Linux/macOS support has not been implemented.

## Build and run

Clone this repository, then open PowerShell in the project folder:

```powershell
git clone https://github.com/hxlmt/Ctrl-P-Printing-Shop-Management-System.git
cd Ctrl-P-Printing-Shop-Management-System
g++ -std=c++17 code.cpp -o PrintingShop.exe
.\PrintingShop.exe
```

The application entry point and implementation are in **code.cpp**. Build that file directly; the test source is kept separately under `tests/`.

The current source includes `<cmath>`, required by its `ceil` price calculations. No additional compiler include workaround is needed.

## Demo access

Customers can choose **Customer** from the opening menu and shop without a staff account.

**Staff login**

| Username | Password |
| --- | --- |
| admin | 123 |

**Seeded members**

| Name | Phone used for member lookup |
| --- | --- |
| Alice | 0123456789 |
| Ken | 0987654321 |

These are built-in demo records. Member lookup uses a phone number, not a separate password.

## Example customer workflow

1. Select **Customer → Document Printing**.
2. Enter a quantity and select printing type, colour mode, size, paper quality and sides.
3. Return to the main menu and choose **View Cart** or **Checkout**.
4. Confirm the order and choose guest/member checkout.
5. Review the charge, membership discount, minimum-spend discount and final amount.
6. Select a simulated payment method, enter demo details, and confirm.
7. Enter a fictional delivery address and review the receipt.
8. View order history, or return to the opening menu to inspect staff reports and stock.

All payments are simulated locally. No funds are transferred.

## Pricing and discount rules

The following describe this project's demonstration rules:

- **Membership:** existing members receive 10%; newly registered members receive 5%; guests receive 0%.
- **Minimum spend:** determined by the pre-charge cart subtotal.

| Cart subtotal | Minimum-spend discount |
| --- | --- |
| Below RM50 | 0% |
| RM50 to below RM100 | 5% |
| RM100 to below RM200 | 10% |
| RM200 or more | 15% |

Membership and minimum-spend percentages are **added together**. The combined discount is applied to the cart subtotal **after the configured 6% service charge**.

```text
Amount including charge = cart subtotal × 1.06
Combined discount rate  = membership rate + minimum-spend rate
Discount amount         = amount including charge × combined discount rate
Final payable amount    = amount including charge − discount amount
```

For a **guest** with a cart subtotal of **RM212.00**:

| Item | Displayed value |
| --- | --- |
| Configured 6% charge | RM12.72 |
| Amount including charge | RM224.72 |
| Membership discount | 0% |
| Minimum-spend discount | 15% |
| Total discount amount | RM33.71 |
| Final payable amount | RM191.01 |

Preview, final confirmation, and receipt use the same calculation and show the same total discount and payable amount. Discount components are shown as percentages, with one combined currency amount, avoiding independently rounded component amounts that do not add up.

Money is displayed to two decimal places; the program retains floating-point values internally. The configured charge and discounts are assignment settings, not a statement of current tax requirements.

## Project structure

```text
.
├── code.cpp
├── README.md
├── .gitignore
├── docs/
│   ├── TEST-RESULTS.md
│   └── test-results.json
└── tests/
    ├── flow_tests.cpp
    └── run_tests.py
```

## Tests

Application builds do not require Python. To reproduce the included tests, install Python 3 and run these commands from the repository root:

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 tests/flow_tests.cpp -o build/flow_tests.exe
python tests/run_tests.py
```

The test runner writes logs and result JSON under the ignored `build/` directory.

Eight automated scenarios cover checkout, all three simulated payment choices, combined discounts, cancellation, and insufficient stock. See [test results and scope](docs/TEST-RESULTS.md).

## Current limitations

- Members, orders and stock changes are stored **in memory** and reset when the program closes.
- Staff login is hard-coded, and member identification is phone-based. This is an academic demonstration, not production authentication.
- Payment details are used only by the local simulation; payment authorization is not integrated.
- Console layout, colours, `pause` and `_getch` require an interactive Windows terminal.
- Tests cover Document Printing order scenarios, not every product option, staff operation, invalid payment input, or stock combination.
- Screenshots and individual team contributions are not included in this package; add verified project images and accurate attribution if desired.

