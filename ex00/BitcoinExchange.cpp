/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aferryat <aferryat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 19:34:04 by aferryat          #+#    #+#             */
/*   Updated: 2026/07/11 14:57:07 by aferryat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"


BitcoinExchange::BitcoinExchange()
{
    
}

BitcoinExchange::BitcoinExchange(const char *file, const char *csv) : input_file_name(file), csv_file_name(csv), input_file(file), csv_file(csv)
{
    if (!input_file.is_open())
    {
        std::string error("Failed to open input file");
        throw error;
    }
    if (!csv_file.is_open())
    {
        std::string error("Failed to open CSV file");
        throw error;
    }
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &copy): input_file_name(copy.input_file_name), csv_file_name(copy.csv_file_name)
{
    this->csv_file.open(csv_file_name.c_str());
    this->input_file.open(input_file_name.c_str());
    if (!input_file.is_open())
    {
        std::string error("Failed to open input file");
        throw error;
    }
    if (!csv_file.is_open())
    {
        std::string error("Failed to open CSV file");
        throw error;
    }
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &copy) 
{
    this->input_file_name = copy.input_file_name;
    this->csv_file_name = copy.csv_file_name;
    this->csv_file.open(csv_file_name.c_str());
    this->input_file.open(input_file_name.c_str());
    if (!input_file.is_open())
    {
        std::string error("Failed to open input file");
        throw error;
    }
    if (!csv_file.is_open())
    {
        std::string error("Failed to open CSV file");
        throw error;
    }
    return (*this);
}


BitcoinExchange::~BitcoinExchange()
{
    
}

std::string BitcoinExchange::remove_spaces(std::string str)
{
    while (!str.empty() && str[0] == ' ')
        str.erase(0, 1);

    while (!str.empty() && str[str.size() - 1] == ' ')
        str.erase(str.size() - 1, 1);

    return str;
}


std::string    BitcoinExchange::valid_digits(std::string date, size_t digits)
{
    for (size_t i = 0; i < digits; i++)
    {
        if (!std::isdigit(date[i]))
            return ("\0");
    }
    if (date[digits] != '-' && date[digits] != '\0')
        return ("\0");
    std::string result = date.substr(0, digits);
    return (result);
}


bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

void    BitcoinExchange::valid_date(std::string  date, std::string line)
{
    std::string days;
    std::string months;
    std::string years;

    std::string error = "bad input => " + line;
    int max_days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (date.length() != 10)
        throw error;
    years = valid_digits(date, 4);
    months = valid_digits(std::string (date.c_str() + 5), 2);
    days = valid_digits(std::string (date.c_str() + 8), 2);
    if (years == "\0" || days == "\0" || months == "\0")
        throw error;
    int year = std::atoi(years.c_str());
    int month = std::atoi(months.c_str());
    int day = std::atoi(days.c_str());
    if  (day <= 0)
        throw error;
    if (month > 12 || month == 0)
        throw error;
    int max_day = max_days[month];
    if (month == 2 && isLeapYear(year))
            max_day = 29;
    if (day > max_day)
        throw error;
            
}

bool    BitcoinExchange::valid_value_digits(std::string value)
{
    if (value.empty())
        return (false);
    bool    is_dot = false;
    int x = (value[0] == '-') ? 1 : 0;
    if ((x == 1 && value[x] == '\0' )|| value[x] == '.')
        return (false);
    for (size_t i = x; i < value.size(); i++)
    {
        if (is_dot == false && value[i] == '.')
        {
            is_dot = true;
            if (value[i + 1] == '\0')
                return (false);
            continue;   
        }
        else if (!std::isdigit(value[i]))
            return (false);
    }
    return (true);
}

double          BitcoinExchange::converter(std::string str)
{
    double nb = std::atof(str.c_str());
    if (nb > 2147483647)
    {
        std::string error("too large a number.");
        throw error;
    }
    else if (nb < 0)
    {
        std::string error("not a positive number.");
        throw error;
    }
    return nb;
}


double    BitcoinExchange::valid_value(std::string value, std::string line)
{
    if (!valid_value_digits(value))
    {
        std::string error = "bad input => " + line;
        throw error;
    }
    double x  =  std::atof(value.c_str());
    if (x > 1000 || x < 0)
    {
        if (value[0] == '-')
        {
            std::string error("not a positive number.");
            throw error;
        }
        std::string error("too large a number.");
        throw error;
    }
    return converter(value);
}

void    BitcoinExchange::searching_data(std::string date, double value)
{
    std::map<std::string, double>::iterator it = this->csv_map.find(date);
    if (it == this->csv_map.end())
    {
        it = this->csv_map.upper_bound(date);
        if (it == csv_map.end())
            it--;
        else
        {
            if (it == this->csv_map.begin())
            {
                std::string error("the date not exists in database");
                throw error;
            }
            it--;
        }
    }
    double data = it->second * value;
    std::cout << date << " => " << value  << " = " << data << std::endl;
}



void BitcoinExchange::parsing_input_file()
{
    size_t  pos;
    std::string date;
    std::string value;
    std::string line;

    if (!std::getline(this->input_file, line)) {
        std::string error("Failed to read input file header");
        throw error;
    }

    if (remove_spaces(line) != "date | value") {
        std::string error("Invalid input file header: expected 'date | value'");
        throw error;
    }

    while (std::getline(this->input_file, line))
    {
        try
        {
            pos = line.find("|");
            if (pos == std::string::npos)
            {
                std::string error = "bad input => " + line;
                throw error;
            }
            date = remove_spaces(line.substr(0, pos));
            this->valid_date(date, line);
            value = remove_spaces(line.substr(pos + 1));
            searching_data(date, valid_value(value, line));
        }
        catch(const std::string &e)
        {
            std::cout << "Error: " << e  << std::endl;
        }
    }
}

void BitcoinExchange::parsing_csv_file()
{
    size_t  pos;
    std::string date;
    std::string value;
    std::string line;

    if (!std::getline(this->csv_file, line)) {
        std::string error("Failed to read csv file header");
        throw error;
    }
    if (line != "date,exchange_rate") {
        std::string error("Invalid csv file header: expected 'date,exchange_rate'");
        throw error;
    }
    std::string error( "invalid data.csv file");
    while (std::getline(this->csv_file, line))
    {
        if (line.empty())
            throw error;
        pos = line.find(",");
        date = remove_spaces(line.substr(0, pos));
        if (date.empty())
            throw error;
        value = remove_spaces(line.substr(pos + 1));
        if (value.empty() || value  == date)
            throw error;
        this->csv_map[date] = converter(value);
    }
    if (this->csv_map.empty())
        throw error;
    this->csv_file.close();
}