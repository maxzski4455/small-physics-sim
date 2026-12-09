#include<iostream>
#include<Eigen/Dense>
#include<iomanip>
#include<chrono>


#include"modules/Euler.h"
#include"modules/simulator.h"
#include"modules/system.h"
#include"modules/test_system.h"

#include<state.h>

int main(void){
	int n, d, k;
	double t_0, t_final, h;
	n = 1;
	d = 2;
	t_0 = 0;
	t_final = 10;

	Eigen::MatrixXd exact_solution(2*d*n,1), error_state(2*d*n,1);
	exact_solution << 0, -490.5, 0, -98.1; 

	/*
	Lets test against a exact known solution. Assume t = 10 and we start
	with a initial state of <0,0,0,0> and g=-9.81. 
	Our state at t=10 should be <0, -490.5, 0, -98.1>.
	Compare the error at different step sizes. 
	*/
	std::cout << "Enter step size: ";
	std::cin >> h;

	/*
	Enter the number of times you would like to halve the step size.	
	*/
	std::cout << "Enter the number of times you would like to halve the step size." << std::endl;
	std::cin >> k;
	

	Test_System<double> sys(n, d); // Uniform Gravity
	State<double> state(n, d, t_0); // Initialize state

	state.get_mutuable_state() <<  0, 0,   
            					   0, 0; 	

	// state.get_mutuable_state() <<  0.0, 10.0,   // px
    //         					   0.0, 10.0,	// py
	// 							   0.0, 2.0,	// vx
	// 							   0.0, 10.0;	//vy


	Simulator<double> sim(sys, std::make_unique<Euler<double>>(), state);


	sim.run_sim(t_0, t_final, h);

	std::cout << std::right;
	std::cout << std::fixed  << std::setprecision(5);

	std::chrono::steady_clock::time_point start;
	double duration;
	std::cout << std::setw(11) << "TTC" << std::setw(18) << "Step Size" << std::setw(20) << "Error state" << std::endl;
	std::cout << std::scientific;
	for(int i = 0; i < k; i++)
	{
		Simulator<double> sim(sys, std::make_unique<Euler<double>>(), state);

		start = std::chrono::steady_clock::now();
		sim.run_sim(t_0, t_final, h);
		duration = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();

		error_state = (sim.get_state() - exact_solution).cwiseAbs();	
		std::cout << std::setw(5) << duration << std::setw(20) << h << std::setw(5) << error_state.transpose() << std::endl;
		h = h/2;
	}

	/*
	Calculate error	
	*/
	error_state = (sim.get_state() - exact_solution).cwiseAbs();	

	
	std::cout << std::setw(20) << "Final time: " 		<< std::setw(10) << sim.get_time() << std::endl;
	std::cout << std::setw(20) << "Step Size: " 		<< std::setw(10) << h << std::endl;
	std::cout << std::setw(20) << "Number of steps: " 	<< std::setw(10) << sim.get_step_count() << std::endl;
	std::cout << std::setw(20) << "Simulated State: "  	<< sim.get_state().transpose() << std::endl;
	std::cout << std::setw(20) << "Exact State: "  		<< exact_solution.transpose() << std::endl;
	std::cout << std::setw(20) << "Error State: "  		<< error_state.transpose() << std::endl;
	return 0;
}
