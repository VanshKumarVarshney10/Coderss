#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

class Calculator {
private:
    double result;
    
public:
    Calculator() : result(0) {}
    
    double add(double a, double b) {
        result = a + b;
        return result;
    }
    
    double subtract(double a, double b) {
        result = a - b;
        return result;
    }
    
    double multiply(double a, double b) {
        result = a * b;
        return result;
    }
    
    double divide(double a, double b) {
        if (b == 0) {
            cout << "Error: Cannot divide by zero!\n";
            return 0;
        }
        result = a / b;
        return result;
    }
    
    double power(double base, double exponent) {
        result = pow(base, exponent);
        return result;
    }
    
    double squareRoot(double num) {
        if (num < 0) {
            cout << "Error: Cannot find square root of negative number!\n";
            return 0;
        }
        result = sqrt(num);
        return result;
    }
    
    double percentage(double num, double percent) {
        result = (num * percent) / 100;
        return result;
    }
    
    double getResult() {
        return result;
    }
    
    void clearResult() {
        result = 0;
    }
};

void displayMenu() {
    cout << "\n===== Scientific Calculator =====";
    cout << "\n1. Addition";
    cout << "\n2. Subtraction";
    cout << "\n3. Multiplication";
    cout << "\n4. Division";
    cout << "\n5. Power";
    cout << "\n6. Square Root";
    cout << "\n7. Percentage";
    cout << "\n8. View Result";
    cout << "\n9. Clear Result";
    cout << "\n10. Exit";
    cout << "\nEnter your choice: ";
}

int main() {
    Calculator calc;
    int choice;
    double num1, num2, output;
    
    while (true) {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                cout << "Enter first number: ";
                cin >> num1;
                cout << "Enter second number: ";
                cin >> num2;
                output = calc.add(num1, num2);
                cout << fixed << setprecision(2) << "Result: " << output << "\n";
                break;
                
            case 2:
                cout << "Enter first number: ";
                cin >> num1;
                cout << "Enter second number: ";
                cin >> num2;
                output = calc.subtract(num1, num2);
                cout << fixed << setprecision(2) << "Result: " << output << "\n";
                break;
                
            case 3:
                cout << "Enter first number: ";
                cin >> num1;
                cout << "Enter second number: ";
                cin >> num2;
                output = calc.multiply(num1, num2);
                cout << fixed << setprecision(2) << "Result: " << output << "\n";
                break;
                
            case 4:
                cout << "Enter first number: ";
                cin >> num1;
                cout << "Enter second number: ";
                cin >> num2;
                output = calc.divide(num1, num2);
                if (num2 != 0)
                    cout << fixed << setprecision(2) << "Result: " << output << "\n";
                break;
                
            case 5:
                cout << "Enter base: ";
                cin >> num1;
                cout << "Enter exponent: ";
                cin >> num2;
                output = calc.power(num1, num2);
                cout << fixed << setprecision(2) << "Result: " << output << "\n";
                break;
                
            case 6:
                cout << "Enter number: ";
                cin >> num1;
                output = calc.squareRoot(num1);
                if (num1 >= 0)
                    cout << fixed << setprecision(2) << "Result: " << output << "\n";
                break;
                
            case 7:
                cout << "Enter number: ";
                cin >> num1;
                cout << "Enter percentage: ";
                cin >> num2;
                output = calc.percentage(num1, num2);
                cout << fixed << setprecision(2) << "Result: " << output << "\n";
                break;
                
            case 8:
                cout << fixed << setprecision(2) << "Current Result: " << calc.getResult() << "\n";
                break;
                
            case 9:
                calc.clearResult();
                cout << "Result cleared!\n";
                break;
                
            case 10:
                cout << "Thank you for using Calculator!\n";
                return 0;
                
            default:
                cout << "Invalid choice!\n";
        }
    }
}
