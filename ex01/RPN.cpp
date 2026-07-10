/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aferryat <aferryat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 19:31:28 by aferryat          #+#    #+#             */
/*   Updated: 2026/07/06 21:06:16 by aferryat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"


bool    RPN::is_valid(char c)
{
    char x[] = {'+', '-', '*', '/'};
    if (std::isdigit(c))
        return (true);
    for (size_t i = 0; i < sizeof(x); i++)
    {
        if (x[i] == c)
            return (true);
    }
    return (false);
}

RPN::RPN()
{
    
}

RPN::RPN(const char *e) : input(e)
{    
    if (input.size() <= 0)
        throw "Error";
        
    for (size_t i = 0; i < input.size(); i++)
    {

        if (input[i] == ' ')
            continue ;

        if (!is_valid(input[i]))
            throw "Error";

        if (input[i + 1] != ' ' && input[i + 1] != '\0')
            throw "Error";
    }
}

RPN::RPN(const RPN &copy)
{
    this->input = copy.input;
}

RPN &RPN::operator=(const RPN &copy)
{
    this->input = copy.input;
    return (*this);
}

RPN::~RPN()
{
    
}

void    RPN::calculate(char c)
{
    long long result = 0;
    if (st.empty())
        throw "Error";
    int b = st.top();
    st.pop();
    if (st.empty())
        throw "Error";
    int a = st.top();
    st.pop();
    if (c == '+')
        result = static_cast<long long> (a) + b;
    else if (c == '-')
        result = static_cast<long long> (a) - b;
    else if (c == '*')
        result = static_cast<long long> (a) * b;
    else if (c == '/')
    {
        if (b == 0)
            throw "Error";
        result = static_cast<long long> (a) / b;
    }

    if (result > INT_MAX || result < INT_MIN)
        throw "Error";
    st.push(result);
}

void    RPN::operation()
{
    int result;
    for (size_t i = 0; i < input.size(); i++)
    {
        char c = input[i];
        if (c == ' ')
            continue;
        if (std::isdigit(c))
            this->st.push(c - 48);
        else
            calculate(c);
    }
    if (st.empty())
        throw "Error";
    result = st.top();
    st.pop();
    if (!st.empty())
        throw "Error";
    std::cout << result << std::endl;
}