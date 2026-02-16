name = PhoneBook
srcs = PhoneBook.cpp Contact.cpp main.cpp
hdrs = PhoneBook.hpp Contact.hpp
objs = $(srcs:.cpp=.o)
cxxflags = -Wall -Wextra -Werror -std=c++98
cxx = c++
all: $(name)
$(name): $(objs)
	$(cxx) $(cxxflags) -o $(name) $(objs)
clean:
	rm -f $(objs)
fclean: clean
	rm -f $(name)
re: fclean all
.PHONY: all clean fclean re