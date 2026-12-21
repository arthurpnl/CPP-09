#ifndef BITCOIN_EXCHANGE_HPP
#define BITCOIN_EXCHANGE_HPP

#include <map>
#include <string>
#include <exception>

class BitcoinExchange
{
    private:
        std::map<std::string, float> _database;
        void addDatabaseLine(std::string line, size_t coma_pos);
        void evaluateInputLine(std::string line, size_t l_pos);
    public:
        BitcoinExchange();
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange &operator=(const BitcoinExchange &other);
        ~BitcoinExchange();
        void loadDatabase(const std::string file_name);
        void printDatabase() const;
        void processInputFile(std::string file_name);
    class CouldntOpenFile : public std::exception
    { 
        public:
            const char* what() const throw();
    };
    class BadDbLine : public std::exception
    {
        public:
            const char *what() const throw();
    };
    class BadInput : public std::exception
    {
        public:
            const char *what() const throw();
    };
};

#endif