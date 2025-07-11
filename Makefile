NAME = cub3d
COMP = cc
# FLAGS = -Wall -Wextra -Werror
LIBS = -lmlx -framework OpenGL -framework AppKit
SRC = main.c
HEADER = cub3d.h
OBJ = $(SRC:.c=.o)

all : $(NAME)

$(NAME) : $(OBJ)
	$(COMP) $(FLAGS) $(OBJ) $(LIBS) -o $(NAME)

%.o : %.c $(HEADER)
	$(COMP) $(FLAGS) $< -c -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all