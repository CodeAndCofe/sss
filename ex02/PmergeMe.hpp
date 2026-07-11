/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aferryat <aferryat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 19:29:49 by aferryat          #+#    #+#             */
/*   Updated: 2026/07/10 17:39:53 by aferryat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP
#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
#include <ctime>
#include <climits>

class PmergeMe
{
    private:
        std::vector<int> v_numbers;
        std::deque<int>  d_numbers;
    public:
        void                deque_init(char **data, size_t length);
        void                vector_init(char **data, size_t length);
        std::vector<int>    new_main_chain(std::vector<std::pair <int, int> > data);
        std::vector<int>    new_pending_chain(std::vector<std::pair <int, int> > data);
        std::deque<int>     new_main_chain(std::deque<std::pair <int, int> > data);
        std::deque<int>     new_pending_chain(std::deque<std::pair <int, int> > data);
        PmergeMe(char **data, size_t length);
        PmergeMe();
        PmergeMe(const PmergeMe &copy);
        PmergeMe&    operator=(const PmergeMe &copy);
        ~PmergeMe();
        std::vector<int>    v_pairing(std::vector<int> &numbers);
        std::deque<int>     v_pairing(std::deque<int> &numbers);
        std::vector<int>    sort_with_jacops(std::vector<int> &main, std::vector<std::pair<int, int> > &pending);
        std::deque<int>     sort_with_jacops(std::deque<int> &main, std::deque<std::pair<int, int> >  &pending);
        void                jacopsthal_algo_insertion(std::vector<int> &main, std::vector<std::pair<int, int> > &pending, size_t j, size_t limit);
        void                jacopsthal_algo_insertion(std::deque<int> &main, std::deque<std::pair<int, int> > &pending, size_t j, size_t limit);
        std::deque<int>     &get_deque_numbers();
        std::vector<int>    &get_vector_numbers();
        void    d_output();
        void    v_output();
};



#endif