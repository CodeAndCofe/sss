/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aferryat <aferryat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 19:32:59 by aferryat          #+#    #+#             */
/*   Updated: 2026/07/05 17:29:47 by aferryat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

int main(int arc, char **arv)
{
    if (arc != 2)
    {
        std::cerr << "need one argument as filename" << std::endl;
        return (1);
    }
    try
    {
        BitcoinExchange btc(arv[1], "data.csv"); 
        btc.parsing_csv_file();
        btc.parsing_input_file();  
    }
    catch(const std::string &e)
    {
         std::cout << e << '\n';
    }
    
}