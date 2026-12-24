// energy_controller.cpp  -  C++ Smart Thermostat & Power Controller

#include <iostream>
#include <iomanip>

// 1. Template function: multiplies a value by a scaling factor
// T is a placeholder for any type
template <typename T>
T scaleValue(const T& val, double factor)  // factor is always double regardless of type of T
{
    // val * factor is computed as a double, then converted back to type T. Helps avoid issues with truncation also.
    return static_cast<T>(val * factor);
}

// 2. Pass-by-pointer with default argument: adds offset (default 1.50)
// double *val- holds address of val (double)
void adjustReading(double *val, double offset = 1.50) {
    if (val != nullptr) // safety check to prevent crash if user passes null pointer
        *val += offset; // follows ptr to the variable & adds offset to it 
}

// 3. Pass-by-reference clamping: forces val into [minVal, maxVal]
// Checks if the value is between the set min and max value
void clampReading(double &val, double minVal = 0.0, double maxVal = 100.0) {
    if (val < minVal)
        val = minVal;
    else if (val > maxVal)
        val = maxVal;
}

// 4. Value difference: returns a - b 
double computeDifference(int a, double b) {
    return a - b;
}

// Formatted output helper: width 10, fixed notation, 2 decimals
static void printRow(const char *label, double value)
{
    std::cout << std::left << std::setw(26) << label
    << std::right << std::setw(10) << std::fixed << std::setprecision(2)
    << value << '\n';
}

int main()
{
    std::cout << "=== Smart Thermostat & Power Controller ===\n\n";

    // Part 1: one template used with int, double and float
    std::cout << "Part 1 - scaleValue<T>\n";

    int setpointC = 22;
    double powerKw = 3.75;
    float humidity = 40.0f;

    printRow("int 22 * 1.5", scaleValue(setpointC, 1.5));
    printRow("double 3.75 * 2.0", scaleValue(powerKw, 2.0));
    printRow("float 40 * 0.5", scaleValue(humidity, 0.5));

    std::cout << '\n';

    // Part 2: pointer parameter, default offset then custom offset
    std::cout << "Part 2 - adjustReading\n";

    double reading = 20.00;

    printRow("Before", reading);
    adjustReading(&reading);         // default offset (+1.50)
    printRow("After default (+1.50)", reading);
    adjustReading(&reading, -4.25);  // custom offset replaces default
    printRow("After offset -4.25", reading);

    std::cout << '\n';

    // Part 3: reference parameter, default range then custom range
    std::cout << "Part 3 - clampReading\n";

    double samples[] = {150.00, -20.00, 45.50};

    for (double s : samples) {
        double v = s;       // copy so the original stays unchanged
        clampReading(v);    // default range 0-100
        std::cout << std::setw(10) << std::fixed << std::setprecision(2) << s
        << " ->" << std::setw(10) << v << '\n';
    }

    double custom = 35.00;

    clampReading(custom, 15.0, 30.0);  // custom range replaces both defaults
    std::cout << std::setw(10) << 35.00 << " ->" << std::setw(10) << custom
    << " (range 15-30)\n\n";

    // Part 4: difference between an int and a double
    std::cout << "Part 4 - computeDifference(a, b) = a - b\n";

    int targetTemp = 24;
    double currentTemp = 18.5;

    printRow("targetTemp - currentTemp", computeDifference(targetTemp, currentTemp));
    printRow("computeDifference(25, 22.5)", computeDifference(25, 22.5));
    printRow("computeDifference(20, 23.75)", computeDifference(20, 23.75));  // negative result
    
    return 0;
}