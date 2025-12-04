#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    char repeat = 'Y';
    double totalAllBookings = 0.0;

    do {
        int room, night;
        double subtotal, discount, afterDiscount, promoAmount, finalTotal;

        cout << "==================================================\n";
        cout << "\tFTMK GRAND HOTEL BOOKING SYSTEM\n";
        cout << "==================================================\n";
        cout << "1. Standard Room - RM150.00 per night\n";
        cout << "2. Deluxe Room    - RM200.00 per night\n";
        cout << "3. Suite Room     - RM300.00 per night\n";
        cout << "--------------------------------------------------\n\n";

        cout << "Enter room type (1-3) : ";
        cin >> room;

        cout << "Enter number of nights : ";
        cin >> night;

        int pricePerNight = getPrice(room);
        if (pricePerNight == 0) {
            cout << "Invalid room number.\n";
            continue;
        }

        computeAmounts(night, pricePerNight, subtotal, discount, afterDiscount);

        char promo;
        cout << "\nDo you have promo code? (Y/N) : ";
        cin >> promo;

        if (promo == 'y' || promo == 'Y') {
            promoAmount = applyPromo(afterDiscount);
            finalTotal = afterDiscount - promoAmount;
        }
        else {
            promoAmount = 0;
            finalTotal = afterDiscount;
        }


        totalAllBookings = overalltotal(totalAllBookings, finalTotal);

        displaySummary(room, night, subtotal, discount, promoAmount, finalTotal);
        displayMessage(finalTotal);

        cout << "\nDo you want to add another room? (Y/N) : ";
        cin >> repeat;

    } while (repeat == 'y' || repeat == 'Y');

    // Display the final overall total
    cout << "\n==================================================\n";
    cout << "          OVERALL TOTAL FOR ALL BOOKINGS\n";
    cout << "==================================================\n";
    cout << fixed << setprecision(2);
    cout << "Overall Total: RM" << totalAllBookings << endl;
    cout << "==================================================\n";

    return 0;
}

// Function definitions

int getPrice(int roomType) {
    switch (roomType) {
    case 1: cout << "\nYou have selected Standard Room.\n"; return 150;
    case 2: cout << "\nYou have selected Deluxe Room.\n"; return 200;
    case 3: cout << "\nYou have selected Suite Room.\n"; return 300;
    default: return 0;
    }
}

double calculateDiscount(int nights, double subtotal) {
    if (nights >= 3 && nights <= 5)
        return subtotal * 0.05;
    else if (nights > 5)
        return subtotal * 0.10;
    else
        return 0;
}

void computeAmounts(int nights, int price, double& subtotal, double& discount, double& afterDiscount) {
    subtotal = nights * price;
    discount = calculateDiscount(nights, subtotal);
    afterDiscount = subtotal - discount;
}

double applyPromo(double amount) {
    return amount * 0.10;
}

void displayMessage(double finalTotal) {
    cout << "-------------------------------------------------------\n";
    if (finalTotal > 1200)
        cout << "You are eligible for free airport transfer.\n";
    else if (finalTotal < 300)
        cout << "Enjoy your vacation.\n";
    else
        cout << "Thank you for booking with FTMK Grand Hotel.\n";
    cout << "-------------------------------------------------------\n";
}

void displaySummary(int roomType, int nights, double subtotal, double discount, double promo, double finalTotal) {
    cout << "\n-----------------BOOKING SUMMARY------------------\n";
    cout << fixed << setprecision(2);
    cout << "Room Type       : "
        << (roomType == 1 ? "Standard" : roomType == 2 ? "Deluxe" : "Suite") << endl;
    cout << "Price per Night : RM" << getPrice(roomType) << endl;
    cout << "Nights Stayed   : " << nights << endl;
    cout << "Subtotal        : RM" << subtotal << endl;
    cout << "Discount Amount : RM" << discount << endl;
    cout << "Promo Discount  : RM" << promo << endl;
    cout << "Final Total     : RM" << finalTotal << endl;
    cout << "--------------------------------------------------\n";
}


double overalltotal(double currentTotal, double finalTotal) {
    return currentTotal + finalTotal;
}