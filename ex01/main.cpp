/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aferryat <aferryat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 19:32:37 by aferryat          #+#    #+#             */
/*   Updated: 2026/06/17 13:49:07 by aferryat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

int main(int arc, char **arv)
{
    try
    {
        if (arc != 2)
            throw   "Error";
        RPN calc(arv[1]);
        calc.operation();
    }
    catch(const char* e)
    {
        std::cerr << e << std::endl;;
    }      
}