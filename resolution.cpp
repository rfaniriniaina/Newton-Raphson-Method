#include <iostream>
#include <cmath>
#include <muParser.h>
#include <fstream>
#include "resolution.h"

Resolution::Resolution() 
{
    varX = 0.0;
    std::cout << "Saisissez votre fonction f(x) : ";
    std::getline(std::cin, expr);

    // Lie la variable x du parser a varX
    p.DefineVar("x", &varX);
    p.SetExpr(expr);
}

Resolution::~Resolution()
{
}

double Resolution::evalF(double x)
{
    varX = x;         
    return p.Eval();
}

double Resolution::f(double x)
{
    // double res = evalF(x);
    std::cout << "f(" << x << ") = " << evalF(x) << std::endl;

    return evalF(x);
}

//      df(x) ≈ [ f(x+h) - f(x-h) ] / (2h)
double Resolution::df(double x)
{
    const double h = 1e-7;
    double res = (evalF(x + h) - evalF(x - h)) / (2.0 * h);
    return res;
}

double Resolution::result(double x0, double eps)
{
    const int iteration = 1000;  
    int iter = 0;
    double x1 = x0;

    do
    {
        double fx  = evalF(x0);
        double dfx = df(x0);

        if (std::fabs(dfx) < 1e-15)
        {
            std::cout << "Derivee presque nulle a x = " << x0 << "\n";
            return x0;
        }

        x1 = x0 - (fx / dfx);

        std::cout << "iter " << iter
                  << " : x = " << x1
                  << "  |f(x)| = " << std::fabs(evalF(x1))
                  << "\n";

        x0 = x1;
        iter++;

        if (iter >= iteration)
        {
            std::cout << "Nombre maximal d'iterations atteint sans convergence.\n";
            return x1;
        }

    } while (std::fabs(evalF(x1)) > eps);

    std::cout << "----------------------------\n";
    return x1;
}

void Resolution::tracer_courbe(double xMin, double xMax, double pas)
{
    std::ofstream file("resolution_newton.dat");
    
    for( double i=xMin ; i<xMax ; i+=pas)
    {
        file << i << " " << evalF(i) << "\n";
    }
    file.close();

    FILE *plotPipe = popen("gnuplot -persistent", "w");
    if(plotPipe)
    {
        fprintf(plotPipe, "set title 'Graphe de la fonction f(x)' \n");
        fprintf(plotPipe, "set xlabel 'x' \n");
        fprintf(plotPipe, "set ylabel 'f(x)' \n");
        fprintf(plotPipe, "set grid  \n");
        fprintf(plotPipe, "set zeroaxis' \n");
        fprintf(plotPipe, "plot 'resolution_newton.dat' with lines title 'f(x)' \n");
        pclose(plotPipe);
    }
}
