###### FARDIFILE ######

NAME_SERVER = server
NAME_CLIENT = client

SRC_SERVER = server.c
SRC_CLIENT = client.c

OBJDIR = obj

OBJ_SERVER = $(SRC_SERVER:%.c=$(OBJDIR)/%.o)
OBJ_CLIENT = $(SRC_CLIENT:%.c=$(OBJDIR)/%.o)

CFLAGS = -g -Wall -Werror -Wextra
CC = cc

LIBFT = ./libft
PRINTF_LIBRARY = $(LIBFT)/libft.a
PRINTF_INC = -I$(LIBFT)

VPATH = .

all: $(NAME_SERVER) $(NAME_CLIENT)

$(NAME_SERVER): $(OBJ_SERVER) $(PRINTF_LIBRARY)
	$(CC) $(CFLAGS) $(OBJ_SERVER) $(PRINTF_LIBRARY) -o $(NAME_SERVER)
	@echo "Compilado: $(NAME_SERVER)"

$(NAME_CLIENT): $(OBJ_CLIENT) $(PRINTF_LIBRARY)
	$(CC) $(CFLAGS) $(OBJ_CLIENT) $(PRINTF_LIBRARY) -o $(NAME_CLIENT)
	@echo "Compilado: $(NAME_CLIENT)"

$(OBJDIR)/%.o: %.c | $(OBJDIR)
	$(CC) $(CFLAGS) $(PRINTF_INC) -c $< -o $@

# Crear el directorio obj/ si no existe
$(OBJDIR):
	mkdir -p $(OBJDIR)

$(PRINTF_LIBRARY):
	make -C $(LIBFT)

clean:
	rm -rf $(OBJDIR)
	make clean -C $(LIBFT)

fclean: clean
	rm -f $(NAME_SERVER) $(NAME_CLIENT)
	make fclean -C $(LIBFT)

re: fclean all

.PHONY: all clean fclean re
