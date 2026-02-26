# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/03 23:18:17 by mvignes           #+#    #+#              #
#    Updated: 2026/02/26 20:29:08 by mvignes          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

#================================================#
#                 _       _     _           	||
#                (_)     | |   | |          	||
#__   ____ _ _ __ _  __ _| |__ | | ___  ___ 	||
#\ \ / / _` | '__| |/ _` | '_ \| |/ _ \/ __|	||
# \ V / (_| | |  | | (_| | |_) | |  __/\__ \	||
#  \_/ \__,_|_|  |_|\__,_|_.__/|_|\___||___/	||
#================================================#

NAME		= philo_bonus
CC			= gcc
CFLAGS		= -Wall -Wextra -Werror -g
RM			= rm -f

MAKEFLAGS	+= --no-print-directory

RED			= \033[0;31m
GREEN		= \033[0;32m
YELLOW		= \033[0;33m
BLUE		= \033[0;34m
MAGENTA		= \033[0;35m
CYAN		= \033[0;36m
GRAS		= \033[1m
RESET		= \033[0m

SRCS_DIR	= .
OBJS_DIR	= .objects

SRCS 		= srcs/processus.c\
			srcs/utils.c\
			srcs/init.c\
			srcs/finish.c\
			srcs/action.c\
			srcs/main_and_monitor.c\


OBJS 		= $(patsubst %.c,$(OBJS_DIR)/%.o,$(SRCS))


#================================#
#______           _           	||
#| ___ \         | |          	||
#| |_/ /___  __ _| | ___  ___ 	||
#|    // _ \/ _` | |/ _ \/ __|	||
#| |\ \  __/ (_| | |  __/\__ \	||
#\_| \_\___|\__, |_|\___||___/	||
#            __/ |            	||
#           |___/             	||
#================================#


TOTAL = $(words $(OBJS) $(OBJS_BONUS))

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
	NPROC := $(shell sysctl -n hw.ncpu)
else
	NPROC := $(shell nproc)
endif

all:
	@$(MAKE) -j$(NPROC) $(NAME)

$(NAME): $(OBJS)
	@printf "\n"
	@if $(CC) $(CFLAGS) $(OBJS) -o $(NAME); then \
		$(MAKE) name_ascii; \
		$(MAKE) user42; \
		printf "$(GREEN)$(GRAS)👌 Compilation terminée !$(RESET)\n\n"; \
	else \
		printf "\n$(RED)$(GRAS)Erreur de compilation !$(RESET)\n\n"; \
		$(MAKE) error_ascii; \
		exit 1; \
	fi

clean:
	@$(RM) -r $(OBJS_DIR)
	@printf "$(RED)Dossier .objects supprimé$(RESET)\n"

fclean: clean
	@$(RM) $(NAME) .last_colors
	@printf "$(RED)$(NAME) supprimé$(RESET)\n"

re: fclean all

bonus:
	@$(MAKE) -j$(NPROC) $(NAME) $(OBJS_BONUS)


#============================================================#
# _____                       _ _       _   _             	||
#/  __ \                     (_) |     | | (_)            	||
#| /  \/ ___  _ __ ___  _ __  _| | __ _| |_ _  ___  _ __  	||
#| |    / _ \| '_ ` _ \| '_ \| | |/ _` | __| |/ _ \| '_ \ 	||
#| \__/\ (_) | | | | | | |_) | | | (_| | |_| | (_) | | | |	||
# \____/\___/|_| |_| |_| .__/|_|_|\__,_|\__|_|\___/|_| |_|	||
#                      | |                                	||
#                      |_|                                	||
#============================================================#

INDEX = 0

define compile_msg
	$(eval INDEX=$(shell echo $$(($(INDEX)+1))))
	@printf "\r$(BLUE)$(GRAS)[$(INDEX)/$(TOTAL)]$(RESET) $(GRAS)Compilation: %-30s$(RESET)" "$(notdir $<)"
endef

$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.c
	@mkdir -p $(dir $@)
	$(eval INDEX=$(shell echo $$(($(INDEX)+1))))
	@printf "\r$(BLUE)$(GRAS)[$(INDEX)/$(TOTAL)]$(RESET) $(GRAS)Compilation: %-30s$(RESET)" "$(notdir $<)"
	@if ! $(CC) $(CFLAGS) -c $< -o $@; then \
		printf "\n$(RED)$(GRAS)Erreur dans: $(notdir $<)$(RESET)\n"; \
		$(CC) $(CFLAGS) -c $< -o $@ 2>&1 | head -10; \
		$(MAKE) error_ascii; \
		exit 1; \
	fi


#============================#
# _____       _   _ _     	||
#|  _  |     | | (_) |    	||
#| | | |_   _| |_ _| |___ 	||
#| | | | | | | __| | / __|	||
#\ \_/ / |_| | |_| | \__ \	||
# \___/ \__,_|\__|_|_|___/	||
#============================#

# Vérification norminette
norm:
	@printf "$(YELLOW)📏 Vérification Norminette...$(RESET)\n"
	@if norminette $(SRCS_DIR) includes | grep -qv "OK!"; then \
		printf "$(RED)💩 Norminette KO grosse merde !$(RESET)\n"; \
	else \
		printf "$(GREEN)✅ Norminette OK !$(RESET)\n"; \
	fi

# Statistiques du projet
lines:
	@printf "$(CYAN)Statistiques du projet:$(RESET)\n"
	@printf "	Fichiers .c	: %d\n" $(TOTAL)
	@printf "	Lignes code	: %d\n" $$(cat $(SRCS) $(SRCS_BONUS) | wc -l)
	@printf "	Headers		: %d\n" $$(find includes -name "*.h" | wc -l)


#===========================================#
#  ___       _      ___          _ _ 	   ||
# / _ \     | |    / _ \        (_|_)	   ||
#/ /_\ \_ __| |_  / /_\ \___ ___ _ _ 	   ||
#|  _  | '__| __| |  _  / __/ __| | |	   ||
#| | | | |  | |_  | | | \__ \__ \ | |	   ||
#\_| |_/_|   \__| \_| |_/___/___/_|_|	   ||
#===========================================#

COLOR_FILE = .last_colors

# Fonction pour obtenir une couleur différente de la précédente
define get_random_color
$(shell \
	LAST=$$(cat $(COLOR_FILE) 2>/dev/null | head -1 || echo 0); \
	NEW=$$(od -An -N1 -tu1 /dev/urandom | tr -d ' '); \
	NEW=$$((NEW % 6 + 1)); \
	COUNT=0; \
	while [ "$$NEW" = "$$LAST" ] && [ $$COUNT -lt 10 ]; do \
		NEW=$$(od -An -N1 -tu1 /dev/urandom | tr -d ' '); \
		NEW=$$((NEW % 6 + 1)); \
		COUNT=$$((COUNT + 1)); \
	done; \
	echo $$NEW > $(COLOR_FILE); \
	printf "\033[0;3%dm" $$NEW \
)
endef

name_ascii:
	@printf "\n"
	@printf "$(call get_random_color)$(GRAS)"
	@printf "   ___ _     _ _                       _                   ___                       \n"
	@printf "  / _ \ |__ (_) | ___  ___  ___  _ __ | |__   ___ _ __    / __\ ___  _ __  _   _ ___ \n"
	@printf " / /_)/ '_ \| | |/ _ \/ __|/ _ \| '_ \| '_ \ / _ \ '__|  /__\/// _ \| '_ \| | | / __|\n"
	@printf "/ ___/| | | | | | (_) \__ \ (_) | |_) | | | |  __/ |    / \/  \ (_) | | | | |_| \__ \ \n"
	@printf "\/    |_| |_|_|_|\___/|___/\___/| .__/|_| |_|\___|_|    \_____/\___/|_| |_|\__,_|___/\n"
	@printf "                                |_|                                                  \n"
	@printf "$(RESET)\n"

user42:
	@printf "$(call get_random_color)$(GRAS)"
	@printf " _ __ _____   _(_) __ _ _ ___  ___  ___  \n"
	@printf "| '_ ' _ \\ \\ / / |/ _  |  _  \\/ _ \\/ __| \n"
	@printf "| | | | | \\ V /| | (_| | | | |  __/\\__ \\ \n"
	@printf "|_| |_| |_|\\_/ |_|\\__, |_| |_|\\___||___/ \n"
	@printf "                  |___/                  \n"
	@printf "$(RESET)\n"

error_ascii:
	@printf "\n"
	@printf "$(RED)$(GRAS)"
	@printf "  _____ ____  ____   ___  ____                                \n"
	@printf " | ____|  _ \|  _ \ / _ \|  _ \                               \n"
	@printf " |  _| | |_) | |_) | | | | |_) |                              \n"
	@printf " | |___|  _ <|  _ <| |_| |  _ <                               \n"
	@printf " |_____|_|_\_\_| \_\\____/|_| \_\      _  _____ ___ ___  _   _ \n"
	@printf "  / ___/ _ \|  \/  |  _ \_ _| |      / \|_   _|_ _/ _ \| \ | |\n"
	@printf " | |  | | | | |\/| | |_) | || |     / _ \ | |  | | | | |  \| |\n"
	@printf " | |__| |_| | |  | |  __/| || |___ / ___ \| |  | | |_| | |\  |\n"
	@printf "  \____\___/|_|  |_|_|  |___|_____/_/   \_\_| |___\___/|_| \_|\n"
	@printf "$(RESET)\n"


#====================================#
#  ____  _   _  ___  _   ___   __	||
# |  _ \| | | |/ _ \| \ | \ \ / /	||
# | |_) | |_| | | | |  \| |\ V / 	||
# |  __/|  _  | |_| | |\  | | |  	||
# |_|   |_| |_|\___/|_| \_| |_|  	||
#====================================#

.PHONY: all bonus clean fclean re norm lines name_ascii user42
