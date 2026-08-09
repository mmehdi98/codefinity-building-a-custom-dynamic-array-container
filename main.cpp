#include <iostream>
#include "dynamicArray.cpp"

int main()
{
    DynamicArray<int> vec = {3,5,2,5};

    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(3);
    vec.push_back(4);
    vec.push_back(5);
    vec.erase(2);
    vec.insert(5,6);
    //vec.clear();

    std::cout << vec.getSize() << std::endl;
    std::cout << vec.getCapacity() << std::endl;

    if (vec.begin() != vec.end())
        std::cout << "False" << std::endl;

    if(vec.begin() == vec.begin())
        std::cout << "True" << std::endl;

    for (auto it = vec.begin(); it != vec.end(); ++it)
        std::cout << *it;
    std::cout << std::endl;
    
    return 0;
}
