NAME		= minishell
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -g -MMD -Iincludes -Ilibft

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

# macOS: Apple's readline is incomplete, use the Homebrew one if it exists
RL_DIR		:= $(shell brew --prefix readline 2>/dev/null)
ifneq ($(RL_DIR),)
CFLAGS		+= -I$(RL_DIR)/include
RL_LIB		= -L$(RL_DIR)/lib
endif

SRCS		= main.c \
			  builtin/cd.c \
			  builtin/echo.c \
			  builtin/env.c \
			  builtin/exit.c \
			  builtin/export.c \
			  builtin/export_env_utils.c \
			  builtin/export_utils.c \
			  builtin/heredoc.c \
			  builtin/heredoc_utils.c \
			  builtin/pwd.c \
			  builtin/unset.c \
			  env/env_copy.c \
			  env/env_filter.c \
			  env/env_get.c \
			  env/env_idx.c \
			  env/env_init.c \
			  env/set_env_var.c \
			  error/print_error.c \
			  execution/bin.c \
			  execution/children.c \
			  execution/exec_utils.c \
			  execution/ft_exec.c \
			  expander/expand_dollar.c \
			  expander/expand_heredoc.c \
			  expander/expand_utils.c \
			  expander/expand_word.c \
			  gc/gc_add.c \
			  gc/gc_free.c \
			  io/check_io.c \
			  io/fix_redir.c \
			  io/init_io.c \
			  io/refresh_io.c \
			  lexer/lexer.c \
			  lexer/lexer_utils.c \
			  parsing/add_redir.c \
			  parsing/build_commands.c \
			  parsing/command_utils.c \
			  parsing/parsing.c \
			  parsing/validate_input.c \
			  parsing/validate_syntax.c \
			  pipes/kill_pipes.c \
			  pipes/pipes_init.c \
			  pipes/refresh_pipes.c \
			  shell/kill_shell.c \
			  shell/refresh_shell.c \
			  shell/shell_init.c \
			  shell/shell_utils.c \
			  signals/init_signals.c \
			  signals/signals.c \
			  utils/free.c \
			  utils/read_line.c \
			  utils/sys_path_extractor.c

OBJS		= $(SRCS:%.c=obj/%.o)

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(RL_LIB) -lreadline -o $(NAME)

obj/%.o: srcs/%.c | $(LIBFT)
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	@$(MAKE) -s -C $(LIBFT_DIR) > /dev/null

clean:
	@$(MAKE) -s -C $(LIBFT_DIR) clean > /dev/null
	@rm -rf obj

fclean: clean
	@rm -f $(NAME) $(LIBFT)

re: fclean all

-include $(OBJS:.o=.d)

.PHONY: all clean fclean re
