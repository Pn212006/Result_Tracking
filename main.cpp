#include <iostream>
#include <functional>
#include <cassert>
using namespace std;

template <typename Arg1, typename Arg2, typename Result>
class FunctionWrapper {
private:
    function<Result(Arg1, Arg2)> func;  
    int applyCount;                     
    Result lastResult;                  

public:
    
    FunctionWrapper(function<Result(Arg1, Arg2)> f)
        : func(f), applyCount(0), lastResult(Result()) {}

    
    Result apply(Arg1 a, Arg2 b) {
        lastResult = func(a, b);
        applyCount++;
        return lastResult;
    }

    
    int getApplyCount() const {
        return applyCount;
    }

    
    Result getLastResult() const {
        return lastResult;
    }
};


int main() {
    
    auto add = [](int a, int b) { return a + b; };
    FunctionWrapper<int, int, int> adder(add);

    assert(adder.apply(2, 3) == 5);
    assert(adder.apply(10, 20) == 30);
    assert(adder.getApplyCount() == 2);
    assert(adder.getLastResult() == 30);

    
    auto multiply = [](double a, double b) { return a * b; };
    FunctionWrapper<double, double, double> multiplier(multiply);

    assert(multiplier.apply(2.5, 4) == 10.0);
    assert(multiplier.getApplyCount() == 1);
    assert(multiplier.getLastResult() == 10.0);

    
    FunctionWrapper<int, int, int> adder2(add);
    assert(adder2.apply(7, 8) == 15);
    assert(adder2.getApplyCount() == 1);

    cout << "All tests passed!" << endl;
    return 0;
}
