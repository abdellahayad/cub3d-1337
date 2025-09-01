NAME = cub3D
COMP = cc

BONUS = 0
# FLAGS =  -fsanitize=address -g
LIBS = -lmlx -framework OpenGL -framework AppKit

SRC = main.c\
	init/init_data.c\
	get_next_line/get_next_line.c\
	get_next_line/get_next_line_utils.c\
	lib_utils/string_utils.c\
	lib_utils/print_error.c\
	lib_utils/check_char_type.c\
	lib_utils/ft_split.c\
	lib_utils/string_utils2.c\
	lib_utils/ft_atoi.c\
	parssing/check_av.c\
	parssing/info_parss.c\
	parssing/clean_up.c\
	parssing/scan_info_map.c\
	parssing/get_texture_color.c\
	parssing/create_map.c\
	parssing/utils_parss.c\
	parssing/parssing_map.c\
	parssing/check_border_map.c\
	parssing/verify_textures.c\
	parssing/format_map.c\
	render/raycast.c\
	render/moves.c\
	render/calc.c\
	render/init.c\
	render/draw_texture.c\
	debag.c

HEADER = cub3d.h get_next_line/get_next_line.h

OBJ = $(SRC:.c=.o)

all : banner $(NAME)

$(NAME) : $(OBJ)
	@$(COMP) $(FLAGS) -DBONUS=$(BONUS) $(OBJ) $(LIBS) -o $(NAME)

%.o : %.c $(HEADER)
	@$(COMP) $(FLAGS) -DBONUS=$(BONUS) -c $< -o $@

bonus:
	@make banner_bonus all BONUS=1 NAME=cub3D_BONUS

banner_bonus :
	@echo "-------------------------------------------";
	@echo "|       welcom to BONUS part !!           |";
	@echo "-------------------------------------------";

banner:
	@echo ""
	@echo "	⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⢦⢟⣯⣶⢄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀"
	@echo "	⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⠞⣛⣿⣿⣿⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀"
	@echo "	⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡽⡿⣿⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀"
	@echo "	⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢹⣿⣿⣿⣿⣿⠘⠂⠀⠀⠀⠀⠀⠀⠀⠀"
	@echo "	⠀⠀⠀⠀⠀⠀⠀⡠⠶⠤⠔⣻⠻⣿⣿⣿⣿⣦⣤⣤⣤⠀⠀⠀⠀⠀⠀"
	@echo "	⠀⠀⠀⠀⠀⠀⢄⠀⠀⠀⠀⠜⣚⠻⠿⠟⠛⠛⠉⣹⣽⣷⡄⠀⠀⠀⠀"
	@echo "	⢀⠴⠤⡀⠀⡐⢰⡀⠀⠠⢀⢢⠁⠄⠀⠄⠀⣠⣾⣷⡀⣿⣇⠀⠀⠀⠀"
	@echo "	⣴⣿⣷⢿⣿⣶⢦⣺⣿⡇⠀⠀⠀⡸⣊⠙⠆⣠⣿⣿⣿⠷⣼⣿⠀⠀⠀⠀"
	@echo "	⠉⠉⠙⠛⣿⣗⣿⣻⣷⣶⣾⠚⠂⢚⢀⢀⣿⣿⣿⣿⣷⡺⣽⡇⠀⠀⠀"
	@echo "	⠀⠀⠀⠐⢿⣽⡟⢻⠿⣿⣿⣿⣶⣉⠈⣞⢽⣿⣿⡿⣿⢁⣸⣷⠀⠀⠀"
	@echo "	⠀⠀⠀⠱⣵⣿⣔⣷⣿⣿⣿⣿⣿⣿⣯⣾⣿⣿⣿⣧⣿⠛⣿⣿⡧⠀⠀"
	@echo "	⠀⠀⠀⠀⠀⠉⠉⠉⢹⣿⡿⠀⢼⣿⣿⣿⣿⣿⣿⣿⣿⢒⣿⣿⠁⠀⠀"
	@echo "	⠀⠀⠀⠀⠀⠀⠀⢸⡗⣻⡏⠀⢸⣿⣿⣿⣿⣿⢿⣿⣟⣿⣿⠁⠀⠀⠀"
	@echo "	⠀⠀⠀⠀⠀⠀⠀⣿⢓⠗⡇⠀⢸⣿⣿⣿⣿⣿⣯⣿⣿⣻⣷⠀⠀⠀⠀"
	@echo "	⠀⠀⠀⠀⠀⠀⠀⣿⣼⢴⣽⡖⠻⠛⣿⠿⠿⠿⡿⣿⠀⠈⠻⢗⡄⣀⡤"
	@echo "	⠀⠀⠀⠀⠀⠀⠀⠉⠜⢀⡵⠀⡀⣲⣋⡀⣀⣈⣧⣻⡀⠀⠀⠀⠉⠛⠇"
	@echo "											  ";
	@echo "   ██████ ██    ██ ██████  ██████  ██████  ";
	@echo "  ██      ██    ██ ██   ██      ██ ██   ██ ";
	@echo "  ██      ██    ██ ██████   █████  ██   ██ ";
	@echo "  ██      ██    ██ ██   ██      ██ ██   ██ ";
	@echo "   ██████  ██████  ██████  ██████  ██████  ";
	@echo "                                           ";
	@echo "-------------------------------------------";
	@echo "|   create by : aayad and mohidbel         |";
	@echo "-------------------------------------------";



	
	

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)
	rm -f ./cub3D_BONUS

re: fclean all