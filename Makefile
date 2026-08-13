NAME := ft_traceroute
NAME_DEBUG := $(NAME)_debug

BUILDDIR := build
SRC_DIR := src
INCLUDE_DIR := include

include src.mk

CC := cc
CFLAGS := -Wall -Wextra -Werror \
		  -I $(INCLUDE_DIR) \
		  -I .

LDFLAGS :=

MODE ?= release
ifeq ($(MODE), debug)
	BUILDDIR := build_debug
	DEBUGFLAGS := -g -DDEBUG
	NAME :=	$(NAME_DEBUG)
else
	DEBUGFLAGS := 
endif

OBJ := $(patsubst %.c, $(BUILDDIR)/%.o, $(SRC))
DEP := $(patsubst %.c, $(BUILDDIR)/%.d, $(SRC))

.PHONY: all
all: $(NAME)

.PHONY: debug
debug:
	$(MAKE) MODE=debug

$(NAME): $(OBJ)
	$(CC) $(LDFLAGS) -o $(NAME) $^

-include $(DEP)
$(BUILDDIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEBUGFLAGS) -MD -MP -c $< -o $@

.PHONY: cap
cap:
	sudo setcap cap_net_raw+ep ./$(NAME)

.PHONY: uncap
uncap:
	sudo setcap -r ./$(NAME)

.PHONY: clean
clean:
	$(RM) -r $(BUILDDIR) $(BUILDDIR)_debug

.PHONY: fclean
fclean: clean
	$(RM) $(NAME) $(NAME_DEBUG)

.PHONY: re
re: fclean all

.PHONY: FORCE
FORCE:
