#ifndef __RESOLUTION__
#define __RESOLUTION__

#include <muParser.h>
#include <string>

class Resolution
{
    private:
        mu::Parser p;
        std::string expr;   
        double varX;        

        double evalF(double x);   

    public:
        Resolution();
        ~Resolution();

        double f(double x);
        double df(double x);
        double result(double x0, double eps);
        void tracer_courbe(double xMin, double xMax, double pas);
};

#endif
