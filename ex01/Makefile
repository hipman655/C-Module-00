name = PhoneBook
SRCS = main.cpp \
		Contact.cpp \
		PhoneBook.cpp
OBJS = $(SRCS:.cpp=.o)
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
RM = rm -f
all: $(name)

$(name): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(name) $(OBJS)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(name)

re: fclean all

.PHONY: all clean fclean re