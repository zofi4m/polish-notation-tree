// main.cpp
//

#include <iostream>
#include "MyTree.h"

int main()
{
    
    MyTree t1, t2;
    std::vector<std::string> tokens_with_error = { "+" };
    std::cout << "Tree built with malformed tokens returns errors:" << std::endl;
    Result<MyTree, Error> res = MyTree::buildResult(tokens_with_error);
    for (const auto& err : res.getErrors())
    {
        std::cout << err->getDescription() << std::endl;
    }

    std::cout << "Operator \"+\" for two rvalues:" << std::endl;
    std::vector<std::string> tokens = { "+", "a", "-", "b", "c"};
    t1.build(tokens);
    t2.build(tokens);
    MyTree t3 = std::move(t2) + std::move(t1);  //move constructor executed only once (return)
    t3.printTree(std::cout);
    t1.printTree(std::cout);
    t2.printTree(std::cout);
    
    std::vector<int> vars = { 3, 5, 4};
    std::cout << t3.compute(vars) << std::endl;
}