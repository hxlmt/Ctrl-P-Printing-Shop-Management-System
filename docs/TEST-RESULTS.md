# Printing Shop — Changes and test results

## Source version

This package contains the final code.cpp with:

1. The missing <cmath> include, resolving undeclared ceil build errors.
2. Shared tax-inclusive discount calculation for preview, final confirmation and receipt.
3. Separate membership and minimum-spend percentages, displayed for guests and members alike.
4. A combined discount amount consistently shown across all three screens.

The final code.cpp is copied without functional modification from the previously delivered final source.

## Verification environment

Windows, MSYS2 UCRT64 g++ 16.1.0, C++17, Python 3.14.5 for the runner.

The standalone program compiles directly and its opening-menu exit path was checked. Automated tests execute the real application entry point and order/payment functions. Only console clearing/pausing and _getch waiting are replaced in the test build; the delivered application has no such test replacements.

## Results

| Scenario | Expected outcome | Result |
| --- | --- | --- |
| guest-bank | RM10 subtotal, no discount, simulated banking, RM10.60 payable | Pass |
| member-card | RM10 subtotal, 10% member discount, simulated card, RM9.54 payable | Pass |
| new-member-wallet | RM10 subtotal, 5% new-member discount, simulated wallet, RM10.07 payable | Pass |
| large-guest-bank | RM212 subtotal, 15% spending discount, RM191.01 payable | Pass |
| large-member-card | RM212 subtotal, 10% member + 15% spending discount, RM168.54 payable | Pass |
| large-new-member-wallet | RM212 subtotal, 5% new-member + 15% spending discount, RM179.78 payable | Pass |
| cancel | Keep cart; do not create order or deduct stock | Pass |
| insufficient-stock | Block checkout when requested document quantity exceeds paper stock | Pass |

Each successful order asserts:

- Exactly one order-history entry, with expected item quantity and payment method.
- Expected stock decrease and cart clearing.
- Saved fictional delivery address.
- Identical displayed discount amounts in preview, final confirmation and receipt.
- Identical displayed final payable amounts in all three places.
- Numerical agreement between the live order and saved history totals.

A snapshot is stored in [test-results.json](test-results.json). Reproduce results using the README's test commands.

## Scope and limits

These are automated console integration tests with synthetic data, not manual keyboard tests of every screen. No real card, wallet or bank transaction occurred.

The tests use Document Printing orders. They do not certify all fourteen product configurations, arbitrary invalid credentials/payment details, staff reports, or every multi-item stock boundary. All application state is session-only.

Configured charge and discount values are the source project's demo rules; no tax or accounting compliance claim is made.

