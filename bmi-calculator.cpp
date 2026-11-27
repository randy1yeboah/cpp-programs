#include <iostream>
#include <iomanip>  // For setting precision
#include <stdexcept> // For exception handling
#include <limits> // For numeric_limits
using namespace std;

// Function to calculate BMI
double calculateBMI(double weight, double height) {
    return weight / (height * height);
}

// Function to determine BMI category
string determineBMICategory(double bmi) {
    if (bmi < 18.5) {
        return "Underweight";
    } else if (bmi >= 18.5 && bmi < 24.9) {
        return "Normal";
    } else if (bmi >= 25.0 && bmi < 29.9) {
        return "Overweight";
    } else if (bmi >= 30.0 && bmi < 39.9) {
        return "Obese";
    } else {
        return "Extremely Obese";
    }
}

// Function to handle user input and validate it
double getValidInput(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;

        // Check for valid input (positive value)
        if (cin.fail() || value <= 0) {
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
            cout << "Invalid input. Please enter a positive value." << endl;
        } else {
            return value;
        }
    }
}

int main() {
    // Declare variables for user input
    double weight, height;

    // Get valid input from the user
    weight = getValidInput("Enter your weight in kilograms: ");
    height = getValidInput("Enter your height in meters: ");

    // Calculate BMI
    double bmi = calculateBMI(weight, height);

    // Determine BMI category
    string category = determineBMICategory(bmi);

    // Display the results
    cout << fixed << setprecision(2); // Format BMI to 2 decimal places
    cout << "Your BMI is: " << bmi << endl;
    cout << "You are classified as: " << category << endl;

    return 0;
}
