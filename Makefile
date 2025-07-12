NAME = cub3d
COMP = cc
# FLAGS = -Wall -Wextra -Werror
LIBS = -lmlx -framework OpenGL -framework AppKit

SRC = main.c \
	lib_utils/string_utils.c\
	parssing/check_av.c\
	parssing/info_parss.c\
	get_next_line/get_next_line.c\
	get_next_line/get_next_line_utils.c

HEADER = cub3d.h get_next_line/get_next_line.h

OBJ = $(SRC:.c=.o)

all : $(NAME)

$(NAME) : $(OBJ)
	$(COMP) $(FLAGS) $(OBJ) $(LIBS) -o $(NAME)

%.o : %.c $(HEADER)
	$(COMP)  $< -c -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all