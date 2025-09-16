#include"BooleanFunctions.h"
#include<iostream>


//A short hand to write formula
#define f(t1,o,t2) std::make_shared<Boolean_Function>(t1,o,t2)
#define NOT(t) std::make_shared<Boolean_Function>(  Boolean_Function::Operation::NOT,t)
#define TRUE std::make_shared<Boolean_Function>(true)
#define FALSE std::make_shared<Boolean_Function>(false)

#define AND Boolean_Function::Operation::AND
#define OR Boolean_Function::Operation::OR



enum vars
{
	a,
	b,
	c,
	d,
	e
};

void printTruthTable(std::shared_ptr<Boolean_Function> func, int var_n)
{
	std::function<void(std::vector<bool>*,int)> line;
	line = [&line, func](std::vector<bool>* vals,int at)
		{
			auto eval_func = [vals](Boolean_Function::variable_repr_T var) {return static_cast<bool>(vals->at(var)); };

			if (at == vals->size())
			{
				for (int i{ 0 }; i < vals->size(); i++)
				{
					std::cout << static_cast<int>(vals->at(i));
				}
				std::cout << "|" << func->eval(eval_func) << "\n";
			}
			else if (at < vals->size())
			{
				vals->at(at) = 0;
				line(vals, at + 1);

				vals->at(at) = 1;
				line(vals, at + 1);
			}

		};

	std::vector<bool> vals(var_n);
	std::cout << "TRUTH TABLE:" << "\n";
	line(&vals,0);
}

int main()
{

	auto function = f(f(a, OR, b), AND, c); // (a && b) || c

	std::vector<bool> assignments{ 0,1,0 };
	auto eval_func = [assignments](Boolean_Function::variable_repr_T var) {return static_cast<bool>(assignments.at(var)); }; // Function that can tell the boolean formula the variable assignments

	std::cout << "evaluated:" << function->eval(eval_func) << "\n" << "\n"; // evaluate at a function with assignments

	std::cout << "is function DNF?: " << ((function->isDNF()) ? "TRUE" : "FALSE");
	std::cout << "\n";
	std::cout << "is function CNF?: " << ((function->isCNF()) ? "TRUE" : "FALSE");
	std::cout << "\n\n";


	printTruthTable(function, 3);


	return 0;
}