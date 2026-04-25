#include <iostream>
#include <cmath>
#include "resolution.h"

int main()
{
    double x0, eps;

    std::cout << "Valeur initiale x0 : ";
    std::cin >> x0;
    std::cin.ignore();  

    std::cout << "Epsilon (ex: 0.00001) : ";
    std::cin >> eps;
    std::cin.ignore();

    Resolution fonction;

    double sol = fonction.result(x0, eps);

    std::cout << "\nSolution trouvee : x = " << sol << std::endl;
    std::cout << "f(x) = " << fonction.f(sol) << std::endl;

    std::cout << "Generation de la courbe ... " << std::endl;
    fonction.tracer_courbe(sol - 5.0, sol + 5.0, 0.1);

    return 0;
}
