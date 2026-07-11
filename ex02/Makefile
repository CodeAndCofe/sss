SRC=main.cpp PmergeMe.cpp
CPP=c++
OBJ=$(SRC:.cpp=.o)
FLAGS= -Wall -Werror -Wextra -std=c++98 -fsanitize=address
NAME=PmergeMe
HEADER=PmergeMe.hpp


all : $(NAME)


$(NAME) : $(OBJ)
	$(CPP) $(FLAGS) $(OBJ) -o $(NAME)


%.o:%.cpp $(HEADER)
	$(CPP) $(FLAGS) -c  $< -o $@


clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all
	