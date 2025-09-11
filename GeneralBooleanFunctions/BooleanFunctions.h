#pragma once
#include <memory>
#include <vector>
#include <stdexcept>

class Boolean_Function
{
public:

    enum class Type
    {
        NONE,
        STATE,
        FUNC,

        STATE_STATE,
        STATE_FUNC,
        FUNC_FUNC,

        TAUT,
        CONT
    };

    enum class Operation
    {
        NONE,
        AND,
        OR,
        NOT
    };

    using variable_repr_T = int;

    Boolean_Function(bool binary) { if (binary) type = Type::TAUT; else type = Type::CONT; };
    Boolean_Function(Operation operation, variable_repr_T term) : type(Type::STATE), operation(operation), state1(term)
    {
        if (operation != Operation::NOT)
            throw std::runtime_error("Boolean function with single term must have operation::NOT");
    }
    Boolean_Function(Operation operation, std::shared_ptr < Boolean_Function > term) : type(Type::FUNC), operation(operation), func1(term)
    {
        if (operation != Operation::NOT)
            throw std::runtime_error("Boolean function with single term must have operation::NOT");
    }
    Boolean_Function(variable_repr_T term1, Operation operation, variable_repr_T term2) : type(Type::STATE_STATE), operation(operation), state1(term1), state2(term2) {}
    Boolean_Function(variable_repr_T term1, Operation operation, std::shared_ptr < Boolean_Function > term2) : type(Type::STATE_FUNC), operation(operation), state1(term1), func2(term2) {}
    Boolean_Function(std::shared_ptr < Boolean_Function > term2, Operation operation, variable_repr_T term1) : type(Type::STATE_FUNC), operation(operation), state1(term1), func2(term2) {}
    Boolean_Function(std::shared_ptr < Boolean_Function > term1, Operation operation, std::shared_ptr < Boolean_Function > term2) : type(Type::FUNC_FUNC), operation(operation), func1(term1), func2(term2) {}

    bool eval(bool (*eval_state)(variable_repr_T state))
    {
        switch (type)
        {
        case Type::TAUT:
            return true;
        case Type::CONT:
            return false;
        case Type::STATE:
            return !eval_state(state1);
        case Type::FUNC:
            return !func1->eval(eval_state);
        case Type::STATE_STATE:
            switch (operation)
            {
            case Operation::AND:
                return eval_state(state1) && eval_state(state2);
            case Operation::OR:
                return eval_state(state1) || eval_state(state2);
            default:
                throw std::runtime_error("Bad Operation Type");
            }
        case Type::STATE_FUNC:
            switch (operation)
            {
            case Operation::AND:
                return eval_state(state1) && func1->eval(eval_state);
            case Operation::OR:
                return eval_state(state1) || func1->eval(eval_state);
            default:
                throw std::runtime_error("Bad Operation Type");
            }
        case Type::FUNC_FUNC:
            switch (operation)
            {
            case Operation::AND:
                return  func2->eval(eval_state) && func1->eval(eval_state);
            case Operation::OR:
                return  func2->eval(eval_state) || func1->eval(eval_state);
            default:
                throw std::runtime_error("Bad Operation Type");
            }    
        default:
            throw std::runtime_error("Unrecognized Function Type");
        }
    };

private:
    Type type{ Type::NONE };
    Operation operation{ Operation::NONE };

    [[maybe_unused]] variable_repr_T state1{};
    [[maybe_unused]] variable_repr_T state2{};

    [[maybe_unused]] std::shared_ptr < Boolean_Function > func1{ NULL };
    [[maybe_unused]] std::shared_ptr < Boolean_Function > func2{ NULL };
};
