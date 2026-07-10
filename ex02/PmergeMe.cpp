/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aferryat <aferryat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 19:29:52 by aferryat          #+#    #+#             */
/*   Updated: 2026/07/10 17:48:58 by aferryat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

void                PmergeMe::deque_init(char **data, size_t length)
{
    for (size_t i = 0; i < length; i++)
        this->d_numbers.push_back(std::atoi(data[i]));
    this->v_pairing(this->d_numbers);
}

void                PmergeMe::vector_init(char **data, size_t length)
{
    
    for (size_t i = 0; i < length; i++)
        this->v_numbers.push_back(std::atoi(data[i]));
    this->v_pairing(this->v_numbers);
}

std::vector<int>    &PmergeMe::get_vector_numbers()
{
    return (this->v_numbers);
}

std::deque<int>    &PmergeMe::get_deque_numbers()
{
    return (this->d_numbers);
}

void    PmergeMe::d_output()
{
    for (size_t i = 0; i < this->d_numbers.size(); i++)
    {
        std::cout << this->d_numbers[i] << " ";
    }
    std::cout << std::endl;
}


void    PmergeMe::v_output()
{
    for (size_t i = 0; i < this->v_numbers.size(); i++)
    {
        std::cout << this->v_numbers[i] << " ";
    }
    std::cout << std::endl;
}


PmergeMe::PmergeMe(char **data, size_t length)
{
    for (size_t i = 0; i < length; i++)
    {
        std::string t(data[i]);
        if (t.empty())
             throw "should be only digits and postive numbers";
        for (size_t j = 0; data[i][j] != '\0'; j++)
        {
            if (!std::isdigit(data[i][j]))
                throw "should be only digits and postive numbers";
        }
        if ((t[0] != '0' && 10 < t.length()) || std::atol(data[i]) > INT_MAX)
            throw "should be only valid numbers";
    }
}


PmergeMe::PmergeMe()
{
    
}

PmergeMe::PmergeMe(const PmergeMe &copy)
{
    (void) copy;
}

PmergeMe&    PmergeMe::operator=(const PmergeMe &copy)
{
    (void) copy;
    return (*this);  
}

PmergeMe::~PmergeMe()
{
    
}

std::vector<int> PmergeMe::new_main_chain(std::vector<std::pair <int, int> > data)
{
    std::vector<int>    res;

    for (size_t i = 0; i < data.size(); i++)
    {
        if (data[i].first == -1)
            continue;
        res.push_back(data[i].first);
    }
    res = v_pairing(res);
    return (res);
}


void        PmergeMe::jacopsthal_algo_insertion(std::vector<int> &main, std::vector<std::pair<int, int> > &pending, size_t j, size_t limit)
{
    std::vector<int>::iterator it;
    for (; j  > 0; j--)
    {
        if (j == limit)
            break;
        std::vector<int>::iterator x = main.end();
        if (pending[j - 1].first != -1)
           x = std::find(main.begin(), main.end(), pending[j - 1].first);
        it = std::upper_bound(main.begin(), x, pending[j - 1].second);
        main.insert(it, pending[j - 1].second);
        // pending.erase(pending.begin() + j - 1);
    }
}


std::vector<int>    PmergeMe::sort_with_jacops(std::vector<int> &main, std::vector<std::pair<int, int> > &pending)
{
    std::vector<size_t>         jacob;
    std::vector<int>::iterator  it;
    size_t                      i = 0;
    bool                        is_out = false;
    jacob.push_back(1);
    jacob.push_back(3);

    for (size_t i = 0;  i < pending.size(); i++)
    {
        jacob.push_back(jacob[i + 1] + 2 * jacob[i]);
    }

    while (!is_out)
    {
        size_t limit = 0;
        size_t  index = jacob[i];
        if (index != 1)
            limit = jacob[i - 1];
        if (index > pending.size())
        {
            index = pending.size();
            is_out = true;
        }
        jacopsthal_algo_insertion(main, pending, index, limit);
        i++;
    }
    return (main);
}


std::vector<int>    PmergeMe::v_pairing(std::vector<int> &numbers)
{
    std::vector<int>::iterator          it;
    std::vector<std::pair<int, int> >   pairs;
    std::pair<int, int>                 pair;
    std::pair<int, int> strugle;
    int                                 struggle;
    size_t length = numbers.size();

    if (length <= 1)
        return (numbers);

    if (length % 2 != 0)
    {
        struggle = *(numbers.end() - 1);
        numbers.pop_back();
    }
    
    for (size_t i = 0; i < numbers.size(); i+=2)
    {
        if (numbers[i] > numbers[i + 1])
        {
            pair.first = numbers[i];
            pair.second = numbers[i + 1];
        }
        else
        {
            pair.first = numbers[i + 1];
            pair.second = numbers[i];
        }
        pairs.push_back(pair);
    }
    if (length % 2 != 0)
    {
        strugle.first = -1;
        strugle.second = struggle;
        pairs.push_back(strugle);
    }
    std::vector<int> main = new_main_chain(pairs);
    numbers = sort_with_jacops(main, pairs);
    this->v_numbers = numbers;

    return (numbers);
}


// vector ends *******


//deque
std::deque<int> PmergeMe::new_main_chain(std::deque<std::pair <int, int> > data)
{
    std::deque<int>    res;
    for (size_t i = 0; i < data.size(); i++)
    {
        if (data[i].first == -1)
            continue;
        res.push_back(data[i].first);
    }
    res = v_pairing(res);
    return (res);
}


void        PmergeMe::jacopsthal_algo_insertion(std::deque<int> &main, std::deque<std::pair<int, int> > &pending, size_t j, size_t limit)
{
    std::deque<int>::iterator it;
    for (; j  > 0; j--)
    {
        if (j == limit)
            break;
        std::deque<int>::iterator x = main.end();
        if (pending[j - 1].first != -1)
           x = std::find(main.begin(), main.end(), pending[j - 1].first);
        it = std::upper_bound(main.begin(), x, pending[j - 1].second);
        main.insert(it, pending[j - 1].second);
        // pending.erase(pending.begin() + j - 1);
    }
}


std::deque<int>    PmergeMe::sort_with_jacops(std::deque<int> &main, std::deque<std::pair<int, int> > &pending)
{
    std::deque<size_t>         jacob;
    std::deque<int>::iterator  it;
    size_t                      i = 0;
    bool                        is_out = false;
    jacob.push_back(1);
    jacob.push_back(3);

    for (size_t i = 0;  i < pending.size(); i++)
    {
        jacob.push_back(jacob[i + 1] + 2 * jacob[i]);
    }

    while (!is_out)
    {
        size_t limit = 0;
        size_t  index = jacob[i];
        if (index != 1)
            limit = jacob[i - 1];
        if (index > pending.size())
        {
            index = pending.size();
            is_out = true;
        }
        jacopsthal_algo_insertion(main, pending, index, limit);
        i++;
    }
    return (main);
}

std::deque<int>    PmergeMe::v_pairing(std::deque<int> &numbers)
{
    std::deque<int>::iterator          it;
    std::deque<std::pair<int, int> >   pairs;
    std::pair<int, int>                 pair;
    std::pair<int, int> strugle;
    int                                 struggle;
    size_t length = numbers.size();

    if (length <= 1)
        return (numbers);

    if (length % 2 != 0)
    {
        struggle = *(numbers.end() - 1);
        numbers.pop_back();
    }
    
    for (size_t i = 0; i < numbers.size(); i+=2)
    {
        if (numbers[i] > numbers[i + 1])
        {
            pair.first = numbers[i];
            pair.second = numbers[i + 1];
        }
        else
        {
            pair.first = numbers[i + 1];
            pair.second = numbers[i];
        }
        pairs.push_back(pair);
    }
    if (length % 2 != 0)
    {
        strugle.first = -1;
        strugle.second = struggle;
        pairs.push_back(strugle);
    }
    std::deque<int> main = new_main_chain(pairs);
    numbers = sort_with_jacops(main, pairs);
    this->d_numbers = numbers;

    return (numbers);
}