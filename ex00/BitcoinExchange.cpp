#include "BitcoinExchange.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <cctype>

BitcoinExchange::BitcoinExchange()
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _database(other._database)
{
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
    if (this != &other)
        this->_database = other._database;
    return (*this);
}

BitcoinExchange::~BitcoinExchange()
{
}

void BitcoinExchange::loadDatabase(const std::string file_name)
{
    std::ifstream dbFile(file_name.c_str());

    if (!dbFile.is_open())
        throw (CouldntOpenFile());
    std::string line;
    std::getline(dbFile, line);
    while(std::getline(dbFile, line))
        addDatabaseLine(line, line.find(','));
}

void BitcoinExchange::addDatabaseLine(std::string line, size_t coma_pos)
{
    std::string date;
    std::string price;
    float btc_price;


    date = line.substr(0, coma_pos);
    price = line.substr(coma_pos + 1, line.length());
    std::istringstream flux(price);
    if (flux >> btc_price && flux.eof())
        this->_database[date] = btc_price;
    else
        throw BadDbLine();
}

void BitcoinExchange::processInputFile(std::string file_name)
{
    std::ifstream inputFile(file_name.c_str());

    if(!inputFile.is_open())
        throw CouldntOpenFile();
    std::string line;
    std::getline(inputFile, line);
    while(std::getline(inputFile, line))
        evaluateInputLine(line, line.find(" | "));
    
}

static bool validateMaxDay(int year, int month, int day)
{
    int maxDay = 31;

    if (month == 4 || month == 6 || month == 9 || month == 11)
        maxDay = 30;
    else if (month == 2)
    {
        if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
            maxDay = 29;
        else
            maxDay = 28;
    }
    return (day <= maxDay);
}

static bool isValidDate(std::string date)
{
    size_t i = 0;
    if (date.length() != 10 || date[4] != '-'  || date[7] != '-')
        return false;
    while(i < date.length())
    {
        if (i == 4 || i == 7)
            i++;
        if (!std::isdigit(date[i]))
            return false;
        i++;
    }

    int year, month, day;
    char dash;
    std::istringstream flux(date);
    flux >> year >> dash >> month >> dash >> day;
    if (month < 1 || month > 12 || day < 1 || day > 31)
        return false;
    if (validateMaxDay(year, month, day) == false)
        return (false);
    return true;
}

static bool isValidValue(std::string &value, float &result, std::string &line)
{
    std::istringstream flux(value);

    if (!(flux >> result && flux.eof()))
    {
        std::cerr << "Error: bad input => " << line << std::endl;
        return false;
    }
    if (result < 0)
    {
        std::cerr << "Error: not a positive number." << std::endl;
        return false;
    }
    if (result > 1000)
    {
        std::cerr << "Error: too large number." << std::endl;
        return false;
    }
    return true;
}

void BitcoinExchange::evaluateInputLine(std::string line, size_t l_pos)
{
    std::string date;
    std::string value;
    float v;

    if (l_pos == std::string::npos)
    {
        std::cerr << "Error: bad input => " << line << std::endl;
        return;
    }

    date = line.substr(0, l_pos);
    value = line.substr(l_pos + 3);
    if (!isValidDate(date))
    {
        std::cerr << "Error: bad input => " << line << std::endl;
        return;
    }
    if(!isValidValue(value, v, line))
        return ;
    std::cout << v << std::endl;
}



const char *BitcoinExchange::BadDbLine::what() const throw()
{
    return ("Error: bad database line");
}

const char *BitcoinExchange::CouldntOpenFile::what() const throw()
{
    return ("Error: could not open file.");
}

const char *BitcoinExchange::BadInput::what() const throw()
{
    return ("Error: bad input: // ligne ici ");
}
