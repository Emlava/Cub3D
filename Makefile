NAME = cub3D
CC = cc
COMP_FLAGS = -Wall -Werror -Wextra -std=gnu99
LINKING_FLAGS = -lXext -lX11 -lm
LIBRARIES = libft/libft.a minilibx-linux/libmlx_Linux.a
OBJECTS = obj/main.o obj/utils.o obj/prepare_display.o obj/cleaning.o obj/parsing/process_file.o \
obj/parsing/store_textures_and_colors.o obj/parsing/get_fields.o obj/parsing/field_helpers.o \
obj/parsing/store_map.o obj/parsing/parse_map.o obj/parsing/map_helpers.o \
obj/parsing/parsing_cleaning.o obj/rendering/render_frame.o obj/rendering/cast_ray.o \
obj/rendering/horizontal_intersections.o obj/rendering/vertical_intersections.o \
obj/rendering/ray_helper.o obj/rendering/frame_helpers.o obj/movement_handler.o \
obj/movement_handler_helpers.o obj/exit_handlers.o

.PHONY: all clean fclean re

all: $(NAME)

$(LIBRARIES):
	$(MAKE) -C ./libft
	$(MAKE) -C ./minilibx-linux

obj/%.o: %.c
	mkdir -p obj
	mkdir -p obj/parsing
	mkdir -p obj/rendering
	$(CC) $(COMP_FLAGS) -c $< -o $@

$(NAME): $(LIBRARIES) $(OBJECTS)
	$(CC) $(COMP_FLAGS) $(OBJECTS) $(LIBRARIES) $(LINKING_FLAGS) -o $@

clean:
	$(MAKE) -C ./libft clean
	rm -rf minilibx-linux/obj
	rm -rf obj

fclean:
	$(MAKE) -C ./libft fclean
	$(MAKE) -C ./minilibx-linux clean
	rm -rf obj $(NAME)

re: fclean all
