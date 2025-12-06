#include <iostream>
#include <memory>

#include "array.h"
#include "point.h"
#include "figure.h"
#include "rectangle.h"
#include "rhomb.h"
#include "trapezoid.h"

int main() {
    Array<std::shared_ptr<Figure<double>>> figures;
    figures.push(std::make_shared<Rectangle<double>>());
    figures.push(std::make_shared<Rhombus<double>>());
    figures.push(std::make_shared<Trapezoid<double>>());
    
    std::cout << "Created " << figures.getSize() << " default figures" << std::endl;
    
    double total = 0;
    for (size_t i = 0; i < figures.getSize(); ++i) {
        total += static_cast<double>(*figures[i]);
    }
    std::cout << "Total area before removal: " << total << std::endl;
    
    figures.erase(1);
    std::cout << "Removed figure at index 1" << std::endl;

    total = 0;
    for (size_t i = 0; i < figures.getSize(); ++i) {
        total += static_cast<double>(*figures[i]);
    }
    std::cout << "Total area after removal: " << total << std::endl;
    
    return 0;
}