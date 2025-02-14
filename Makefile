TARGET = pipex
C_FLAGS = -Wextra -Werror -Wall -g
DIR_LIBFT = libs/libft
DIR_FT_FPRINTF = libs/ft_fprintf
HEADER_PATH = -I. -I$(DIR_LIBFT) -I$(DIR_FT_FPRINTF)
include source_names.mk
OBJS = $(addprefix objs/, $(patsubst %.c,%.o,$(SRCS)))
DEPS = $(addprefix deps/, $(patsubst %.c,%.d,$(SRCS)))

all: $(TARGET)

$(TARGET): $(OBJS)
	make -C $(DIR_LIBFT)
	make -C $(DIR_FT_FPRINTF) DIR_LIBFT=$(CURDIR)/$(DIR_LIBFT)
	cc -o $(TARGET) $(HEADER_PATH) $(OBJS) -L$(DIR_FT_FPRINTF) -lft_fprintf -L$(DIR_LIBFT) -lft

objs/%.o: srcs/%.c
	mkdir -p objs deps
	cc $(C_FLAGS) $(HEADER_PATH) -c $< -o $@ -MMD -MF deps/$(*F).d

-include $(DEPS)

clean:
	rm -rf objs deps
	make -C $(DIR_LIBFT) clean
	make -C $(DIR_FT_FPRINTF) clean

fclean:
	make -C $(DIR_LIBFT) fclean
	make -C $(DIR_FT_FPRINTF) fclean
	rm -rf objs deps
	rm -rf $(TARGET)

re: fclean all

.PHONY: all clean fclean re