TARGET = pipex
C_FLAGS = -Wextra -Werror -Wall -g
HEADER_PATH = -I. -Ilibs/libft -Ilibs/ft_printf/ft_fprintf
include source_names.mk
OBJS = $(addprefix objs/, $(patsubst %.c,%.o,$(SRCS)))
DEPS = $(addprefix deps/, $(patsubst %.c,%.d,$(SRCS)))

all: $(TARGET)

$(TARGET): $(OBJS)
	make -C libs/libft
	make -C libs/ft_printf/ft_fprintf
	cc -o $(TARGET) $(OBJS) -Llibs/libft -lft -Llibs/ft_printf/ft_fprintf -lft_fprintf

objs/%.o: srcs/%.c
	mkdir -p objs deps
	cc $(C_FLAGS) $(HEADER_PATH) -c $< -o $@ -MMD -MF deps/$(*F).d

-include $(DEPS)

clean:
	rm -rf objs deps
	make -C libs/libft clean
	make -C libs/ft_printf/ft_fprintf clean

fclean: clean
	rm -rf $(TARGET)
	make -C libs/libft fclean
	make -C libs/ft_printf/ft_fprintf fclean

re: fclean all

.PHONY: all clean fclean re