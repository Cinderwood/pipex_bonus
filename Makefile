TARGET = pipex
C_FLAGS = -g3 -Wextra -Werror -Wall
MAKEFLAGS += --no-print-directory
DIR_LIBFT = libs/libft
DIR_FT_FPRINTF = libs/ft_fprintf
DIR_GNL = libs/get_next_line
HEADER_PATH = -I. -I$(DIR_LIBFT) -I$(DIR_FT_FPRINTF) -I$(DIR_GNL)
include source_names.mk
OBJS = $(addprefix objs/, $(patsubst %.c,%.o,$(SRCS)))
DEPS = $(addprefix deps/, $(patsubst %.c,%.d,$(SRCS)))
TARGET_BUILD_TYPE = "mandatory"
BUILD_TYPE_FLAG = -DBUILD_TYPE=\"$(TARGET_BUILD_TYPE)\"
EXISTING_BUILD_TYPE = $(shell test -f $(TARGET) && readelf --debug-dump=macro $(TARGET) | grep BUILD_TYPE | awk '{print $$9}')

all: check_build_type update_submodule $(TARGET)

bonus: TARGET_BUILD_TYPE = "bonus"
bonus: check_build_type update_submodule $(TARGET)

check_build_type:
	@if [ -n "$(EXISTING_BUILD_TYPE)" ] &&  [ "$(TARGET_BUILD_TYPE)" != "$(EXISTING_BUILD_TYPE)" ] ; then \
		make fclean; \
	fi

update_submodule:
	@git submodule update --init

$(TARGET): $(OBJS)
	@make -C $(DIR_LIBFT) -s
	@make -C $(DIR_FT_FPRINTF) -s DIR_LIBFT=$(CURDIR)/$(DIR_LIBFT)
	@make -C $(DIR_GNL) -s DIR_LIBFT=$(CURDIR)/$(DIR_LIBFT)
	@cc -o $(TARGET) $(HEADER_PATH) $(OBJS) -L$(DIR_FT_FPRINTF) -lft_fprintf -L$(DIR_GNL) -lgnl -L$(DIR_LIBFT) -lft $(BUILD_TYPE_FLAG)
	@echo $(TARGET): compile finished

objs/%.o: srcs/%.c
	@mkdir -p objs deps
	@cc $(C_FLAGS) $(HEADER_PATH) -c $< -o $@ -MMD -MF deps/$(*F).d $(BUILD_TYPE_FLAG)
	@echo $(TARGET): compiled $(@F)

-include $(DEPS)

clean:
	@rm -rf objs deps
	@make -C $(DIR_LIBFT) -s clean
	@make -C $(DIR_FT_FPRINTF) -s clean
	@make -C $(DIR_GNL) -s clean
	@echo $(TARGET): clean

fclean:
	@make -C $(DIR_LIBFT) -s fclean
	@make -C $(DIR_FT_FPRINTF) -s fclean
	@make -C $(DIR_GNL) -s fclean
	@rm -rf objs deps
	@rm -f $(TARGET)
	@echo $(TARGET): fclean

re: fclean all

.PHONY: all bonus check_build_type clean fclean re