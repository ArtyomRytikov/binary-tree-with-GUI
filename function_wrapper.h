#ifndef BINARY_TREE_FUNCTION_WRAPPER_H
#define BINARY_TREE_FUNCTION_WRAPPER_H

template<typename T, typename R>
class FunctionWrapper 
{
private:
    R (*func)(T) = nullptr;

public:
    FunctionWrapper() = default; 
    FunctionWrapper(R (*f)(T)) : func(f) {}

    R operator()(T arg) const 
    {
        if (func != nullptr) 
        {
            return func(arg);
        }
        else 
        {
            return R();
        }
    }

    bool operator==(const FunctionWrapper& other) const 
    {
        return func == other.func;
    }

    bool operator<(const FunctionWrapper& other) const 
    {
        return reinterpret_cast<long>(func) < reinterpret_cast<long>(other.func);
    }
};

#endif