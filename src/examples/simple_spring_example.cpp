#include<iostream>
#include<memory>

#include"simple_spring_system.h"
#include"state.h"
#include"simulator.h"
#include"Euler.h"



/*
This will be an executable that is used to test the simple spring simulation.
*/

int main(void)
{
    // Testing to see if everything compiles fine.
    Simple_1D_Spring<double> sys(0, 0, 0, 0);
    return 0;
}