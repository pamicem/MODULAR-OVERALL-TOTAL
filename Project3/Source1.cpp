int getPrice(int roomType);
double calculateDiscount(int nights, double subtotal);
void computeAmounts(int nights, int price, double& subtotal, double& discount, double& afterDiscount);
double applyPromo(double amount);
void displayMessage(double finalTotal);
void displaySummary(int roomType, int nights, double subtotal, double discount, double promo, double finalTotal);
double overalltotal(double currentTotal, double finalTotal);