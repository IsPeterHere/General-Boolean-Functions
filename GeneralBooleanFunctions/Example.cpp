#include"BooleanFunctions.h"
#include <functional>

#define f(t1,o,t2) std::make_shared<Boolean_Function>(Boolean_Function(t1,o,t2))
#define NOT(t) std::make_shared<Boolean_Function>(Boolean_Function(Boolean_Function::Operation::NOT,t))
#define TRUE std::make_shared<Boolean_Function>(Boolean_Function(true))
#define FALSE std::make_shared<Boolean_Function>(Boolean_Function(false))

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
	std::function<void(std::vector<bool>*)> line;
	line = [&line](std::vector<bool>* vals)
		{
		};

	std::vector<bool> vals{};
	line(&vals);
}
int main()
{

	auto function = f(f(a, AND, b), OR, c); // (a && b) || c

	return 0;
}