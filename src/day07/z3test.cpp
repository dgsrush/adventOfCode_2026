#include<iostream>
#include<z3++.h>

using std::cout;
using std::cerr;
using std::endl;

//https://github.com/z3prover/z3

int main()
{
	try
	{
		z3::context ctx;
		z3::solver solver(ctx);

		z3::expr a_r = ctx.int_val(10606);
		z3::expr b_r = ctx.int_const("b_r");
		z3::expr c_r = ctx.int_const("c_r");
		z3::expr e_r = ctx.int_val(10379);
		z3::expr s_r = ctx.int_const("s_r");
		z3::expr f_r = ctx.int_val(9960);
		z3::expr d_r = ctx.int_const("d_r");

		z3::expr a_c = ctx.int_val(13707);
		z3::expr b_c = ctx.int_const("b_c");
		z3::expr c_c = ctx.int_const("c_c");
		z3::expr e_c = ctx.int_val(13888);
		z3::expr s_c = ctx.int_const("s_c");
		z3::expr f_c = ctx.int_val(13817);
		z3::expr d_c = ctx.int_const("d_c");

//A is at 10606,13707
//B is +17,-161 from A
//C is -91,+60 from D
//E is at 10379,13888
//G is +0,-0 from H
//SHOVEL is between F and C
//F is at 9960,13817
//D is between E and B

		solver.add(b_r == a_r + 17);
		solver.add(c_r == d_r - 91);
		solver.add(d_r == (e_r + b_r) / 2);
		solver.add(s_r == (f_r + c_r) / 2);

		solver.add(b_c == a_c - 161);
		solver.add(c_c == d_c +  60);
		solver.add(d_c == (e_c + b_c) / 2);
		solver.add(s_c == (f_c + c_c) / 2);

		if(solver.check() == z3::sat)
		{
			cout << "Solution found!" << endl;
			z3::model model = solver.get_model();

			cout << "s_r = " << model.eval(s_r) << endl;
			cout << "s_c = " << model.eval(s_c) << endl;
		}
		else
			cout << "No solution exists for this system of equations." << endl;
	}
	catch(z3::exception &ex)
	{
		cerr << "Z3 Error: " << ex << endl;
	}
	return 0;
}
