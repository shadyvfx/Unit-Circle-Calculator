#include <iostream>
#include <cmath>
#include <cctype>
#include <sstream>
using namespace std;

double pi = 3.14159265358979323846; // Define pi constant

string right_triangle(double angle, string function) {
    for (int i = 0; i < function.length(); i++) {
        function[i] = tolower(function[i]);
    }
    
    if (function == "sin") {
        if (angle == 30) return "1/2";
        else if (angle == 45) return "√2/2";
        else if (angle == 60) return "√3/2";
    }
    else if (function == "cos") {
        if (angle == 30) return "√3/2";
        else if (angle == 45) return "√2/2";
        else if (angle == 60) return "1/2";
    }
    else if (function == "tan") {
        if (angle == 30) return "√3/3";
        else if (angle == 45) return "1";
        else if (angle == 60) return "√3";
    }
}

double perfection(double angle) {
    struct PerfectAngle {
    double degree;
    double sinVal;
    double cosVal;
};

// Array of perfect angles
    PerfectAngle perfectAngles[] = {
        {30, 0.5, sqrt(3.0)/2},
        {45, sqrt(2.0)/2, sqrt(2.0)/2},
        {60, sqrt(3.0)/2, 0.5}
};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (perfectAngles[i].degree + perfectAngles[j].degree == angle) {
                return perfectAngles[i].sinVal * perfectAngles[j].cosVal +
                       perfectAngles[i].cosVal * perfectAngles[j].sinVal;
            }
            if (perfectAngles[i].degree - perfectAngles[j].degree == angle) {
                return perfectAngles[i].sinVal * perfectAngles[j].cosVal -
                       perfectAngles[i].cosVal * perfectAngles[j].sinVal;
            }
        }
    }

    // Otherwise, calculate normally
    double rad = angle * pi / 180.0;
    return sin(rad);
}

string quadrant(double degree, string function) {
    int quadrant = 0;
    if (degree >= 0 && degree < 90) {
        quadrant = 1;
    }
    else if (degree >= 90 && degree < 180) {
        quadrant = 2;
    }
    else if (degree >= 180 && degree < 270) {
        quadrant = 3;
    }
    else if (degree >= 270 && degree < 360) {
        quadrant = 4;
    }

    if (quadrant == 1 && (function == "sin" || function == "cos" || function == "tan")) {
        return "+";
    }
    else if (quadrant == 2 && (function == "sin")) {
        return "+";
    }
    else if (quadrant == 2 && (function == "cos" || function == "tan")) {
        return "-";
    }
    else if (quadrant == 3 && (function == "tan")) {
        return "+";
    }
    else if (quadrant == 3 && (function == "sin" || function == "cos")) {
        return "-";
    }
    else if (quadrant == 4 && (function == "cos")) {
        return "+";
    }
    else if (quadrant == 4 && (function == "sin" || function == "tan")) {
        return "-";
    }
}

int main() {
    string func;
    cout << "Enter the function you want to use (sin, cos, tan): ";
    cin >> func;
    
    double x;
    double y;

    cout << "Enter the radians numerator: (x) ";
    cin >> x;
    cout << "Enter the radians denominator: (y) ";
    cin >> y;
    double radians = (x * pi) / y;

    double degree = radians * (180 / pi); // Convert radians to degrees
    cout << "\n" << x << "π" << "/" << y << " Radians to Degrees is: " << degree << endl;

    string quad = quadrant(degree, func);

    float ref = 0;
    if (degree < 90) {
        ref = degree;
    }
    else if (degree > 90 && degree < 180) {
        ref = 180 - degree;
    }
    else if (degree > 180 && degree < 270) {
        ref = degree - 180;
    }
    else if (degree > 270 && degree < 360) {
        ref = 360 - degree;
    }

    cout << "Reference angle is: " << ref << endl;

    double perfect = 0;
    string result;
    double fix = 0;

    if (ref != 30 && ref != 45 && ref != 60) {
        fix = perfection(ref);
        stringstream ss;
        ss << fix;
        result = ss.str();
    } else {
        perfect = ref;
        result = right_triangle(perfect, func);
    }
    
    cout << "The " << func << " of " << degree << " degrees is: " << quad << result << endl;
}