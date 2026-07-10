/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aferryat <aferryat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 19:32:24 by aferryat          #+#    #+#             */
/*   Updated: 2026/07/10 17:48:47 by aferryat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"


int main(int arc, char **argv)
{
  
    if (arc <= 1)
    {
        std::cerr << "Most be arguments, example : 1 0 22 11, ..etc"<< std::endl;
        return (1);
    }

    try
    {
        double      res_deque;
        double      res_vector;
        PmergeMe    Core(argv + 1, static_cast<size_t> (arc - 1));

        std::cout << "Before :    " ;
        for (size_t i = 1; i < static_cast<size_t> (arc); i++)
        {
            std::string data(argv[i]);
            while (data.length() > 1 && data[0] == '0')
                data.erase(0, 1);
            std::cout << data << " ";
        }
        std::cout << std::endl;
        std::clock_t vec = std::clock();
        Core.vector_init(argv + 1, static_cast<size_t> (arc - 1));
        res_vector = static_cast<double>((std::clock() - vec) * 1000000) / CLOCKS_PER_SEC;
        std::clock_t deq = std::clock();
        Core.deque_init(argv + 1, static_cast<size_t> (arc - 1));
        res_deque = static_cast<double>((std::clock() - deq) * 1000000) / CLOCKS_PER_SEC;
        std::cout << "After :     ";
        Core.d_output();
        std::cout << "Time to process a range of " << Core.get_deque_numbers().size() << " elements with std::deque : " << res_deque << std::endl;
        std::cout << "Time to process a range of " << Core.get_vector_numbers().size() << " elements with std::vector : " << res_vector << std::endl;
        
    }
    catch(const char *e)
    {
        std::cerr << e << std::endl;
    }
    


}