#include "BitcoinExchange.hpp"
#include <iostream>

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cout << "Provide the input.txt file. Only 1 argument accepted" << std::endl;
        return (1);
    }

    BitcoinExchange d;

    try
    {
        d.loadDatabase("data.csv");
        d.processInputFile(argv[1]);
    }
    catch (std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return (1);
    }

    return (0);
}