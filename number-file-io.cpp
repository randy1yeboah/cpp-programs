#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to generate numbers from 0 to 100 and save them in a file
void generateNumbers(const string& filename) {
    ofstream file(filename);
    if (!file) {
        cerr << "Unable to open file for writing!" << endl;
        return;
    }
    for (int i = 0; i <= 100; ++i) {
        file << i << endl;
    }
    file.close();
}

// Function to load numbers from a file into a vector
vector<int> loadNumbers(const string& filename) {
    ifstream file(filename);
    vector<int> numbers;
    int value;
    
    if (!file) {
        cerr << "Unable to open file for reading!" << endl;
        return numbers;
    }
    
    while (file >> value) {
        numbers.push_back(value);
    }
    file.close();
    return numbers;
}

// Function to compute the sum of a list of numbers
int computeSum(const vector<int>& numbers) {
    int total = 0;
    for (int num : numbers) {
        total += num;
    }
    return total;
}

// Function to compute the average of a list of numbers
double computeAverage(const vector<int>& numbers) {
    if (numbers.empty()) return 0.0;
    return static_cast<double>(computeSum(numbers)) / numbers.size();
}

// Function to compute the median of a list of numbers
double computeMedian(vector<int> numbers) {
    if (numbers.empty()) return 0.0;
    sort(numbers.begin(), numbers.end());
    int size = numbers.size();
    if (size % 2 == 0)
        return (numbers[size / 2 - 1] + numbers[size / 2]) / 2.0;
    else
        return numbers[size / 2];
}

// Function to save results to a file
void saveResults(const string& filename, int sum, double avg, double median) {
    ofstream file(filename);
    if (!file) {
        cerr << "Unable to open file for writing results!" << endl;
        return;
    }
    file << "Total Sum: " << sum << endl;
    file << "Average Value: " << avg << endl;
    file << "Median Value: " << median << endl;
    file.close();
}

int main() {
    string numbersFile, resultsFile;
    
    cout << "Enter the filename to store numbers: ";
    cin >> numbersFile;
    cout << "Enter the filename for results: ";
    cin >> resultsFile;

    generateNumbers(numbersFile);
    
    vector<int> numbers = loadNumbers(numbersFile);
    if (numbers.empty()) {
        cerr << "No data found in file!" << endl;
        return 1;
    }

    int total = computeSum(numbers);
    double avg = computeAverage(numbers);
    double median = computeMedian(numbers);

    saveResults(resultsFile, total, avg, median);

    cout << "Results have been saved in " << resultsFile << endl;
    cout << "Sum: " << total << endl;
    cout << "Average: " << avg << endl;
    cout << "Median: " << median << endl;
    
    return 0;
}
