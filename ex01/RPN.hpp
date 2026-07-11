/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aferryat <aferryat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 19:31:42 by aferryat          #+#    #+#             */
/*   Updated: 2026/03/30 14:26:54 by aferryat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP
#include <iostream>
#include <stack>
#include <climits>

class RPN
{
    private:
        std::string input;
        std::stack<int> st;
    public:
        RPN();
        RPN(const char *e);
        RPN(const RPN &copy);
        RPN &operator=(const RPN &copy);
        ~RPN();
        bool    is_valid(char c);
        void    operation();
        void    calculate(char c);
};

#endif