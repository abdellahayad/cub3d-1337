NAME = cub3D
NAME_BONUS = cub3D_bonus
COMP = cc

FLAGS =  -Wall -Wextra -Werror
LIBS = -lmlx -framework OpenGL -framework AppKit

SRC = mandatory/main.c\
	mandatory/init/init_data.c\
	get_next_line/get_next_line.c\
	get_next_line/get_next_line_utils.c\
	lib_utils/string_utils.c\
	lib_utils/print_error.c\
	lib_utils/check_char_type.c\
	lib_utils/ft_split.c\
	lib_utils/string_utils2.c\
	lib_utils/ft_atoi.c\
	mandatory/parssing/check_av.c\
	mandatory/parssing/info_parss.c\
	mandatory/parssing/clean_up.c\
	mandatory/parssing/scan_info_map.c\
	mandatory/parssing/get_texture_color.c\
	mandatory/parssing/create_map.c\
	mandatory/parssing/utils_parss.c\
	mandatory/parssing/parssing_map.c\
	mandatory/parssing/check_border_map.c\
	mandatory/parssing/verify_textures.c\
	mandatory/parssing/format_map.c\
	mandatory/parssing/free_utils.c\
	mandatory/render/raycast.c\
	mandatory/render/moves.c\
	mandatory/render/calc.c\
	mandatory/render/init.c\
	mandatory/render/load_texture.c\
	mandatory/render/draw_texture.c

SRC_BONUS = bonus/main_bonus.c\
	bonus/init/init_data_bonus.c\
	get_next_line/get_next_line.c\
	get_next_line/get_next_line_utils.c\
	lib_utils/string_utils.c\
	lib_utils/print_error.c\
	lib_utils/check_char_type.c\
	lib_utils/ft_split.c\
	lib_utils/string_utils2.c\
	lib_utils/ft_atoi.c\
	bonus/parssing/check_av_bonus.c\
	bonus/parssing/info_parss_bonus.c\
	bonus/parssing/clean_up_bonus.c\
	bonus/parssing/scan_info_map_bonus.c\
	bonus/parssing/get_texture_color_bonus.c\
	bonus/parssing/create_map_bonus.c\
	bonus/parssing/utils_parss_bonus.c\
	bonus/parssing/parssing_map_bonus.c\
	bonus/parssing/check_border_map_bonus.c\
	bonus/parssing/verify_textures_bonus.c\
	bonus/parssing/format_map_bonus.c\
	bonus/parssing/free_utils_bonus.c\
	bonus/render/raycast_bonus.c\
	bonus/render/moves_bonus.c\
	bonus/render/calc_bonus.c\
	bonus/render/init_bonus.c\
	bonus/render/load_texture_bonus.c\
	bonus/render/draw_texture_bonus.c

HEADER = cub3d.h get_next_line/get_next_line.h

OBJ = $(SRC:.c=.o)
OBJ_BONUS = $(SRC_BONUS:.c=.o)

all : $(NAME)

bonus : $(NAME_BONUS)

$(NAME) : $(OBJ)
	$(COMP) $(FLAGS) $(OBJ) $(LIBS) -o $(NAME)

$(NAME_BONUS) : $(OBJ_BONUS)
	$(COMP) $(FLAGS) $(OBJ_BONUS) $(LIBS) -o $(NAME_BONUS)

%.o: %.c $(HEADER)
	$(COMP) $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)
	rm -f $(OBJ_BONUS)

fclean: clean
	rm -f $(NAME)
	rm -f $(NAME_BONUS)

re: fclean all