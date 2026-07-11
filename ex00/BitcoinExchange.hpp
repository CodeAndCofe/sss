/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aferryat <aferryat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 19:33:39 by aferryat          #+#    #+#             */
/*   Updated: 2026/07/11 13:00:10 by aferryat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef BITCOINEXCHANGE
# define BITCOINEXCHANGE

#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <cstdlib>

class BitcoinExchange
{
    private:
        std::map<std::string, double>    csv_map;
        std::string                      input_file_name;
        std::string                      csv_file_name;
        std::ifstream                    input_file;
        std::ifstream                    csv_file;
    public:
        BitcoinExchange();
        BitcoinExchange(const char *file, const char *csv);
        BitcoinExchange(const BitcoinExchange &copy);
        BitcoinExchange &operator=(const BitcoinExchange &copy);
        ~BitcoinExchange();
        std::string remove_spaces(std::string str);
        bool            valid_value_digits(std::string value);
        void            parsing_input_file();
        void            parsing_csv_file();
        void            valid_date(std::string  date, std::string line);
        std::string     valid_digits(std::string date, size_t digits);
        double          valid_value(std::string value, std::string line);
        double          converter(std::string str);
        void            searching_data(std::string date, double value);

};
#endif