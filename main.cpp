#include <iostream>
#include <iomanip>
using namespace std;

class Amount {
    float principal, rate, years;
    float interest, totalAmount, discount, finalAmount;

public:
    void read() {
        cin >> principal >> rate >> years;
    }

    void show() {
        // Calculate total interest (Simple Interest)
        interest = principal * rate * years / 100.0;

        // Calculate total amount (principal + interest)
        totalAmount = principal + interest;

        // Calculate discount (2% on interest)
        discount = 0.02 * interest;

        // Final settlement amount after discount
        finalAmount = totalAmount - discount;

        // Set precision and show results
        cout << fixed << setprecision(2);
        cout << "Interest: " << interest << endl;
        cout << "Total Amount: " << totalAmount << endl;
        cout << "Discount: " << discount << endl;
        cout << "Final Settlement Amount: " << finalAmount << endl;
    }
};

int main() {
    Amount obj;
    obj.read();
    obj.show();
    return 0;
}
